# HEART

Also known as: the heart chip, the Octane memory controller, the PIU, the IP30 system controller (Octane, Octane2 and the dual-processor Octane), XIO widget 8, part number
0xc001, manufacturer 0x036 (revisions A to D are 1 to 4 in the IRIX header; F is 6 and E would be 5), PIU at
physical 0x0ff00000.

Mode: **no-spec** (see [references/documents/specs.md](../../references/documents/specs.md): no specification is held). IP30 system controller:
memory controller, interrupt controller, timer and the XIO port of the Octane family. Every fact below comes from
four shipped IP30 files: the IRIX 6.5.30 kernel (`unix`), the CPU PROM (`IP30prom.bin`), the diagnostic program
(`ide.IP30`) and the symbolic monitor (`symmon.IP30`). The public Linux driver
(`arch/mips/include/asm/sgi/heart.h`, v6.12) was read afterwards, only to report agreement and conflict.
Census: [census/](census/census.md) (`census.tsv`, `fields.tsv`, `context.tsv`, `census-sites.tsv`), config
[`tools/configs/heart.json`](../../tools/configs/heart.json), header [`generated/c/heart.h`](../../generated/c/heart.h).

Reset mode word: HEART's possible role in supplying it, and what is unknown, is in [platforms/ip30/reset-byte-order.md](../../platforms/ip30/reset-byte-order.md), section 1.

## Addresses (established)

- The register block ("PIU") sits at physical `0x0ff00000`. The kernel holds it as a pointer, `heart_piu`, whose
  initial value in the data section is `0xffffffffaff00000` (uncached window of the 32-bit compatibility segment);
  most kernel and PROM code builds the same address with `lui 0xaff0`, `0xaff1`, `0xaff2` and `0xaff5`. The
  diagnostic reaches it through the 64-bit uncached window, address `0x9000000000000000 | 0x0ff00000`
  (`0x9000...` ORed with the table address, in the register test at `0xa800000020892300` of `ide.IP30`).
- HEART also answers as XIO widget 8. Its widget block is at physical `0x18000000` (kernel pointers
  `0x9000000018000004`, `0x9000000018000014` and so on in the small-data area; `0xb8000000` in the probe routines
  `badaddr` and `wbadaddr`). The kernel reaches widget n at `0x10000000 + n * 0x1000000` (`heart_startup`,
  `0xa80000002003ee44`, read in full, loops from widget 15 down to 0 and reads the identification word at offset 4
  of each widget for which `xswitch_info_link_ok` returns nonzero; it first registers widget 0 from the word at
  `0x9000000010000004`, with HEART's own widget number, STATUS bits 3:0, as the master).
- Register slots are 8 bytes. A widget-block register holds its 32-bit value in the low word, so the code reads it
  with a word load at slot + 4 (kernel) or at the slot (PROM dump): both widths are recorded in the census.
- In the census the widget block is reported 0x100000 above its widget offset (`0x100004` is widget offset 4), so
  the two blocks do not collide in one table.

## Register inventory

`SDRAM_MODE` (`0x8`) and `MEM_REF` (`0x10`) are established from the PROM's memory set-up code (stores at `0xbfc0099c`
and `0xbfc009d8` in `IP30prom.bin`, 6.5.30), not census-visible: that routine builds its window base at run time and
the scanner finds a PROM window only through an identification-register probe. The census rerun of 2026-11-10 (765
site records) has no row at either offset, so `generated/c/heart.h` has none and `generated/c/heart_extra.h` carries them.

Census result over four images (kernel 276 sites, PROM 303, diagnostic 106, monitor 80; 765 site records): 41 census
rows (`census.tsv`) at 39 distinct offsets, since MEMCFG0 and IMR0 each appear once for fixed-offset accesses and once for
indexed ones, and 41 registers once flow-control unit 1 (FC1_ADDR, FC1_COUNT, reached only through the indexed rows) is added.
`registers.toml` defines 39 of them and `registers-extra.toml` adds SDRAM_MODE, MEM_REF and MLAN_CTL, 42 in all. Ten more
registers are in the table with no register in either file: FC1_ADDR and FC1_COUNT (census-visible only through the
indexed rows), the diagnostic-only FC0_TIMER, FC1_TIMER, MLAN_CLK_DIV, COMPARE, WID_CONTROL, WID_LLP and WID_TARG_FLUSH (no held
code touches them), and WID_STAT (a capture only). That makes 52 registers in all, in 53 table rows (COUNT has a second row
for its low word). The generated access column comes from the census, with `register_access` in `tools/configs/heart.json` correcting IMR0 to IMR2
(their reads are the indexed read-modify-write sites) and WID_ERR_MASK (the register-test table is walked by a run-time
index) to read/write; the table below is the access to rely on.
Grades by the first grade in each row: 30 established (some also carry an inferred role), 14 inferred, 8 unknown (the diagnostic-only FC0_TIMER, FC1_TIMER,
MLAN_CLK_DIV, COMPARE, WID_CONTROL, WID_LLP and WID_TARG_FLUSH, plus TRIGGER, whose role is not read) and 1 observed (WID_STAT).

Grades follow AGENTS.md. A row is **established** when a routine that uses it was read in full and its offset,
width and a role or field use are in the code; **inferred** when the role rests on a name, a sibling table or the
public driver; **unknown** when no held code touches it. Names are the diagnostic's own `HEART_*` strings; SET_ISR,
CLR_ISR, ISR, IMSR, COUNT, TRIGGER, PRID and SYNC are printed by no held file and take the public driver's names
(inferred). Reset values are unknown for every register except where a section says otherwise.

| Offset | Name | Width | Access | Grade | What the held code shows |
|---|---|---|---|---|---|
| `0x0` | MODE | 8 | rw | established | Mode and reset control. Bits 63:60 disable one processor each: `cpu_disable` (at 0xa800000020012a04, read in full) loads MODE, ORs in `1 << (60 + n)`, stores it and zeroes the kernel's enabled flag for processor n, and `mlreset` (load at 0xa800000020012528) sets that flag for processors 0 and 1 only when MODE bit 60+n is clear and STATUS bit 4+n is set. Bit 22 starts a soft reset: the PROM routine at 0xbfc30b6c ORs it in with a doubleword store (at 0xbfc30b7c) and repeats the load, OR and store in a loop it never leaves; the hardware effect of the bit is inferred from that loop. Bit 23 (`COLD_RST`) restarts the machine too: the public Linux port's restart handler sets it, and the 4.17 PROM's Odyssey bring-up routine at 0xbfc48624 sets it with a store at 0xbfc48894 together with an increment of the 4-bit field at bits 39:36 (`GP_FLAG`), only while that field is below 3 and an Xbow revision test passes, so the field has to outlive the reset for the count to end (inferred); which processor reset sequence bits 22 and 23 drive is unknown ([platforms/ip30/reset-byte-order.md](../../platforms/ip30/reset-byte-order.md), section 2). `dobuserr_common` (load at 0xa800000020024054) copies MODE into its per-processor error record. Bit names are the monitor table's (below). An Octane2 PROM-monitor read after firmware init (and after IRIX had also run on it) returned `0xe92000000203fdff`: the three request-limit fields at 59:57, 56:54 and 53:51 each read 4 (established; not a reset value by itself). No IRIX 6.5.7 firmware or kernel source writes those three fields: every MODE store in it sets or clears named bits of a value it just read, so 4 is probably the power-on value (inferred; the source is not the shipped binaries). Bit names, including the ones the monitor table lacks (17, 19, 24 to 28, 32 to 35 and 40 to 43): [Mode register bits](#mode-register-bits-irix-657-source). |
| `0x8` | SDRAM_MODE | 8 | w | established (access and fields), inferred (SDRAM meaning) | The PROM's memory set-up writes it eight times in a loop (doubleword stores, seven `nop`s apart): `(n << 16) \| 0x21` for n from 7 down to 0 (`IP30prom.bin`, 6.5.30, store at `0xbfc0099c`, in the loop `0xbfc00990` to `0xbfc009bc`; a second copy of the same code at `0xbfc30754`; the 6.5-base PROM has both). Read in full. The 6.5.7 PROM source (established) names the pieces: n is the physical bank select in bits 18:16 (shift 16, loop of `MAX_PHY_BANKS` = 8, which its comment says must grow for systems with more than four DIMM banks), and the low word `0x21` is the mode register written to that bank's SDRAMs, built from a mode-register select of 0, a latency field `0x20` and a burst-length code of 1 with wrap type 0. Read as a JEDEC SDRAM mode register that is CAS latency 2, burst of 2 and sequential wrap (inferred; the source gives no datasheet for the DIMM parts). The source asserts DQM first, by driving IOC3 general-purpose output 4 high before the first store (established, source), and waits at least 70 memory-clock cycles before the next bank (comment; the PROM uses seven `nop`s). The diagnostic lists it (mask `0xfffff`, not read-write tested). |
| `0x10` | MEM_REF | 8 | w | established | Written once, right after the SDRAM_MODE loop, with `0x84000` (bits 19 and 14), at `0xbfc009d8` (second copy `0xbfc30790`) in the 6.5.30 PROM; the 6.5-base PROM also writes it. The same routine then clears MODE bit 17 and sets bits 21, 11 and 4 (`ld`, `and` with `0xfffdffff`, `or` with `0x200810`, `sd`; the constant is built with `lui 0x20` and `ori 0x810`, read in the 6.5.30 listing). Fields (established, IRIX 6.5.5 HEART header; the 6.5.7 PROM source writes the same value with the same layout): bits 19:16 the number of lines refreshed per refresh burst, bits 15:0 the refresh period in memory-clock ticks. The header gives the power-on defaults as 2 lines and period `0x1000`, and the PROM's `0x84000` is 8 lines and period `0x4000`: four times the period and four times the lines, so the average rate is unchanged, as a workaround for parts before revision E that can drop a refresh (header comment; the interval it quotes is about 246 microseconds at 66.6 MHz). Whether the memory clock is 66.6 MHz on every board is not stated; the diagnostic mask is `0xfffff`. |
| `0x18` | MEM_ARB | 8 | rw | established | Written only around the correctable-memory-error scrub, in the kernel, the PROM, `ide.IP30` and `symmon.IP30` alike. `dobuserr_common` loads it (at 0xa8000000200250a8), stores the value with bit 20 (`0x100000`) ORed in (at 0xa8000000200250c0), rewrites the failing doubleword with an `lld`/`scd` loop that stores back what it read (at 0xa8000000200250d0 to 0xa8000000200250dc), flushes it with `__dcache_wb_inval` (call at 0xa8000000200250f8) and then stores the saved value back (at 0xa80000002002511c). The PROM copy is the same: load at 0xbfc51e98, stores at 0xbfc51eac and 0xbfc51ef0. Bit 20 is `IODIS` in the IRIX header, which disables I/O requests to memory: the 6.5.7 kernel source sets it around exactly this rewrite to keep a DMA from landing between the cache-line fill and the write-back, and restores the old value afterwards (established; this replaces an earlier reading that bit 20 regenerates the check bits). The other fields are named in the header and nothing held uses them: bits 19:16 `MAXPMWRQS`, 15:12 `MAXPMRRQS`, 11:8 `MAXPMRQS`, 7:4 `MAXRRRQS` and 3:0 `MAXGBRRQS`, each a four-bit request limit (names established, meaning of the abbreviations unknown); the diagnostic mask is `0x1fffff`. |
| `0x20` | MEMCFG0 | 8, 4 | rw | inferred | Bank configuration, two 32-bit entries per register (diagnostic mask 0x803f01ff in each half). Also read as words at 0x20 + 4k, k below 8. The public OpenBSD SGI header (`xheartreg.h`, commit 7011342f6a72) calls these eight words `HEART_MEMORY_STATUS` and gives the fields: bit 31 valid, bits 21:16 a size field, bits 8:0 a base field, and a unit of 2^25 bytes (32 MiB). The diagnostic mask agrees with those bit positions. IRIX reads each word with a word load and takes a bank's start as `base << 25` above `0x20000000` with no modulo; the PROM parks an invalidated bank at base `0x1ff` (`0xbfc00ea4`). Whether HEART wraps a base past 2^34 is unknown and no software depends on it ([platforms/ip30/reset-byte-order.md](../../platforms/ip30/reset-byte-order.md), section 5). Field meaning is inferred from the names; no HEART specification is held. |
| `0x28` | MEMCFG1 | 8 | rw | inferred | As MEMCFG0. |
| `0x30` | MEMCFG2 | 8 | r | inferred | As MEMCFG0. |
| `0x38` | MEMCFG3 | 8 | r | inferred | As MEMCFG0. |
| `0x40` | FC_MODE | 8 | rw | established (access), inferred (role) | Graphics flow-control mode, a word the flow-control code updates one field at a time. The routine at 0xa80000002038f230 stores `0x45` once (at 0xa80000002038f258). For processor n, the per-pipe attach routine (load at 0xa80000002038f2f0, store at 0xa80000002038f304) sets bit 8+n; `gfx_flow_attach_me` (load at 0xa80000002038f770, store at 0xa80000002038f798) also puts n into the 2-bit field at bits 2n+11:2n+10; `gfx_flow_detach_me` (load at 0xa80000002038f7fc, store at 0xa80000002038f818) sets both field bits and clears bit 8+n; `gfx_flow_dealloc` (load at 0xa80000002038f570) clears bit 8+n. The high-water-mark prehandler (load at 0xa80000002038f1ec, store at 0xa80000002038f200) clears bits 9:8 when no pipe is attached to the interrupted processor. Every update after the first runs under one kernel spin lock. Inferred: bit 8+n marks processor n as the owner of a flow-controlled pipe. |
| `0x48` | FC_LIMIT | 8 | w | established (access), inferred (role) | Written once per pipe attachment, by the routine at 0xa80000002038f270 (called from `gfx_flow_alloc` at 0xa80000002038f478), with the 32-bit field at +32 of the pipe record (`lwu` at 0xa80000002038f298, store at 0xa80000002038f2a0). `gfx_flow_alloc` fills that field with one tenth of its fifth argument, rounded down, and at least 1 (divide at 0xa80000002038f3cc, floor at 0xa80000002038f4bc). The same routine then writes the per-processor address register at 0x50+8n and count register at 0x60+8n from other fields of that record. Inferred: a limit on the flow-control timer; the diagnostic's mask for it is 0x3ffffff. |
| `0x50` | FC0_ADDR | 8 | w | inferred | Flow control address, one per flow-control unit (family of two at 0x50 and 0x58); diagnostic mask clears bits 4:0. |
| `0x58` | FC1_ADDR | 8 | w | inferred | As FC0_ADDR (unit 1). |
| `0x60` | FC0_COUNT | 8 | rw | inferred | Flow control credit count, read and written by the kernel credit get/set routines; diagnostic mask 0xfff. |
| `0x68` | FC1_COUNT | 8 | rw | inferred | As FC0_COUNT (unit 1). |
| `0x70` | FC0_TIMER | 8 | - | unknown | Listed by the diagnostic (mask 0x3ffffff); no held code touches it. The public IP30 Linux HEART header defines the name and no code in that tree uses it. End state: unknown, no software dependency in anything held; reset value and role would need a PROM-monitor read right after reset on an Octane (hardware, not assumed here). |
| `0x78` | FC1_TIMER | 8 | - | unknown | As FC0_TIMER, with the same end state and settling test. |
| `0x80` | STATUS | 8 | r | established | Bits 3:0 are the widget number HEART answers to (passed to the widget registration in `heart_startup` at 0xa80000002003ee44); bits 7:4 are one bit per processor, set for each processor HEART found, and unchanged by that processor's MODE disable bit (established, [dual-processor.md](../../platforms/ip30/dual-processor.md) G1); bit 11 is tested by three PROM routines and is `DIR_CNNCT` in the IRIX 6.5.5 HEART header: the 6.5.7 graphics bring-up code skips probing the Crossbow when it is set, for systems that have no Crossbow (established for the use, the wiring behind the name is unknown). Bits 13:12 are `FC_CR_OUT` for flow-control units 0 and 1 and bit 14 is `HSTL_SDRV` (names from the header; no held code reads them, so their meaning is unknown). Bits 10:8 are `TRITON`, `R4K` and `BIG_ENDIAN` in the public header; the 6.5.7 PROM library reads TRITON and R4K to tell an R10000-class processor (both clear: it then sets `IO_COH_EN` and `SYSSTATE_ERE` in MODE) from one where either bit is set (it sets `BAD_SYSRD_ERE` instead, with the source comment "no speculation"), established; `symmon.IP30` tests the first two (`andi 0x600`, `0xa80000002002cb20`), and none of the 55 STATUS loads in the PROMs, kernel, `symmon.IP30` and `ide.IP30` tests bit 8 ([platforms/ip30/reset-byte-order.md](../../platforms/ip30/reset-byte-order.md), section 2). Diagnostic mask 0xffff00ff, which skips bits 15:8. An Octane2 (HEART revision F, one processor) read `0x8118` at PROM time: widget 8, processor 0 present, bit 8 set (big-endian), bits 11:9 clear, and bit 15 set. No public source or held code names bit 15 (established, one board; a revision D part has not been read). |
| `0x88` | BERR_ADDR | 8 | r | established | Address latched for a bus error: bits 39:0 are a physical address, the address seen on SysAD (masked and compared with the decoded faulting address in `dobuserr_common` at 0xa800000020023f74; IRIX 6.5.5 HEART header agrees). |
| `0x90` | BERR_MISC | 8 | r | established | Bus error companion: bits 22:21 are the processor number (shift 21, mask 3 in `dobuserr_common` at 0xa800000020023f74). The IRIX 6.5.5 HEART header (established) names the rest: bits 11:0 the SysCmd bus value of the failing request (bit 7 of it is the write command, as in WID_PIO_ERR_UPPER), bit 12 its parity, bits 20:13 an ECC syndrome and bit 23 `BAD_RD_WRBACK`, a bad read write-back. Which events fill the syndrome and bit 23 is unknown (no held code reads them). |
| `0x98` | MEM_ERR | 8 | r | established (access), inferred (role) | Address of the last memory error. `dobuserr_common` loads it (at 0xa800000020024118) and keeps bits 33:0 (mask built by `dsrl 0x1e` at 0xa800000020024fc8): that value is the first argument of `log_dimmerr` (call at 0xa800000020025000) and is compared with the decoded faulting address (at 0xa80000002002502c). `ecc_handler` loads it (at 0xa800000020028488) only when CAUSE bit 1 is set, masks the same 34 bits and compares address bits 22:6 with those of the word at +24 of its argument record, the word it formats with `cer_to_hex`. The monitor's scrub (`symmon.IP30`, load at 0xa80000002002772c) keeps bits 33:3 as the doubleword it rewrites, and the PROM does the same (load at 0xbfc51e7c, rewrite at 0xbfc51ed0), while its error printer shows the raw value (load at 0xbfc169f0). Layout (established, IRIX 6.5.5 HEART header; matches the ECC saved-address layout below): bits 33:0 physical address, bits 41:34 the ECC syndrome, bit 42 set for an address error and clear for a data error, bits 45:43 the requester (4 is an I/O requester, 0 to 3 processors). The earlier reading of 41:34 as a bank selector is wrong. |
| `0xa0` | BAD_MEM | 8 | r | established (access), inferred (role) | Latched alongside MEM_ERR. `dobuserr_common` loads it (at 0xa800000020024128), keeps it in its frame and in the record at +208, and passes it unchanged as the fourth argument of `log_dimmerr` (call at 0xa800000020025000, argument loaded at 0xa800000020024ff8). The PROM prints it raw right after MEM_ERR (load at 0xbfc16a1c) and the diagnostic prints it as "bad memory data". Inferred: the data of the failing access. |
| `0xa8` | PIU_ERR | 8 | r | established | PIU register access error latch: bits 21:20 processor number, bits 19:3 offset of the register the access hit (`dobuserr_common` at 0xa800000020023f74). |
| `0xb0` | MLAN_CLK_DIV | 8 | - | unknown | Listed by the diagnostic (mask 0x7f7f); no held code touches it. The public IP30 Linux HEART header defines the name and no code in that tree uses it. An Octane2 PROM-monitor read after firmware init returned `0x3131` (established, not a reset value). End state: unknown, no software dependency in anything held; reset value and role would need a PROM-monitor read right after reset on an Octane (hardware, not assumed here). |
| `0xb8` | MLAN_CTL | 8, 4 | rw | established (access), inferred (role) | Listed by the diagnostic (mask 0xffc02). The stock 6.5.30 PROM drives it: a routine writes `(pulse << 10) | (sample << 2)` (for example `0x82104`) as a 32-bit word to the low half at `0xbc` and polls bit 1 (poll at `0xffffffff9fc6d748`). The public OpenBSD SGI driver (`xheart.c`, same commit) stores one 64-bit command word at 0xb8 with a pulse count shifted to bit 10 and a data count shifted to bit 2, polls bit 1 for completion, and returns bit 0 as the sampled wire level. Its timings: reset (pulse 500, data 65), read a bit (6, 13), write one (6, 110), write zero (80, 30). These are driver timings, not a HEART specification. The Linux header names the register and no code in that tree uses it. An Octane2 PROM-monitor read after firmware init returned `0x3` (bit 1 done, bit 0 wire high; established, not a reset value). Reset value unknown; settling test for it: a PROM-monitor read right after reset on an Octane (hardware, not assumed here). |
| `0x10000` | IMR0 | 8 | rw | established | Interrupt mask, one per processor at 0x10000 + 8n. `heart_mlreset` (at 0xa80000002003ed30) clears all four, then arms IMR[n] with bits 42+n, 46+n, 59+n and 63. `heart_imr_bits_rmw` (at 0xa80000002003e868) does read-modify-write under a compare-and-swap lock. |
| `0x10008` | IMR1 | 8 | rw | established | As IMR0, processor 1, armed by `heart_mlreset` (at 0xa80000002003ed30). |
| `0x10010` | IMR2 | 8 | rw | established | As IMR0, processor 2, armed by `heart_mlreset` (at 0xa80000002003ed30). |
| `0x10018` | IMR3 | 8 | rw | established | As IMR0, processor 3, armed by `heart_mlreset` (at 0xa80000002003ed30). |
| `0x10020` | SET_ISR | 8 | w | established | Doubleword stores of one bit, from three routines read in full. `sendintr` (`0xa800000020013a2c`) stores `1 << (n + 46)`, a 64-bit shift, to interrupt processor n. `debug_stop_all_cpus` (`0xa800000020013a48`) stores `1 << (42 + i)` for every processor i except the caller. `heart_set_cpu_intr` (`0xa800000020013f10`) stores `1 << a0` with a 32-bit variable shift (`sllv`), so the shift count wraps at 32 and vector 31 gives `0xffffffff80000000` (the 32-bit result is sign-extended), setting bits 31 to 63 together; it is correct for vectors 0 to 30 only; its one direct call (`0xa800000020049d98`, inside `pcibr_force_interrupt`) passes the sign-extended low halfword of what `xtalk_intr_vector_get` returned. Name from the public driver. |
| `0x10028` | CLR_ISR | 8 | w | established (access), inferred (effect) | Every store is a doubleword holding one set bit, the ISR bit just serviced, so a store acknowledges that source (write-one-to-clear is inferred from the callers). `heart_intr` stores `1 << vector` before the handler for vectors 3 to 58 (at 0xa80000002003ff4c) and after it for vectors 0 to 2 (at 0xa80000002003ff0c); vectors 59 and above reach `buserror_intr` with no store. `heartclock_intr` (at 0xa80000002001824c) acknowledges bit 50. `clear_cpu_intr` (at 0xa80000002003ed2c) acknowledges bit 46+n, and the handlers at 0xa80000002003ec84 and 0xa80000002003ecc4 do the same for bits 46+n and 42+n, in the delay slots of their calls to `doacvec` and `debug`. `gfx_flow_alloc` (at 0xa80000002038f4e4) and `gfx_flow_dealloc` (at 0xa80000002038f624) acknowledge bits 1 and 2, the flow-control vectors. |
| `0x10030` | ISR | 8 | r | established (access), inferred (role) | Pending interrupt bits. `chkdebug` (load at 0xa80000002003ece0) tests bit 42+n for its own processor and, when set, acknowledges it through CLR_ISR (at 0xa80000002003ed00) and calls `debug`. `dobuserr_common` (load at 0xa8000000200242d0) polls bit 46+n while it waits for the error lock another processor holds: when set it calls `heart_intr` with that one bit as the mask (call at 0xa8000000200242e0), otherwise it waits 5 microseconds and tries again (at 0xa800000020024a80). Inferred: the unmasked pending word, against IMSR as the masked one. |
| `0x10038` | IMSR | 8 | r | established (access), inferred (role) | Read by `heart_intr` twice: at entry (load at 0xa80000002003febc) and again after each vector (load at 0xa80000002003ff10), each time ANDed with the mask in the routine's second argument; the loop ends when the result is zero, and `ffintr64` picks the vector from it. Inferred: the pending-and-enabled word. With two processors the per-reader meaning is the open question in [dual-processor.md](../../platforms/ip30/dual-processor.md) G6. |
| `0x10040` | CAUSE | 8 | rw | established (access), inferred (role) | Error cause bits, named in the cause bits section. Every bus-error probe reads it and stores the same value back before the probed access: `badaddr` (load at 0xa80000002001c230, store at 0xa80000002001c234), and the same pair in `badaddr_val`, `wbadaddr`, `wbadaddr_val`, `earlybadaddr` and `baerror`; after the access it reads CAUSE again (at 0xa80000002001c2fc) and fails the probe when bit 16 is set. `dobuserr_common` copies it into the error record (load at 0xa800000020024068), writes back a computed set of cause bits (store at 0xa8000000200245fc), stores 1 before the memory scrub (at 0xa80000002002508c) and rereads it (at 0xa80000002002463c) to see whether a cause remains. `heart_mlreset` reads and stores it back (at 0xa80000002003ed74 and 0xa80000002003ed80). Inferred: bits clear when written back as read. |
| `0x20000` | COUNT | 8, 4 | r | inferred | Free-running timer; the kernel clock code reads it as a doubleword and `_get_timestamp` reads the low word at 0x20004. The counter is 52 bits wide and ticks every 80 ns (12.5 MHz, one tick per eight I/O-clock cycles of a 100 MHz I/O clock; established, IRIX 6.5.5 HEART header comments and constants). The OpenBSD SGI HEART driver (`xheart.c`, same commit) reads the counter as a doubleword, truncates it to 32 bits, and sets the timecounter frequency to 12.5 MHz; its header comment says the clock is 400 MHz with the counter at 1/32 of it. Software expectations. An Octane2 measured 12.5011 MHz: 375,407,256 ticks between two monitor reads 30.03 s apart by the host clock, precision about 0.1% from keystroke timing (established, one board). |
| `0x20004` | COUNT, low word | 4 | r | established (access), inferred (role) | `_get_timestamp` (at 0xa800000020011328, read in full) is two instructions: it builds `0xffffffffaff20000` and returns a zero-extending word load from offset +4 (load at 0xa800000020011330), so the caller receives the low 32 bits of the free-running timer, the half of the big-endian doubleword at the higher address. The kernel clock routines (for example `counter_intr`, load at 0xa800000020014400) read the full doubleword at `0x20000` instead. |
| `0x30000` | COMPARE | 8 | - | unknown | Listed by the diagnostic as read-write tested with mask 0xffffff; no kernel, PROM or monitor code touches it (the constant-address fold over the PROMs, `ide` and `symmon` described under the unreached registers finds none). End state: unknown, no software dependency in anything held; whether it is a timer-compare register, its reset value and what it does on a match would need a PROM-monitor read of it and the interrupt-status register while COUNT passes a written value, on an Octane (hardware, not assumed here). The role is established from the IRIX 6.5.7 stand-alone HEART diagnostic: it reads COUNT twice to see it advance, writes COMPARE with a value about 100 delay-lengths ahead of COUNT, polls ISR until bit 50 (the timer vector) is set, clears it through CLR_ISR, and restores COMPARE afterwards. So bit 50 becomes pending when COUNT reaches COMPARE; whether that is on equality or on COUNT passing it, how many COUNT bits are compared, and whether the interrupt repeats are unknown. IRIX itself never writes this register: its scheduler clock is the processor's own count and compare registers, and its `heartclock_intr` only acknowledges bit 50 (established, source). An Octane2 PROM-monitor read after firmware init returned `0xffffff`, while the counter's low 24 bits had passed that value many times and ISR bit 50 was pending (established; the PROM was not seen to write it, so it may be the reset value, inferred). |
| `0x40000` | TRIGGER | 8 | w | unknown (role) | Written twice by the PROM, once in each copy of one routine (`IP30prom.bin`, 6.5.30: stores at `0xbfc00da0` and `0xbfc00da8`, routine `0xbfc00d40` to `0xbfc00db0`; copy at `0xbfc31130`, `0xbfc31138`), read in full with `hostfacts.py` (established): both stores write caller-supplied register values (the second and third argument registers), back to back, the second in the delay slot of a branch on a saved-register flag; the routine is entered only when bit 6 of a word read at `0xbf000104` is clear, otherwise it tail-jumps to `0xbfc17934`. The callers pass exception state: the five entry points at `0xbfc00d5c` to `0xbfc00d98` load CP0 Cause (or CacheErr for a cache error) into the second argument and EPC (or ErrorEPC) into the third, so the two stores write Cause then EPC (established, `IP30prom.bin` 6.5.30; the matching source handler agrees). What HEART does with a write, and what the word at `0xbf000104` is, are unknown; see [platforms/ip30/dual-processor.md](../../platforms/ip30/dual-processor.md), section G9. |
| `0x50000` | PRID | 8 | r | established | Number of the processor doing the read: `getcpuid` (at 0xa800000020011334) and `VEC_dbe` (at 0xa800000020026960) use it as an index 0 to 3 into the per-processor interrupt mask. |
| `0x60000` | SYNC | 8 | r | established (access), inferred (role) | Read six times, all in the `dobuserr_common` memory-scrub path, each one in a step of the scrub: after the store of 1 to CAUSE (at 0xa800000020025090), after the uncached read of the failing location and the CAUSE read-back (at 0xa8000000200250a4), after the MEM_ARB store (at 0xa8000000200250cc), after the rewrite loop (at 0xa8000000200250f0), after the cache flush and before the MEM_ARB restore (at 0xa800000020025114) and after that restore (at 0xa800000020025128). None of the six loaded values is used by the instructions that follow. Inferred: an ordering read that forces the preceding stores out; nothing here shows it orders between processors. |
| `0x100000` | WID_ID | 8, 4 | r | established | Widget identification word, in the low word at widget offset 4: bits 31:28 revision (`heart_rev`), bits 27:12 part number and bits 11:1 manufacturer number (`heart_startup`, same layout for every widget it probes). |
| `0x100008` | WID_STAT | 8 | - | read after firmware init **established** on one machine; reset value and bit meanings unknown | A 64-bit read of the widget block's `+0x8` slot (`0x9000000018000008`, PROM monitor `dump -d -x`) on an Octane2 with HEART revision F returned `0x0000000000000060`: bits 6 and 5 set, the diagnostic's bits 4:0 clear. An owner capture taken after firmware initialisation, so it rules values out but is not a reset value, and says nothing about an Octane's HEART revision. Listed by the diagnostic (mask 0xffff001f); no held code touches it. The public OpenBSD common widget header (`widget.h`, same commit) names offset 0x08 `WIDGET_STATUS` for every widget and gives no HEART meaning; the Linux tree does not define it. Name inferred, contents unknown. End state: unknown, no software dependency in anything held; settling test: a PROM-monitor read right after reset on an Octane (hardware, not assumed here). |
| `0x100010` | WID_ERR_UPPER | 4 | r | inferred | Failing-request address, upper part (filled for widget error types 26 and 23:20, the command-word path; established from the IRIX 6.5.7 handler, which reads it only for those five types; what silicon latches for other types is unknown): the kernel reads the low word (offset 0x14), the PROM the word at 0x10; low 16 bits joined with WID_ERR_LOWER form a 48-bit address in `dobuserr_common`. |
| `0x100018` | WID_ERR_LOWER | 4 | r | inferred | Failing-request address, lower 32 bits (kernel reads offset 0x1c); filled for the same five error types as WID_ERR_UPPER. |
| `0x100020` | WID_CONTROL | 8 | - | unknown | Listed by the diagnostic (mask 0xffffffff); no held code touches it. The public OpenBSD common widget header names offset 0x20 `WIDGET_CONTROL`; no HEART meaning is given. By the common widget register block it would be the widget's control word (inferred for HEART, a sibling hypothesis only); that block's Control register has a system-endianness bit 9 (`WIDGET_SYS_END` in the Crosstalk widget header, `SYS_END` in the Bridge specification, section 3.2.5, table 11, p. 22), and whether HEART's copy does anything is unknown. An Octane2 PROM-monitor 32-bit read of the low word (`0x18000024`) after firmware init returned `0x4218`: bits 14, 9, 4 and 3, so the low nibble is 8, HEART's widget number, and the common block's system-endianness bit 9 reads set (established; whether the chip resets it set or the PROM wrote it is unknown). End state: unknown, no software dependency in anything held; settling tests: a PROM-monitor read right after reset on an Octane, and a write that clears bit 9 followed by a widget-register read, to see whether the byte order of the access changes (hardware, not assumed here). |
| `0x100028` | WID_REQ_TIMEOUT | 4 | rw | inferred | Request timeout: `heart_startup` stores the word 40000 (`0x9c40`) when the halfword `kdebug` is zero and 128 (`0x80`) otherwise, before it registers any widget; `giobr_attach` stores 0x80. Unit: the 6.5.7 sources describe 40 as about 51.2 microseconds, 128 as about 163 microseconds and 40000 as about 50 milliseconds, so one unit is about 1.28 microseconds (inferred from those comments; the PROM source stores 40, which is the `0x28` the Octane2 read; a build switch can skip that store on revision A, a workaround for that revision). |
| `0x100040` | WID_ERR_CMDWORD | 8, 4 | rw | inferred | Command word of the failing request. Reads return the latch; a store clears it (established: `badaddr` stores zero and the error handler stores ones, neither writes a value that is kept). Cleared before every probed access; the kernel reads it as a word at offset 0x44 and takes a read/write flag from bit 7, a command code from bits 7:0 and a source widget from bits 27:24. |
| `0x100048` | WID_LLP | 8 | - | unknown | Listed by the diagnostic (mask 0x3ffffff); no held code touches it. The public OpenBSD common widget header names offset 0x48 `WIDGET_LLP_CFG`; no HEART meaning is given. By the common widget register block it would be the widget's link-layer control (inferred for HEART, a sibling hypothesis only). End state: unknown, no software dependency in anything held; settling test: a PROM-monitor read right after reset on an Octane (hardware, not assumed here). |
| `0x100050` | WID_TARG_FLUSH | 8 | - | unknown | Listed by the diagnostic (mask 0xffffffff); no held code touches it. The public OpenBSD common widget header names offset 0x50 `WIDGET_TFLUSH`; no HEART meaning is given. By the common widget register block it would be the widget's target flush (inferred for HEART, a sibling hypothesis only). End state: unknown, no software dependency in anything held; settling test: a PROM-monitor read right after reset on an Octane (hardware, not assumed here). |
| `0x100060` | WID_ERR_TYPE | 8, 4 | rw | established | Widget error type bits; names and positions from the monitor decode table (see the widget error section). Written back with the value just read after each probe. |
| `0x100068` | WID_ERR_MASK | 8 | rw | inferred | `heart_mlreset` stores 0x3ff62c07 (the only census-visible sites, both stores; the generated access is set by the config, not the census). Read-back is established: the diagnostic's register test writes six patterns and compares the read-back for this register. Role inferred from the name: error types whose bit is set are enabled. |
| `0x100070` | WID_PIO_ERR_UPPER | 8, 4 | r | established | Failed PIO latch: bits 7:0 address bits 39:32, bits 23:22 processor number, bit 15 the write flag: set for a store (established: the IRIX 6.5.7 handler takes bits 18:8 as the system command, tests bit 7 of it and reports a write when it is set; bits 21:20 are an uncached-attribute field it does not use). |
| `0x100078` | WID_PIO_ERR_LOWER | 8, 4 | r | established | Failed PIO latch: address bits 31:0. |
| `0x100090` | WID_PIO_RTO_ADDR | 8, 4 | r | established | PIO read timeout latch: bits 19:18 processor number, bits 17:16 the I/O-space field (`IOSPACE` in the IRIX 6.5.5 HEART header; what its values select is unknown, no held code reads it), bits 15:12 widget port, bits 11:0 address bits 23:12. |

`MEMCFG0` to `MEMCFG3` need two access widths: the PROM reads and writes the first two as doublewords, and word
reads at `0x20 + 4k` appear in four images.

### Diagnostic register-test table (established as what the diagnostic expects)

`ide.IP30` holds a 32-byte-entry table (name, address, mask, flags) at `0xa800000020946560`, 44 entries ending in an
empty name; the routine at `0xa800000020892300` walks it. For an entry whose flag word is exactly 1 it saves the
register, writes each of six patterns (`0x5a5a...`, `0xa5a5...`, `0xcccc...`, `0x3333...`, `0xf0f0...`, `0x0f0f...`)
ANDed with the mask by doubleword store, reads back and compares under the mask, then restores the old value.
Entries tested this way: WID_REQ_TIMEOUT, WID_ERR_MASK, FC0_ADDR, FC1_ADDR, MLAN_CLK_DIV, IMR0 to IMR3, COMPARE.
Entries with flag word 3 (WID_CONTROL, WID_TARG_FLUSH, MEMCFG0 to MEMCFG3) and 0 are not written by that routine;
what flag 3 selects is unknown. The mask is the set of bits the diagnostic expects to hold a value, a statement
about the diagnostic, not a measurement of the chip. Masks are quoted in the table above where they add a field.

## Cause bits (established names, from the kernel and monitor tables)

The kernel holds a 37-entry table of CAUSE bit names (entries of mask, negated bit number, name; at file offset
`0x412ba8` of `unix`) and the monitor holds the same bits under other names (`0x49280` of `symmon.IP30`). The
diagnostic names bit 16 `WIDGET_ERR`. Both tables agree on every position.

| Bit | Kernel name | Monitor name | Grade |
|---|---|---|---|
| 63:60 | PE_SysCorErr3 to 0 | PE_SYS_COR_ERR_3 to 0 | established |
| 44 | PIOWDB_OV | PIOWDB_OFLOW | established |
| 43 | PIORWRB_OV | PIORWRB_OFLOW | established |
| 42 | PIUR_AccessErr | PIU_REG_ACC_ERR | established |
| 41 | BadSysWrErr | SYSAD_WR_ERR | established |
| 40 | BadSysRdErr | SYSAD_RD_ERR | established |
| 39:36 | SysStateErrProc3 to 0 | SYSSTATE_ERR_3 to 0 | established |
| 35:32 | SysCmdErrProc3 to 0 | SYSCMD_ERR_3 to 0 | established |
| 31:28 | NCorSysErrProc3 to 0 | NCOR_SYSAD_ERR_3 to 0 | established |
| 27:24 | CorSysErrProc3 to 0 | COR_SYSAD_ERR_3 to 0 | established |
| 23:20 | DataElmntErrProc3 to 0 | DATA_ELMNT_ERR_3 to 0 | established |
| 16 | WidgetError | WIDGET_ERR | established |
| 7:4 | MemAddrErrProc3 to 0 | MEM_ADDR_ERR_3 to 0 | established |
| 2 | MemAddrErrIO | MEM_ADDR_ERR_IO | established |
| 1 | NCorMemErr | NCOR_MEM_ERR | established |
| 0 | CorMemErr | COR_MEM_ERR | established |

MODE has a matching set of error-enable bits (monitor table at `0x47ca0`, low word): bit 10 BAD_SYSWR_ERE, 9
BAD_SYSRD_ERE, 8 SYSSTATE_ERE, 7 SYSCMD_ERE, 6 NCOR_SYS_ERE, 5 COR_SYS_ERE, 4 DATA_ELMNT_ERE, 3 MEM_ADDR_PROC_ERE,
2 MEM_ADDR_IO_ERE, 1 NCOR_MEM_ERE, 0 COR_MEM_ERE, 16 PE_SYS_COR_ERE; bit 22 SW_RST, 23 COLD_RST, 21 MEM_FORCE_WR,
20 DB_ERR_GEN, 18 CACHED_PIO_EN, 15 GLOBAL_ECC_EN, 14 IO_COH_EN, 13 INT_EN, 12 DATA_CHK_EN, 11 REF_EN; bits 63:60
DIS3 to DIS0. These are the names and positions the monitor prints; what each bit does to the chip is inferred from
the names, except bit 22 (below).

## Mode register bits (IRIX 6.5.7 source)

The IRIX 6.5.5 HEART header (same layout as 6.5.7) names every MODE bit, including the ones the monitor table above
omits. Names and positions are established; what a bit does to the chip is established only where the use column says so.

| Bits | Name | What shipped code does with it |
|---|---|---|
| 63:60 | `PROC_DISABLE` | One disable bit per processor; the PROM and kernel set and clear them to park and start processors |
| 59:57, 56:54, 53:51 | `MAX_PSR`, `MAX_IOSR`, `MAX_PEND_IOSR` | Three-bit request limits (processor, I/O, pending I/O). No held source writes them; the Octane2 read shows 4 in each |
| 50:48 | `TRIG_SRC_SEL` | Trigger pin source, see [SYNC and TRIGGER](#sync-and-trigger) |
| 43:40 | `PIU_TEST_MODE` | Four-bit field; no held source writes it, meaning unknown |
| 39:36 | `GP_FLAG` | Four general-purpose flag bits for software (name only; no held 6.5.7 source uses them) |
| 35:32 | `MAX_PROC_HYST` | Four-bit field, no held source writes it, meaning unknown |
| 28, 27, 26 | `LLP_WRST_AFTER_RST`, `LLP_LINK_RST`, `LLP_WARM_RST` | Bit 26 makes HEART send a warm link-layer reset packet to the Crossbow, which resets every link on its ports (source comment, established). The PROM library asserts it with a MODE store, waits two COUNT ticks (160 ns), stores the value back with it clear, then waits 100 ticks (8 microseconds) for the links to reconnect, and then waits 5 ms for the serial chip. Nothing held writes 28 or 27; their meaning is unknown |
| 25 | `COR_ECC_LCK` | Correctable-ECC lock. The PROM library's default MODE word sets it (below) and the diagnostic clears it, with 21, 20 and 19, before its ECC tests and restores it after; what it blocks is unknown |
| 24 | `REDUCED_PWR` | No held source uses it; meaning unknown |
| 23, 22 | `COLD_RST`, `SW_RST` | The 6.5.7 PROM library and flash code request a restart with bit 22 (a read-modify-write that ORs it in); no held 6.5.7 source sets 23 |
| 21 | `MEM_FORCE_WR` | Force a write to memory. The PROM sets it for its RAM probe and clears it before the stack set-up; the kernel's error handler sets it around the store that rewrites a doubleword with a bad check code, because HEART does read-modify-write for doubleword stores (source comment). The processor-cache test also sets it (established for the uses) |
| 20, 19 | `DB_ERR_GEN`, `SB_ERR_GEN` | Make a store write a double-bit or single-bit ECC error; the kernel and diagnostic set one, store a word, restore MODE and read back (established). The diagnostic's ECC test first clears 25 and 21 and sets 15, 13, 12 and the error enables |
| 18, 17 | `CACHED_PIO_EN`, `CACHED_PROM_EN` | 17 is set by the PROM after its early checks so the rest of the PROM runs cached, and cleared before the RAM probe (established) |
| 16 | `PE_SYS_COR_ERE` | Error enable for processor SysCorErr, grouped with the other enables below |
| 15, 14, 13, 12, 11 | `GLOBAL_ECC_EN`, `IO_COH_EN`, `INT_EN`, `DATA_CHK_EN`, `REF_EN` | The PROM library's default sets 15, 13, 12 and 11; it sets 14 only for an R10000-class processor ([STATUS](#register-inventory)); the memory tests set 15 |
| 10:0 | `BAD_SYSWR_ERE` to `COR_MEM_ERE` | Error enables for the matching CAUSE bits; the memory tests set the four memory-error enables (`MEM_ERE`) with 15 |

The PROM library's default MODE word, ORed into the value it reads so processor-disable and cache bits survive, is bits 25, 16,
15, 13, 12, 11, 10, 7, 6, 5, 4, 3, 2, 1 and 0 (`COR_ECC_LCK`, `PE_SYS_COR_ERE`, `GLOBAL_ECC_EN`, `INT_EN`, `DATA_CHK_EN`,
`REF_EN`, `BAD_SYSWR_ERE`, `SYSCMD_ERE`, `NCOR_SYS_ERE`, `COR_SYS_ERE`, `DATA_ELMNT_ERE`, `MEM_ADDR_PROC_ERE`, `MEM_ADDR_IO_ERE`,
`NCOR_MEM_ERE`, `COR_MEM_ERE`), plus 14 and 8 or 9 depending on the processor kind. It also writes WID_ERR_MASK with every
recognised error type (`0x3ff7fc0f`), and the Octane2's `0x3ff7fc0f` read matches (established, source).

Linux's public header for this chip (`arch/mips/include/asm/sgi/heart.h` at db2ddb87143519e20a95aa36c60b36107b736a58)
names the same bits BAD_SYSRD_ERR (40), BAD_SYSWR_ERR (41), PIUR_ACC_ERR (42), WIDGET_ERR (16), PIORWRB_OFLOW (43) and
PIOWDB_OFLOW (44). The positions agree with the table above. Names and positions: established.

## Widget error type bits (established names)

The monitor's decode table for WID_ERR_TYPE (at `0x48100`) names: bit 0 PIO_WCR_ACC_ERR, 1 PIO_XTLK_ACC_ERR, 2
PIO_WR_TIMEOUT, 3 PIO_RD_TIMEOUT, 10 and 11 (named `LLP_TX_CNT_255` and `LLP_RCV_CNT_255` in the IRIX header, absent from the monitor table: probably the transmit and receive LLP counters reaching 255, inferred from the names), 12 LLP_TX_RETRY, 13 LLP_TX_RETRY_TIMEOUT, 14 LLP_RCV_SQUASH_DATA, 15
LLP_RCV_CB_ERR, 16 LLP_RCV_SN_ERR, 17 LLP_RCV_LNK_RST, 18 LLP_RCV_WARM_RST, 20 IOR_INT_VEC_WARN, 21 IOR_INT_VEC_ERR,
22 IOR_CMD_WARN, 23 IOR_CMD_ERR, 24 IORWRB_OFLOW_ERR, 25 IO_UNEXPECTED_RESP_ERR, 26 IO_BAD_FORMAT, 27 IO_NONHEAD, 28
XBAR_CREDIT_UNDER, 29 XBAR_CREDIT_OVER. WCR is "widget configuration register": the IRIX 6.5.7 error handler describes bit 0 as a processor access to the widget configuration registers that went wrong, for example a store to a read-only register, a wrong data size, bad alignment or reserved space (established).

## Interrupt vectors (established names, from the monitor table at `0x48858`)

Vector names by ISR bit: 63 HEART_EXC, 62 to 59 BERR3 to BERR0, 58 XBOW, 57 BASEIO, 56 to 51 WIDE to WID9 (widgets
14 to 9), 50 TIMER, 49 to 46 IPI3 to IPI0, 45 to 42 DBG3 to DBG0, 41 POWER, 40 ACFAIL, 15 ETHER, 14 SERIAL, 2 FC1,
1 FC0, 0 IRQ; the other bits print as `vecN`. The kernel agrees on the processor-specific groups: `heart_mlreset`
arms IMR[n] with bits 42+n (DBG), 46+n (IPI), 59+n (BERR) and 63 (HEART_EXC). Priority levels (bit 63 to 51 level 4, 50 level 3, 49 to 32 level 2, 31 to 16 level 1, 15 to 0 level 0) are **established** from the IRIX 6.5.7 HEART header (IRIX source tree): `HEART_INT_LEVEL4` to `HEART_INT_LEVEL0` give the same bit ranges. Which pin each level drives: level 4 drives Cause IP6 (bit 14), 3 IP5, 2 IP4, 1 IP3, 0 IP2. The IRIX header's "IP7" for level 4 numbers the pins from one (its own "IBIT7"); the Linux header says IP6, and the kernel's probe routines test Cause bit 14 for the level-4 bus error (see [dual-processor.md](../../platforms/ip30/dual-processor.md) G5).

Linux's header at the same commit names the level-4 vectors `HEART_L4_INT_XWID_ERR_9` to `XWID_ERR_F` for 51 to 57 (so
57 is `XWID_ERR_F`, where the monitor says BASEIO), `XWID_ERR_XBOW` for 58, `CPU_BUS_ERR_0` to `_3` for 59 to 62 and
`HEART_EXCP` for 63. `HEART_L4_INT_MASK` is 0xfff8000000000000 (bits 63 to 51) on processor pin IP6. Names: established
from the Linux header. Vector 57 is the error vector of widget 15, which is the base I/O widget on an Octane: the allocator gives a widget's error interrupt the vector `51 + ((widget + 7) & 7)`, so widget 15 gets 57 (established, IRIX 6.5.7 source), and the Bridge of the base I/O board sits at widget 15 (its flash-enable register is at `0x1f000024`, [flash](../../platforms/ip30/flash.md)). The monitor's BASEIO and Linux's XWID_ERR_F therefore name the same vector.

### Which vector IRIX gives a device interrupt (6.5.30 kernel, read in the listing)

Established for the algorithm; nothing here is a measurement of HEART.

- `do_heart_intr_alloc` (K@0xa80000002003f890) has two cases. When the request carries the error flag (bit 0 of the device descriptor's flags) the vector is the widget
  error vector `51 + ((widget + 7) & 7)` (K@0xa80000002003f9a8 to 0xa80000002003f9bc); the bit is removed from the free map. Otherwise the vector is not fixed by
  the widget: it is allocated.
- Allocation: `heart_intr_swlevel_to_hwlevel` (K@0xa80000002003ea74) maps the request's software level to a hardware level, 2 when the software level is at or above
  one kernel threshold, 0 when it is below a second, else 1 (the two thresholds are the kernel words `swlevel_thread_hi` = 250 and `swlevel_thread_med` = 240, so a software level of 250 or more gives 2, below 240 gives 0 and 240 to 249 gives 1; the words are in `heart.o` `.sdata` +0x24 and +0x28 and in the linked kernel at 0xa8000000204a776c and 0xa8000000204a7770, and `heart_intr_swlevel_to_hwlevel` (`heart.o` 0x20c and 0x224) is the only reader; the word after them, `swlevel_thread_lo` = 5 (+0x2c, kernel 0xa8000000204a7774), is referenced by no routine in `heart.o`, and `heart_intr_level_alloc` below reads none of the three). The routine at
  K@0xa80000002003eac8 then takes the lowest set bit of the free-vector word (gp-28824) inside that level's group, clears it with a load-linked/store-conditional loop
  (K@0xa80000002003e9cc) and returns its number, or -1 when the group is full. The groups are level 0 bits 15:0, level 1 bits 31:16, level 3 bit 50 and level 4
  bits 63:51; level 2 uses the mask 0x0003ffff00000000, bits 49:32 (`heart.o` `.lit8` +0, read 2026-12-10, matching the header's range). On a HEART revision below 3 a level-0 request starts at 31:16, not 15:0 (the VPro paragraph below).
- **VPro on this host** (read 2026-12-10). The VPro driver allocates five interrupt objects from one duplicated descriptor ([the IP35 page](../../platforms/ip35/graphics-widget-attach.md) has the shared part). The descriptor has no error flag, so each object takes the second case above. Its software level is the driver's thread priority when the widget has a driver and no stored default descriptor, else the kernel word `default_intr_pri` = 200 (`.sdata` 0xa8000000204a70dc); a negative level also falls back to 200. Both candidates (200, and a never-set priority of 0: the setter was not found for this driver, whose master-file line has no thread flag) are below 240, so the hardware level is **0 (inferred)**.
  `heart_intr_level_alloc` (`heart.o` 0x260, read in full) then depends on the HEART revision (`heart_rev`, the top nibble of the widget identification word). A level-0 request on revision 3 or later takes the lowest free bit of 15:0, then of 31:16, then of 49:32 (the mask in `heart.o` `.lit8` +0 is 0x0003ffff00000000). On an earlier revision it skips 15:0 and takes the lowest free bit of 31:16, then of 49:32. The one Octane2 capture held (revision F, in the WID_STAT row above) is on the first branch, whichever way the letter is numbered. The free-vector word `heart_ivec_free` starts as 0x07f803fffffffff8 (`.sdata` 0xa8000000204a7758), so bits 3 to 15 are free at boot and the first free bit is 3: with nothing allocated first, objects 0 to 4 get vectors 3 to 7 (**established**; any earlier allocation, such as the I/O bridge's, moves them). Bits 41:32 are free at boot in the level-2 group (0x3ff in the upper word). `graphics_intr_pri` = 225 (`0xa8000000204a70fc`) is a software level that only the graphics paths use.
- So IRIX's choice for a Bridge-routed device (the Bridge's interrupt address register carries the vector) is "lowest free ISR bit of the level group", first come
  first served in attach order. No fixed bit per slot or per widget exists, and a model or HAL may use any free bit in the right level. OpenBSD allocates bits 3 to 15 for Bridge
  sources and Linux chooses its own, so the hardware accepts more than one assignment (inferred from three software choices working).
- Dispatch (`heart_intr`, K@0xa80000002003fe98): reads `0x10038` (masked status), ANDs it only with the argument mask for the pin that fired, takes the highest set bit
  (`ffintr64`), clears it with a write to CLR_ISR `0x10028` before the handler for vectors 3 to 58 and after it for vectors 0 to 2 (stores at 0xa80000002003ff4c and 0xa80000002003ff0c), sends vectors 59 and up to the bus-error
  routine, then re-reads `0x10038` until nothing is left. It never ANDs with the processor's own mask, which is why the per-reader meaning of `0x10038` matters
  ([dual-processor.md](../../platforms/ip30/dual-processor.md) G6).

## Access sequences (established unless marked)

- **Soft reset.** The PROM routine at `0xffffffffbfc30b6c` loads MODE, ORs bit 22, stores it, and loops
  re-reading MODE: it waits for the reset to take hold. Another PROM routine (`0xffffffffbfc358bc`) sets bit 21,
  then stores zero doublewords over a 128-byte-aligned block (a memory initialisation: role of bit 21 inferred).
- **Probe an address that may not answer** (`badaddr`, `badaddr_val`, `wbadaddr`, `wbadaddr_val`, and the early
  forms, all in `unix`, `wbadaddr` and `badaddr` read in full). With interrupts off (coprocessor 0 Status 0xa0):
  read WID_ERR_TYPE (the doubleword at widget `+0x60`), store a doubleword zero at `+0x40` (the reset routine
  stores only the word at `+0x44`), read the doubleword at `+0x0` into `$zero` as a flush, store the saved
  WID_ERR_TYPE value back, read CAUSE and store the same value back, read PRID as a flush; mark the thread no-fault; do the access
  (a load of 1, 2, 4 or 8 bytes for `badaddr`, a store of zero of that width for `wbadaddr`); flush with PRID and
  WID_ID reads and a sync (twice for `wbadaddr`, which then reads the word at uncached physical address 0). Then the
  failure test: coprocessor 0 Cause bit 14 (the IP6 line) pending, or CAUSE bit 16 (WIDGET_ERR) set. Either sends
  the routine to `baerror`, which repeats the clear sequence and reports failure. The probe never tests CAUSE
  bits 40, 41 or 42.
- **Interrupt dispatch** (`heart_intr`, `0xa80000002003fe98`, read in full). Reads IMSR (`+0x10038`), ANDs it with
  the mask passed as the second argument and returns when the result is zero. Otherwise it hands the result to
  `ffintr64`, which returns the number (0 to 63) of the highest set bit (established: its source in the IRIX 6.5.7 kernel is a branch-free binary search from the top bit down, and the caller treats a vector above 58 as a bus error or HEART exception), and dispatches that vector. The highest pending vector is therefore served first, so the error vectors outrank every device vector.
  Vectors below 59 use the 64-byte `heart_ivec` entry: the handler pointer at `+0` and its argument at `+8`,
  called with `jalr` at `0xa80000002003ff98`. When the word at entry `+24` has bit `0x1000` set, the routine
  instead takes the semaphore at entry `+32`: `valusema`, then `vsema` when the value is below 28673, `cvsema`
  otherwise, and it does not call the handler itself. CLR_ISR (`+0x10028`) is written with the vector's bit
  before the handler or semaphore step for vectors 3 to 58 (the test at `0xa80000002003ff34`), and after it
  for vectors 0 to 2 (`0xa80000002003ff00`). Vectors 59 and above go to `buserror_intr` with the routine's first
  argument and CLR_ISR is not written for them. After each vector it re-reads IMSR and loops until the masked value is zero. On exit it adds a count to a word at
  `+208` of the record whose pointer is at `0xffffffffffffc488`, with `ll`/`sc`: the number of vectors served minus
  one (a counter in `s0` goes up in the delay slot of the loop test after every vector, and `addiu -1` at
  `0xa80000002003ffb0` is applied on exit), so one vector adds 0 and none pending adds -1.
- **Reset of the controller state** (`heart_mlreset`, `0xa80000002003ed30`, 164 bytes, read in full). It first calls
  `getcpuid`. The stores in the order issued: a doubleword zero to WID_ERR_MASK (widget `+0x68`); WID_ERR_TYPE
  (`+0x60`) read and stored back; a word zero (`sw`) at `+0x44`, the command-word slot; CAUSE (`+0x10040`) read
  and stored back; `0x3ff62c07` to WID_ERR_MASK; doubleword zeros to IMR0 to IMR3; and last the calling
  processor's mask, `(1 << (n+46)) | (1 << (n+59)) | (1 << (n+42)) | (1 << 63)`. The CAUSE write-back was
  missing from the earlier description. `heart_mp_intr_init` (`0xa80000002003edd4`, read in full) stores that
  same mask for the processor in its argument and touches nothing else.
- **Interrupt-mask read-modify-write** (`heart_imr_bits_rmw`, `0xa80000002003e868`, read to its final return and the
  retry path). Arguments: the processor (`a0 & 3`), a clear mask (`a1`) and a set mask (`a2`). It computes
  `(old & ~a1) | a2` for IMR[n] at `+0x10000 + 8n`, issues the store in the delay slot of the call to `flushbus`,
  and returns the old value. A per-processor lock doubleword at `heart_ivec + 4160 + 8n` (free is -1) is skipped
  when it already holds the caller's processor id (the halfword at `0xffffffffffffc3a0`). Otherwise the routine
  raises the priority level with `spl7`, swaps the lock from -1 to that id with `compare_and_swap_int64`, writes
  the mask, stores -1 to release the lock and calls `splx`. A failed swap restores the level and retries.
- **Data bus error** (`VEC_dbe`, read in full). Reads PRID, removes bits 59+n and 63 from IMR[n] before it
  continues to the generic trap path, so the per-processor error vector and HEART_EXC do not fire again while the
  exception is handled.
- **Vector allocation for widget errors** (`do_heart_intr_alloc`, `0xa80000002003f890`, read in full). When bit 0 of
  the descriptor's flags is set, the vector is `51 + ((widget + 7) & 7)`, with the widget number from
  `xwidget_info_id_get` (`0xa80000002003f9a8` to `0xa80000002003f9b4`): widgets 9 to 15 get 51 to 57 and widget 0
  gets 58. Widget 8 (HEART itself) also computes 58. Only the low three bits of the sum count, so widgets 1 to 7
  compute 51 to 57 as well and would share a vector with widgets 9 to 15. The routine takes that vector out of the
  free-vector word `heart_ivec_free` with an `lld`/`scd` AND-NOT (the unlabelled routine called at
  `0xa80000002003f9bc`, at `0xa80000002003e9a8`, with `1 << vector`) and stores the vector at byte `+5` of the 48-byte record it returns. Without the flag it takes the
  software level from the device descriptor and does not use this formula.

## Error handling in the kernel (`dobuserr_common`, read for the cause paths below)

`dobuserr_common` takes a lock, snapshots MODE, CAUSE, PIU_ERR, BERR_MISC, BERR_ADDR, MEM_ERR, BAD_MEM and the
widget error registers into a per-processor record, decodes the faulting address from the load or store at the
exception address, and converts it to a widget with `heart_paddr_to_port` (decompiler output read against the
listing, so the decode is read, not read in full). The message strings below are the ones the calls print
(checked against the small-data string base). Paths, in the order the routine tests them:

1. **Bits 41 and 40 and the system address bits 31:24** (mask `0x300ff000000`, a word in the small-data area): if
   BERR_MISC bits 22:21 equal this processor, the error address is BERR_ADDR bits 39:0, the record is flagged read
   (bit 40), write (bit 41) and passed to `heart_error_refine`; the message is "Heart Bus Error". When the faulting
   address decodes to a widget and WID_ERR_TYPE bit 3 is set, CAUSE is treated as if bit 16 were set too.
2. **Widget error (bit 16).** Any of WID_ERR_TYPE bits 29:28, 25:24, 17:16, 13 (mask `0x33062000`) is fatal ("Fatal
   Heart Widget Error"); bits 26 and 23:20 (mask `0x4f00000`) take the command-word path (WID_ERR_CMDWORD,
   WID_ERR_UPPER and LOWER; "Heart Widget Error"); bit 3 takes the read-timeout path (WID_PIO_RTO_ADDR; "Heart PIO
   Read Timeout Error"); bits 2:0 take the PIO error path (WID_PIO_ERR_UPPER and LOWER: address bits 39:0, processor
   bits 23:22 of UPPER; "Heart Widget PIO Error"). The LLP bits are only counted.
3. **Memory errors (CAUSE bits 1:0)**: when only bit 0 (correctable) is set the routine stores 1 to CAUSE, sets
   MEM_ARB bit 20, rewrites the failing location (address MEM_ERR bits 33:0) and restores MEM_ARB (a scrub) and logs
   the DIMM; any other combination is fatal. Bits 7:4 and 2 not read.
4. **PIU register access (bit 42)**: if PIU_ERR bits 21:20 equal this processor, the routine builds the physical
   address `0x0ff00000 | PIU_ERR[19:3]`, compares it with the decoded faulting address (the result is only
   recorded) and panics with the message "Heart PIU Register Access Error".

## Reset expectations

The processor's byte order is set by the mode word HEART is inferred to send over SysAD at power-on or cold reset; no HEART register,
no flash field and no shipped software selects it, and where the word comes from is unknown. What a little-endian processor would see
through HEART, Xbow and Bridge, and the search of every shipped IP30 object for any use of byte order, are in
[platforms/ip30/reset-byte-order.md](../../platforms/ip30/reset-byte-order.md) (sections 1, 5 and 6).

Established: `heart_mlreset` (above) is the kernel's whole reset of interrupt masks and widget error state.
Unknown: reset values of all registers (no held code reads a register to compare it with a reset value; the
diagnostic's "Heart cause was not reset" and "Heart ISR was not reset" messages say CAUSE and ISR are expected to
read zero after its reset routine, which is a statement about the diagnostic).

## Against the public driver (reported after the reading above)

No HEART specification is held, so there is no specification comparison. The public Linux header
(`heart.h`, v6.12) was compared with every register above.

Agreements:
- Every PIU offset the code reaches, 0x0 to 0xa8, 0x10000 to 0x10040, 0x20000, 0x40000, 0x50000, 0x60000, matches
  a Linux register (mode, memory, flow control, status, bus error, memory error, PIU access error, mask, set and
  clear status, status, masked status, cause, count, trigger, processor id, sync). The diagnostic's COMPARE at
  0x30000 matches Linux `compare`.
- All 37 CAUSE bit positions in the kernel and monitor tables equal Linux `HC_*`; all 27 MODE bit positions
  the monitor prints equal Linux `HM_*`; vectors 51 to 63 equal Linux `HEART_L4_INT_*` in count and order (widget
  vectors, per-processor bus errors, HEART_EXC). The `+0x0ff00000` base equals Linux `HEART_XKPHYS_BASE`.
- The BERR_ADDR and BERR_MISC roles (error address, error context) fit Linux's guessed `bus_err_addr`,
  `bus_err_misc`; Linux labels both "likely" and gives no fields.

Conflicts and gaps:
- Linux leaves BERR_MISC, PIU_ERR, MEM_ERR and the widget block undocumented; the kernel decode above supplies
  fields (processor numbers, address bits). Nothing in the public header contradicts them.
- MODE bit 17 `CACHED_PROM_EN` is in Linux but absent from the monitor's table; the monitor table has the same
  entries otherwise. Not a contradiction, the monitor may simply not name it.
- MEMCFG density field (Linux bits 24:22, mask `0x01c00000`) is outside the diagnostic's expected mask
  `0x803f01ff` per word; the diagnostic does not test it.
- Linux says `MEMCFG` reads are right only as 32-bit; the PROM reads and writes the first two as doublewords.
  The diagnostic's mask repeats one 32-bit layout in both halves, which fits two banks per register; not a
  conflict, but a doubleword read's meaning is unproven.
- Linux uses vectors 46 and 47 for reschedule and 48 and 49 for call-function interrupts; the monitor names 46
  to 49 IPI0 to IPI3 and the kernel arms 46+n per processor. A software convention, not a hardware difference.

### OpenBSD SGI driver and common widget header

The OpenBSD SGI port at commit 7011342f6a72 (`sys/arch/sgi/xbow/xheartreg.h`, `xheart.c` and `widget.h`) was read after
the reading above. No HEART specification is held, so every item below is established from a public driver.

Agreements:
- Level masks: level 4 is bits 63:51, level 3 bit 50, level 2 bits 49:32, level 1 bits 31:16 and level 0 bits 15:0. This
  is the grouping in the interrupt vectors section.
- Bus-error bits 59+n, debugger bits 42+n, IPI bits 46+n and the power switch at bit 41, the timer at bit 50, and the
  widget 0 error at bit 58 and the widget 9 to 15 errors at bits 51 to 57, all match the names above.
- The common widget slots `+0x08`, `+0x20`, `+0x30`, `+0x38`, `+0x48` and `+0x50` have the names given in the register
  table. The header says common registers are 32 or 64 bits wide depending on the register.

Conflicts:
- Widget 8 error: OpenBSD names ISR bit 63 (`HEART_ISR_WID08_ERROR`) for HEART's own widget error. The IRIX allocation
  formula gives widget 8 the vector 58, the same as widget 0. The published `ide` transcript
  (error type `0x8` in HEART's own widget block, CAUSE `0x10000`, ISR `0x8004000000000000`) shows an error in that block
  raising ISR bit 63 with bit 58 clear (established for that error). Whether any HEART widget error reaches bit 58 is unknown;
  it would be settled by provoking each error type in WID_ERR_TYPE and reading ISR.
- Interrupt enables: OpenBSD zeroes the four masks at attach and enables only the bits it allocates (Bridge sources are
  bits 3 to 15). The IRIX reset arms bits 42+n, 46+n, 59+n and 63 on each processor. An Octane2 PROM-monitor read of mask 0 after firmware init
  returned `0x8c0002000000003d` (bits 63, 59, 58, 41, 5, 4, 3, 2 and 0; established, masks 1 to 3 zero), which is neither set (the PROM's bits 59 and 63 are there, the 42+n and 46+n bits are not). The power-on
  mask and which set is correct for hardware are unknown; a mask read before any firmware write would settle them.
- Counter rate: OpenBSD sets the timecounter to 12.5 MHz, as a 400 MHz clock divided by 32. One Octane2 measured 12.5011 MHz (see the register table), so the two agree.

## Routines in the IP30 `heart.o` build

Each routine below was read in full from the shipped `heart.o` at the address given. The entries describe the instructions as
issued, including delay slots, which run before the branch or call they belong to.

- `heart_intr_alloc` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x11ec`, 28 bytes, read in full, established): saves `ra` in a
  16-byte frame, calls `do_heart_intr_alloc` at `0x11f4` with `a0` to `a2` unchanged and `a3` set to 0 in the call's delay slot, and
  returns that call's result in `v0`. The only other instructions restore `ra` and the stack pointer.
- `heart_intr_alloc_nothd` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1208`, 28 bytes, read in full, established): the same frame
  and call as `heart_intr_alloc`, calling `do_heart_intr_alloc` at `0x1210` with `a3` set to 1 at `0x1214`. It returns that call's
  result in `v0`.
- `heart_intr_bits_free` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x120`, 32 bytes, read in full, established): ORs `a0` into the
  64-bit word `heart_ivec_free` with an `lld`/`scd` pair at `0x124` and `0x12c`. The `beql` at `0x130` repeats the pair while the `scd`
  flag left in `v1` is zero. It makes no calls. `v0` holds the address of `heart_ivec_free` on return, not a status.
- `heart_intr_bits_take` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x140`, 36 bytes, read in full, established): clears the bits set
  in `a0` from `heart_ivec_free`. It inverts `a0` at `0x144` and ANDs the result into the word with an `lld`/`scd` pair at `0x148` and
  `0x150`. The `beql` at `0x154` repeats the pair while the `scd` flag left in `a0` is zero. It makes no calls and returns the address
  of `heart_ivec_free` in `v0`.
- `heart_intr_free` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1224`, 60 bytes, read in full, established): reads the byte at offset
  5 of the record in `a0`. It calls `heart_intr_bits_free` at `0x123c` with `1 << byte`, the shift done by the `dsllv` in the call's
  delay slot. It then restores the record pointer and calls `kmem_free` at `0x1248` with `a1` 48 (0x30). It returns `kmem_free`'s
  result.
- `heart_intr_bit_alloc` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x164`, 168 bytes, read in full, established): ANDs the request
  in `a0` with the word `heart_ivec_free`. If nothing requested is free it returns -1 from `0x204` (the delay slot at `0x208` sets
  `v0`). Otherwise `a4` becomes the lowest requested free bit, `a3 & -a3`, formed at `0x170` to `0x17c`. An `lld`/`scd` pair at `0x184`
  to `0x190` clears that bit from the word. If the `lld` value no longer has the bit set, the branch at `0x1a0` reloads the word at
  `0x1a4` and starts again at `0x16c`. After a claim, two shift loops count the position of the single set bit of `a4` into `v0`: 8-bit
  steps from `0x1a8` to `0x1d0`, then 1-bit steps from `0x1d4` to `0x1f8`, so the result is the bit number of `a4`.
- `heart_error_handler` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x15fc`, 52 bytes, read in full, established): returns 0 when `a2`
  is zero (`v0` is set to 0 at `0x1600` and the `beq` at `0x160c` jumps to the return at `0x1628`). When `a2` is nonzero it loads the
  pointer at `gp-30712`, adds 160 in the call's delay slot, and calls `ioerror_dump` at `0x1618` with that address as `a0`. After the
  call it sets `v0` to 10 at `0x1624`, so the routine returns 10 on that path.
- `heart_rev` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1978`, 40 bytes, read in full, established): returns the cached word
  `the_heart_rev` when it is zero or positive (the `bltz` at `0x197c` is not taken). When the cached word is negative it loads the
  pointer `0x9000000018000004` from the literal pool at `gp-30672`, reads the word at that address, shifts it right by 28, stores the
  result to `the_heart_rev` in the delay slot of the return at `0x1998`, and returns it. The word read is the widget identification
  word at widget offset 4.
- `heart_widget_num` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x83c`, 40 bytes, read in full, established): calls
  `xwidget_info_get` at `0x844` with its argument unchanged, passes the result as the argument of `xwidget_info_id_get` at `0x84c`
  (the move at `0x850` sets `a0` from `v0`), and returns that call's result masked to its low byte (`andi` at `0x858`).
- `clear_cpu_intr` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x4b0`, 24 bytes, read in full, established): builds `1 << (a0 + 46)` in
  `at` with `dsllv` and stores the doubleword to `0xffffffffaff10028`, the register at HEART offset `0x10028` (the register the table
  above calls CLR_ISR). It makes no calls and returns with `v0` holding `0xffffffffaff10000`.
- `heart_intr_swlevel_to_hwlevel` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x20c`, 84 bytes, read in full, established): when
  `a0` is negative it calls `cmn_err` at `0x24c` and returns -1. Otherwise it returns 2 when `a0` is at or above
  `swlevel_thread_hi`, 1 when `a0` is at or above `swlevel_thread_med` but below `swlevel_thread_hi`, and 0 when `a0` is below
  `swlevel_thread_med`.
- `heart_addr_xio_to_kva` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xa28`, 56 bytes, read in full, established): calls
  `heart_addr_xio_to_phys` at `0xa30` with its argument unchanged. A zero result is returned as zero (the `beq` at `0xa40` jumps to
  `0xa58`). A nonzero result is ORed with `0x9000000000000000`, which the code builds as -7 shifted left by 60 (`dsll32` by 28 at
  `0xa48`), and returned.
- `heart_intr_cpu_get` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x13a4`, 28 bytes, read in full, established): loads the halfword at
  `a0 + 36`, scales it by 16, and adds it to the `pdaindr` array base (the pointer is at `gp-30688`). It loads the doubleword at element
  offset 8 and returns the word at offset 1764 of that pointer. It makes no calls.
- `heart_piomap_free` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xb20`, 28 bytes, read in full, established): calls `kmem_free` at
  `0xb28` with `a0` unchanged and `a1` 40 (0x28), and returns its result.
- `heart_dmamap_free` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xc10`, 28 bytes, read in full, established): calls `kmem_free` at
  `0xc18` with `a0` unchanged and `a1` 12 (0xc), and returns its result.

- `heart_intr_cpuid_get` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x13c0`, 8 bytes, read in full, established): returns the
  sign-extended halfword at `a0 + 36`, the field that `heart_intr_cpu_get` above reads as its processor index. It makes no calls.
- `heart_piomap_addr` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xb3c`, 20 bytes, read in full, established): returns
  `a1 + [a0+24] - [a0+8]`. It loads the doublewords at `a0 + 24` and `a0 + 8`, adds `a1` to the first, subtracts the second and
  returns the difference in `v0`. It makes no calls.
- `heart_dmamap_addr` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xc2c`, 32 bytes, read in full, established): sets `a0` from `a1`
  and `a1` from `a2` before its call, then calls `heart_addr_phys_to_xio` at `0xc38` with those two values. It returns that call's
  result in `v0`, and keeps `ra` in a 16-byte frame.
- `heart_init` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x5b0`, 44 bytes, read in full, established): calls
  `xwidget_driver_register` at `0x5c8` with `a0` 0xc001, `a1` 54 (0x36), `a3` 0, and `a2` set to the pointer in the small-data pool
  at `gp-30712` plus 96 (the `daddiu` in the call's delay slot at `0x5cc`). It returns that call's result.
- `heart_intr_disconnect` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1334`, 112 bytes, read in full, established): reads the
  doubleword at `a0 + 24`, the byte at `a0 + 5` (the vector) and the halfword at `a0 + 36` (the processor). It calls
  `heart_imr_bits_rmw` at `0x135c` with the processor, `1 << vector` (the `dsllv` in the delay slot) and `a2` 0. It then writes the
  vector's table entry, which is `heart_ivec` (from the small-data pool) plus `vector << 6`: `heart_stray_intr` at offset 0 and the
  vector number at offset 8 (`0x1374` to `0x137c`). If the doubleword read from `a0 + 24` is nonzero it calls that pointer at `0x1394`
  with the original `a0`, and returns that call's result. Otherwise it returns `heart_imr_bits_rmw`'s result.

- `heart_provider_startup` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x13c8`, 8 bytes, read in full, established):
  the whole body is `jr ra` at `0x13c8` with a nop in its delay slot at `0x13cc`. Nothing is stored and no call is
  made, so the caller's `v0` is what it returns.
- `heart_provider_shutdown` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x13d0`, 28 bytes, read in full, established):
  opens a 16-byte frame and saves `ra` at `0(sp)` (`sd` at `0x13d4`). It calls `xtalk_provider_unregister` at `0x13d8`
  with `a0` unchanged from entry, restores `ra` at `0x13e0`, and returns the callee's result in `v0`. The frame is
  popped in the delay slot of the `jr` at `0x13e4`.
- `heart_error_devenable` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x179c`, 8 bytes, read in full, established):
  the `jr ra` at `0x179c` carries `or v0,zero,zero` in its delay slot at `0x17a0`, so the constant 0 is the return
  value. The routine makes no call.
- `heart_intrd` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x17a4`, 52 bytes, read in full, established): saves `ra`
  and `s8` in a 16-byte frame and keeps the record pointer in `s8`. It loads the doubleword at record offset 0 into
  `at` and calls through `at` at `0x17b8`, with `a0` set from the doubleword at record offset 8 by the call's delay
  slot. It then calls `ipsema` at `0x17c0` with `a0` set to record plus 32, and returns `ipsema`'s result.
- `heart_intrd_start` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x17d8`, 124 bytes, read in full, established):
  calls `setmustrun` at `0x17e8` with `a0` set from the halfword at record offset 16. It calls `xthread_set_func` at
  `0x17f8` with `a1` set to `heart_intrd` (the pointer at `gp-30680`) and `a2` set to the record. It calls
  `fetch_kname` at `0x1804` with the doubleword at record offset 0 as `a0` and the bottom of its frame as `a1`.
  `strncpy` at `0x1818` copies 16 bytes from the `fetch_kname` result to the pointer at `0xffffffffffffc020` plus 832.
  An `ll`/`sc` pair at `0x1828` and `0x1830` ORs 0x400 into the word at record offset 24. The branch-likely `beql` at
  `0x1834` repeats that pair only when `sc` fails. The routine ends with `ipsema` at `0x183c` on record plus 32 and
  returns its result.
- `heart_intr_prealloc` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xfcc`, 92 bytes, read in full, established):
  saves the entry `a2`, `a3` and `a4` in a 48-byte frame, keeps the entry `a1` in `s8`, and calls
  `heart_intr_bits_take` at `0xfec` with `1` shifted left by the entry `a1` (the `dsllv` in the delay slot). It then
  calls through `a5`, which holds the entry `a2`, at `0x1010`. That call gets `a0` from the entry `a3`, `a1` from the
  entry `a4`, `a2` as the low four bits of the doubleword at `0xffffffffaff00080`, `a3` 128, and `a4` from the entry
  `a1`. The routine returns the indirect call's result.
- `heart_mp_intr_init` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x56c`, 68 bytes, read in full, established): a
  leaf routine with no frame and no call. From the entry `a0` it forms three single bits, at `a0+42`, `a0+46` and
  `a0+59` (each `dsllv` uses the shift count modulo 64), and ORs in bit 63 (`dsll32` by 31 of -1). The doubleword it
  stores is the OR of those four bits. The store goes to `0xffffffffaff10000` plus `8 * a0` (`dsll` by 3 at `0x578`,
  `daddu` at `0x5a0`), in the delay slot of the `jr ra` at `0x5a8`.
- `heart_cpu_intr` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x3fc`, 56 bytes, read in full, established): loads the
  halfword at `0xffffffffffffc3a0`, adds 46, and shifts `1` left by that value. The `sd` in the delay slot of `jal
  doacvec` at `0x418` writes the result to `0xffffffffaff10028`, the offset-0x10028 register that `clear_cpu_intr`
  also writes. It then calls `doactions` at `0x420` and returns its result.
- `heart_debug_intr` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x434`, 56 bytes, read in full, established): the
  same halfword at `0xffffffffffffc3a0`, now plus 42, forms the bit `1 << (value+42)`. That bit is stored to
  `0xffffffffaff10028` in the delay slot of `jal debug` at `0x458`. The call's `a0` is the `.rodata` pointer from
  `gp-30712` plus 88, and the routine returns `debug`'s result.
- `chkdebug` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x46c`, 68 bytes, read in full, established): ANDs the bit `1
  << (halfword at 0xffffffffffffc3a0 + 42)` with the doubleword at `0xffffffffaff10030`. If the result is zero the
  `beq` at `0x48c` returns with `v0` unchanged. Otherwise the bit is stored to `0xffffffffaff10028` at `0x498`, and
  `debug` is called at `0x49c` with the `.rodata` pointer plus 88. The routine returns `debug`'s result.
- `heart_stray_intr` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x3b4`, 72 bytes, read in full, established): keeps
  the entry `a0` in `s8`, calls `heart_imr_bits_rmw` at `0x3d0` with `a0` the halfword at `0xffffffffffffc3a0`, `a1`
  equal to `1` shifted left by the entry `a0` (the `dsllv` in the delay slot), and `a2` 0. It then calls `cmn_err` at
  `0x3e4` with `a0` 6, `a1` the `.rodata` pointer from `gp-30712` plus 48, and `a2` the low word of the entry `a0`. It
  returns `cmn_err`'s result.
- `heart_ithread_setup` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1854`, 108 bytes, read in full, established):
  takes the 64-byte record at `heart_ivec` plus `a1 << 6` (the pointer at `gp-30720` plus `v1` in `v0`). `s8` is set
  to the entry `a2` unless bit 0 of the word at record offset 24 is set. In that case `s8` keeps the word loaded from
  `gp+0`. `sprintf` is called at `0x1890` to format the entry `a1` into the bottom of the frame with the `.rodata`
  pointer plus 168 as its format. `xthread_setup` is called at `0x18a8` with the buffer, `s8`, record plus 24, and
  `heart_intrd_start` (the pointer at `gp-30672`) as `a3`. It returns that call's result.
- `heart_flow_control_enable` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1a8c`, 60 bytes, read in full,
  established): forms `s8 = 1 << ((entry a0 + 1) & 31)` with `sllv`. It calls `heart_imr_bits_rmw` at `0x1aac` with
  `a0` the halfword at `0xffffffffffffc3a0`, `a1` the bit, and `a2` the bit. It returns the bit ANDed with the
  callee's result.
- `heart_flow_control_disable` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1ac8`, 60 bytes, read in full,
  established): the same bit, `1 << ((entry a0 + 1) & 31)`, and the same halfword at `0xffffffffffffc3a0` as
  `heart_flow_control_enable`. The call at `0x1ae8` passes `a2` 0, so the bit is passed as `a1` only. The result is
  the bit ANDed with `heart_imr_bits_rmw`'s return value.
- `heart_flow_control_disconnect` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1a24`, 104 bytes, read in full,
  established): builds the same bit from `(entry a0 + 1) & 31` in `s0`. It calls `heart_imr_bits_rmw` four times, at
  `0x1a44`, `0x1a54`, `0x1a64` and `0x1a74`, with `a0` 0, 1, 2 and 3 in turn, `a1` the bit and `a2` 0. It returns the
  fourth call's result.
- `heart_flow_control_connect` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x19a0`, 132 bytes, read in full,
  established): calls `heart_intr_preconn` at `0x19c0` with `a0` 0, `a1` equal to `(entry a0 + 1) & 255`, `a2` the
  entry `a1`, and `a3` the entry `a0`. It then calls `heart_imr_bits_rmw` at `0x19d8`, `0x19ec`, `0x19fc` and `0x1a0c`
  with `a0` 0, 1, 2 and 3, `a1` the bit `1 << ((entry a0 + 1) & 31)` and `a2` 0. It returns the last call's result.
- `heart_intr_preconn` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xf64`, 104 bytes, read in full, established):
  saves the entry `a2` and `a3` in its 48-byte frame and calls `heart_intr_bits_take` at `0xf84` with `1 << a1`. It
  stores the entry `a2` at offset 0 and the entry `a3` at offset 8 of the `heart_ivec` record for `a1` (`heart_ivec`
  plus `a1 << 6`), the first in the delay slot of `jal getcpuid` at `0xfa4`. Then it calls `heart_imr_bits_rmw` at
  `0xfb8` with `a0` the value `getcpuid` returned, `a1` 0, and `a2` the bit saved at `16(sp)`, and returns that
  result.
- `heart_piotrans_addr` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xb58`, 92 bytes, read in full, established):
  calls `heart_widget_num` at `0xb6c` with `a0` unchanged, then `heart_addr_xio_to_kva` at `0xb7c` with `a0` the
  widget number, `a1` the entry `a2` and `a2` the entry `a3`. If the entry `a4` has bit 3 set (the `andi` 8 at
  `0xb88`), the result is ORed with `0x3800000000000000` (`7` shifted left by 59). Otherwise the result is returned as
  the callee gave it.
- `heart_dmamap_alloc` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xbb4`, 92 bytes, read in full, established): calls
  `kmem_zalloc` at `0xbd0` with a size of 12 and `a1` set to 1 when bit 1 of the entry `a3` is set, else 0. If the
  allocation returns zero the routine returns zero. Otherwise it stores the entry `a0` at offset 0 of the block, calls
  `heart_widget_num` at `0xbf8`, stores the low byte of that result at offset 4 (the `sb` at `0xc00`), stores the
  entry `a3` word at offset 8, and returns the block.
- `heart_dmatrans_addr` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xdc0`, 32 bytes, read in full, established):
  moves the entry `a2` into `a0` and the entry `a3` into `a1`, then calls `heart_addr_phys_to_xio` at `0xdcc` with
  those two values. It returns the callee's result.
- `heart_attach` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x7c4`, 120 bytes, read in full, established): calls
  `xwidget_info_get` at `0x7d0` with `a0` unchanged, then `xwidget_info_master_get` at `0x7e0` on its result. It calls
  `hwgraph_edge_add` at `0x7f8` with `a0` the entry `a0`, `a1` the master, and `a2` the `.rodata` pointer plus 152. A
  second `hwgraph_edge_add` at `0x80c` runs with `a0` the master, `a1` the entry `a0` and `a2` the `.rodata` pointer
  plus 136. `xwidget_error_register` is called at `0x820` with `a1` set to `heart_error_handler` (the pointer at
  `gp-30704`) and `a2` the `xwidget_info_get` result, and the routine returns 0 whatever that call gives.
- `heart_widgetdev_enable` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1b04`, 8 bytes, read in full, established): a
  `jr ra` at `0x1b04` with a nop at `0x1b08`. It stores nothing, so `v0` returns as the caller left it.
- `heart_widgetdev_shutdown` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1b0c`, 8 bytes, read in full, established):
  a single return at `0x1b0c` with the nop at `0x1b10` in its delay slot. No register is written.
- `heart_dma_enabled` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1b14`, 8 bytes, read in full, established): `jr
  ra` at `0x1b14`, with `addiu v0,zero,1` in the delay slot at `0x1b18`. The return value is 1.
- `heart_device_powerup` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1b1c`, 8 bytes, read in full, established): `jr
  ra` at `0x1b1c` with `or v0,zero,zero` at `0x1b20`. It returns 0.
- `heart_device_shutdown` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1b24`, 8 bytes, read in full, established):
  `jr ra` at `0x1b24`, and `or v0,zero,zero` at `0x1b28` supplies a return value of 0.
- `heart_device_inquiry` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0x1b2c`, 8 bytes, read in full, established): `jr
  ra` at `0x1b2c` with `or v0,zero,zero` at `0x1b30`, returning 0.
- `heart_piomap_done` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xb50`, 8 bytes, read in full, established): a `jr
  ra` at `0xb50` with a nop at `0xb54`. The body changes no register and reaches no other routine.
- `heart_dmamap_done` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xdb8`, 8 bytes, read in full, established): a `jr
  ra` at `0xdb8` and a nop at `0xdbc`. The entry arguments are ignored.
- `heart_dmamap_drain` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xf4c`, 8 bytes, read in full, established):
  consists of `jr ra` at `0xf4c` and a nop at `0xf50`. It does nothing else. The kernel `IP30/unix` carries the same two instructions at `0xa80000002003f7b4`.
- `heart_dmaaddr_drain` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xf54`, 8 bytes, read in full, established): `jr
  ra` at `0xf54` followed by a nop at `0xf58`.
- `heart_dmalist_drain` (`IP30/usr/cpu/sysgen/IP30boot/heart.o` at `0xf5c`, 8 bytes, read in full, established): `jr
  ra` at `0xf5c` followed by a nop at `0xf60`.

## Processor PIO windows and the latches read after a failed access (IRIX 6.5.13f)

Evidence: the IRIX 6.5.13f IP30 kernel, a linked ELF with symbols (`/unix` of an Octane installation, 9,300,696 bytes, SHA-256
`5ab52e7574ef157af434805d7251ee731691eea4a8f090da8b44b419aa348bcc`). Addresses are virtual addresses in that image. The 6.5.22 and 6.5.30 `unix.IP30` hold the same
`heart_addr_xio_to_phys` (at `0xa800000020034f20` and `0xa80000002003f1ec`; the operations are identical, only register
allocation differs). Established means the whole routine was read.

### How the kernel turns a widget offset into a processor physical address

`heart_addr_xio_to_phys` (`0xa800000020077be4`) takes a widget number `w`, an offset `o` inside the widget's address space and a
length `n`, and forms `end = o + n`. If `o` has any of bits 63:60 set, it takes those four bits as the widget number and clears
bits 63:48 of `o` first (who passes such an offset was not traced). Then, by `end`:

| `end` | Physical address returned | Window | Grade |
|---|---|---|---|
| up to `0x100_0000` | `0x1000_0000 + w * 2^24 + o` | 16 MiB per widget | established |
| above that, up to `2^31` | `2^35 + w * 2^31 + o`: bit 35 set, widget in bits 34:31, offset in bits 30:0 | 2 GiB per widget ("large") | established |
| above that, up to `2^36` | `w * 2^36 + o`: widget in bits 39:36 | 64 GiB per widget ("huge") | established |
| above `2^36` | 0, the failure return | | established |

The routine reads no register: it is arithmetic on `w`. The caller gets `w` from the widget registry entry
(`xwidget_info_id_get`), not from a HEART or Crossbow register. `heart_addr_xio_to_kva` (`0xa800000020077c84`) ORs
`0x9000_0000_0000_0000` into a nonzero result, the 64-bit uncached window. The window follows the range, not the offset alone: a
mapping of 4 KiB at offset `0x48000040` and a mapping of 128 MiB at `0x48000000` both land in the large window.

Worked example, widget 13 (the Octane PCI cage port), widget offset `0x48000040`, any length whose end is below `2^31`:
`0x8_0000_0000 + 13 * 0x8000_0000 = 0xe_8000_0000`, plus `0x4800_0040` gives `0xe_c800_0040`. The digit `e` is bits 35:32, not the
widget number: bit 35 is the window marker and bits 34:32 are the top three bits of the widget number. The widget's low bit is
bit 31 (the top bit of `0xc800_0040`), and offset bit 30 follows it.

`heart_paddr_to_port` (`0xa8000000200785f8`) is the inverse the error path uses. Physical addresses `0x1000_0000` to
`0x1fff_ffff` give port `(pa - 0x1000_0000) >> 24` and offset `pa & 0xff_ffff`; `2^35` to `2^36 - 1` give port `(pa - 2^35) >> 31`
and offset `pa & 0x7fff_ffff`; `2^36` to `2^40 - 1` give port `pa >> 36` and offset `pa & (2^36 - 1)`. Below `0x4000` it returns
0xfe with the offset equal to the address, and every other address returns 0xff. Established; the two directions agree.

What the silicon decodes: unknown for the large window. No published manual held gives HEART's PIO decode, and no measurement
exists. What is established is the software contract: all three IRIX builds use the large window for any widget mapping whose end
is past 16 MiB and within 2 GiB, which includes every Bridge PCI memory-space mapping (those widget offsets start at
`0x4000_0000`, see [bridge-pci-driver-windows.md](../../software/kernel/bridge-pci-driver-windows.md)), and decode it back in
`heart_paddr_to_port`. An Octane that runs those kernels therefore decodes it (inferred, not measured). A public source supports
the neighbouring 64 GiB window: the Linux IP30 patches place the BaseIO Bridge's PCI resources at `0xf0_8000_0000` and up (widget
15 times `2^36` plus the Bridge's `0x8000_0000` 64-bit memory window; mail message-id
`20170224183803.GB15547@bhelgaas-glaptop.roam.corp.google.com`).

### Latches the kernel reads and writes as 8-byte quantities

The offsets `0x40`, `0x60`, `0x88`, `0x90` and `0xa8` name registers in two blocks. The processor-interface block is at physical
`0x0ff0_0000` (kseg1 `0xaff0_0000`). The widget block of HEART as widget 8 is at `0x1800_0000` (kseg1 `0xb800_0000`; the kernel's
small-data pointers hold `0x9000_0000_1800_0000` plus the offset).

| Offset | Block | Register | Access, routine and address | Effect | Grade |
|---|---|---|---|---|---|
| `0x88` | processor interface | BERR_ADDR | `ld` in `dobuserr_common` (`0xa800000020017884`) at `0xa8000000200179b4`, address built by `lui 0xaff0; ori 0x88` | Bus error address, bits 39:0, copied into the per-processor error record and compared with the faulting address | established |
| `0x90` | processor interface | BERR_MISC | `ld` in `dobuserr_common` at `0xa8000000200179a0` | Processor number in bits 22:21, stored in the same record | established |
| `0xa8` | processor interface | PIU_ERR | `ld` in `dobuserr_common` at `0xa80000002001798c` | Latch for an access error on a processor-interface register: processor in bits 21:20, register offset in bits 19:3 | established for the read, role inferred |
| `0x10040` | processor interface | CAUSE | `ld` in `dobuserr_common` at `0xa80000002001797c`; in `badaddr` (`0xa80000002000f020`) `ld` at `0xa80000002000f050`, `sd` of the same value at `0xa80000002000f054`, `ld` again at `0xa80000002000f11c` | Error cause bits; bit 16 (widget error) is tested after a probe; the store back is how the probe clears the bits (write-one-to-clear inferred) | established for the accesses |
| `0x40` | widget 8 | WID_ERR_CMDWORD | `sd` of zero in `badaddr` at `0xa80000002000f03c`, before the probed access | Clears the failing-request command word so a later read shows only the probe's own failure | established for the store, role inferred |
| `0x60` | widget 8 | WID_ERR_TYPE | `ld` in `dobuserr_common` at `0xa8000000200179c4`; in `badaddr`, `ld` at `0xa80000002000f038` before and `sd` of that value at `0xa80000002000f044` after the probe | Error type bits (PIO write timeout bit 2, read timeout bit 3, and so on); the write-back clears the bits that were set | established for the accesses, clear semantics inferred |
| `0x70`, `0x78` | widget 8 | WID_PIO_ERR_UPPER, WID_PIO_ERR_LOWER | `ld` in `dobuserr_common` at `0xa800000020017a34` and `0xa800000020017a40` | Latched failing processor store: address bits 39:32 and processor in bits 23:22; address bits 31:0 | established |
| `0x90` | widget 8 | WID_PIO_RTO_ADDR | `ld` in `dobuserr_common` at `0xa800000020017a28` | Latched read timeout: processor in bits 19:18, widget port in bits 15:12, address bits 23:12 | established |

The offset alone does not name the block: `0x90` is BERR_MISC in the processor-interface block and WID_PIO_RTO_ADDR in the widget
block, and `dobuserr_common` reads both. It also reads WID_ERR_CMDWORD, WID_ERR_UPPER and WID_ERR_LOWER as 32-bit words at `+0x44`,
`+0x14` and `+0x1c` (`lw` at `0xa8000000200179d0`, `0xa8000000200179ec`and`0xa800000020017a08`), and MEM_ERR and BAD_MEM as `ld` at `0xa800000020017a54`
and `0xa800000020017a68`.
The three 32-bit reads are all at slot offset +4 of an 8-byte register (`+0x44` of `+0x40`, `+0x14` of `+0x10`, `+0x1c` of `+0x18`), the low
word of the big-endian doubleword; none reads an upper (+0) word. That matches the
Bridge family's own access rule (32-bit word at slot +4, see [devices/bridge/README.md](../bridge/README.md)); whether a doubleword read of such a
slot returns the same low-word data on silicon is not shown by this routine (**unknown**). `badaddr` stores zero to WID_ERR_CMDWORD, reads WID_ERR_TYPE, does one `ld` from widget offset 0 into register zero,
writes the saved WID_ERR_TYPE back, reads and writes back CAUSE, does the probed access, issues a sync, and branches to `baerror`
(`0xa80000002000f728`) if CP0 Cause bit 14 (IP6) is pending or CAUSE bit 16 is set.

## Failed uncached accesses, widget slots and memory wrap (IRIX 6.5.7 source)

The IRIX 6.5.7 sources (the HEART header, the HEART error handler, the interrupt set-up code and the stand-alone
diagnostics for HEART) were read for this section. Everything here is **established** unless marked: it says
what shipped code assumes the chip does, not what a measurement shows.

### A refused or timed-out uncached store

- **Detection.** HEART forwards a processor store to a widget and waits for the reply. A store that no widget accepts
  sets a bit in WID_ERR_TYPE: bit 2 `PIO_WR_TIMEOUT` when nothing answers within WID_REQ_TIMEOUT, bit 1
  `PIO_XTLK_ACC_ERR` when the widget answers with an error response, bit 0 `PIO_WCR_ACC_ERR` for a store to a
  read-only widget configuration register (the case the diagnostic builds, below). Which of bits 2 and 1 an unanswered
  store produces on silicon is **unknown**; the handler tests all three and treats them the same.
- **What is latched.** CAUSE bit 16 (WidgetError) is set, WID_ERR_CMDWORD holds the failing command, and
  WID_PIO_ERR_UPPER and WID_PIO_ERR_LOWER hold the failing physical address (upper: address bits 39:32 in bits 7:0, the
  processor in bits 23:22) with the command's read/write flag. A failed store does not use BERR_ADDR and BERR_MISC:
  those belong to CAUSE bits 40 and 41.
- **Interrupt.** Bit 16 asserts the HEART exception, vector 63, which is level 4 (processor pin IP6). The kernel arms
  IMR bit 63 for every processor (the calling processor in the reset routine, each other processor in its own start-up),
  so the interrupt is unmasked on every processor after IRIX init. The widget error type only reaches CAUSE when the
  matching bit in WID_ERR_MASK is set: the kernel writes WID_ERR_MASK as all error types except the receive
  squash, receive sequence-number and check-bit errors, LLP transmit retry and PIO read timeout, so write timeouts and
  access errors are enabled and read timeouts are not. The PROM's mask and IMR state at hand-off are **unknown**.
- **What IRIX does.** The handler for the HEART exception reads every latch first, then triages. For a store failure
  it prints a "Heart Widget PIO Error" line with the address, processor and widget port. If the error arrived as a
  synchronous data bus error on the processor that issued the store, it returns "not fatal" and the access shows as an
  ordinary bus error to the caller (the probe routines rely on this); if it arrived as an asynchronous interrupt it
  panics with "Bus Error". Afterwards it writes ones back to WID_ERR_CMDWORD, WID_ERR_TYPE and CAUSE to clear
  them, re-enables the bus-error and HEART-exception IMR bits that the data-bus-error path masked, and raises SET_ISR
  bit 59+n again if CAUSE is still nonzero.
- **Probe routines.** `badaddr` and `wbadaddr` clear WID_ERR_CMDWORD, WID_ERR_TYPE and CAUSE, make the access, then
  test CP0 Cause IP6 or CAUSE bit 16 (read in the 6.5.13f kernel, section above).
- **What the HEART diagnostic expects.** The test that writes a read-only widget register (WID_ID) first sets only
  `PIO_WCR_ACC_ERR` in WID_ERR_MASK, disables processor interrupts, stores zero to WID_ID, **polls** ISR for the HEART
  exception bit (up to 255 reads, no interrupt taken), then checks CAUSE equals exactly bit 16, WID_ERR_TYPE has the
  access-error bit, the processor number is 0, and the latched address equals the address of WID_ID (bits 39:32 in the
  upper latch, bits 31:0 in the lower). It then resets HEART by writing ones to WID_ERR_TYPE, zero to WID_ERR_CMDWORD, ones to CAUSE and ones to CLR_ISR, and
  reads each back as zero. So the diagnostic expects the failure, polls for it, and clears it; it does not ignore it.
  A store to WID_ID is refused (read-only) in that test; the same diagnostic lists WID_STAT, WID_ERR_UPPER,
  WID_ERR_LOWER, WID_ERR_CMDWORD, WID_LLP and WID_ERR_TYPE as read-only in its register table.

- **A store to an empty widget window, for example physical `0x1e130400`.** That address is widget 14's small window
  (`0x1000_0000 + (14 << 24)`). The store leaves the processor through HEART's widget 8 link, enters the Crossbow and finds
  port 14 empty; it is not an unmapped hole inside HEART. Whether the stock `ide` diagnostic ever stores to it or to any
  widget-14 address is unknown: searched in the 6.5.30 `ide.CPUBOARD-IP30` image (SHA-256
  `19d7a194cb417330475df9a187379404d413c72433cfc97fc9e238f0fe170d69`) by disassembly for any instruction that forms the
  constant; none was found (immediates of `lui 0x1e00` appear 13 times, none of `lui 0x1e13`). A store whose address is built
  at run time from a base register is not covered by that search, so the absence is a negative result for constants only
  (the same search method finds the `0x1e00`-page forms, which shows it can return a positive). Whether `ide` runs with
  IP6 enabled while it stores, and so would take the interrupt, was not traced.

### Guarded read of an empty widget (widgets 9 to 13 on an Octane)

The kernel's expectation for a read nothing answers is WID_ERR_TYPE bit 3 (`PIO_RD_TIMEOUT`) with the address in
WID_PIO_RTO_ADDR. Because the kernel leaves that bit out of WID_ERR_MASK, the timeout does not raise the HEART
exception; the processor takes a data bus error instead, and the handler (which checks WID_PIO_RTO_ADDR even though the
interrupt is off) takes the widget-error path for it. The PROM never reads an empty window on a dead link
([xio-slots](../../platforms/ip30/xio-slots.md#how-the-prom-probes-widgets)). The silicon's reply is **unknown**; it
would be settled by a guarded read of an empty widget window on an Octane with WID_ERR_MASK bit 3 set and clear,
reading CAUSE and WID_ERR_TYPE afterwards.

### SYNC and TRIGGER

- **SYNC (`0x60000`).** Reading it returns 0; the diagnostic fails if it reads nonzero. The IRIX memory tests use a SYNC
  read after each store as a write-buffer flush: the comment says the flush is done when the read completes. So a read
  of SYNC orders the reading processor's earlier stores to memory (established). Nothing read says it orders
  one processor against another. A reader on the other processor settles it only by measurement: store on CPU 0, read
  SYNC on CPU 0, then check from CPU 1 whether the store is visible.
- **TRIGGER (`0x40000`).** A debug pin driver. MODE bits 50:48 (`HM_TRIG_SRC_SEL`) choose what drives the trigger pin:
  0 the HEART exception (power-up default), 1 bit 0 of this register, 2 the system clock, 3 the memory clock times two,
  4 the memory clock, 5 the I/O clock. The PROM and the diagnostic's start-up code set the source to 1 and write TRIGGER
  (the LED start-up code sets the pin high before blinking), and the PROM's exception stub writes the Cause and EPC
  values to it, so a logic analyser can capture them. It has no effect on other processors or on memory.

### The undefined register at 0x1000 and access-error cause bit 42

The diagnostic's PIU access test tries four accesses and expects the same result for each: a read of CLR_ISR
(write-only), a write to ISR (read-only), and a read and a write of the undefined register at PIU offset `0x1000`.
After each access it waits for CAUSE bit 42 (PIUR_ACC_ERR), then reads PIU_ERR and expects the write flag, processor 0
and the low 20 bits of the register address (the high bits of the address are all the same for PIU accesses). So the
trigger for a read or write of the offset `0x1000` register is **established** from the IRIX diagnostic
as well as a Linux header comment. An access of the wrong size to a PIU register sets bit 41 or 40, not 42
(entries in [Open](#open)).

### The widget register block, slot by slot

HEART's widget block is eight-byte slots with the 32-bit register in the low word, as for every Crossbow widget
(the shared widget header gives the register at slot + 4; the Crossbow rule is 32-bit access only, and the header
says some widgets also accept 64-bit access but software must not rely on it). HEART's own diagnostics read and write
every slot with **64-bit** accesses, compare under a mask that ignores the upper word, and its PROM monitor dump reads
`+0x8` as 64 bits; a 64-bit read of a slot returns the 32-bit register zero-extended (established for `+0x8` on one
Octane2, the capture in the table above). A word read at slot + 4 is what the kernel uses.

| Slot | Register | Access in the diagnostic | Diagnostic mask (the bits it expects to be meaningful) |
|---|---|---|---|
| `+0x00` | WID_ID | read-only | bit 0 only |
| `+0x08` | WID_STAT (the register at `+0x8`; the status word is at `+0xc`) | read-only | `0xffff001f`: bits 31:16 (receive and transmit LLP counts) and 4:0 (pending count); the check for the expected value masks those and expects `0x60` |
| `+0x10` | WID_ERR_UPPER | read-only | bits 15:0 |
| `+0x18` | WID_ERR_LOWER | read-only | bits 31:0 |
| `+0x20` | WID_CONTROL | no access (not read or written) | bits 31:0 |
| `+0x28` | WID_REQ_TIMEOUT | read/write | bits 19:0 |
| `+0x30`, `+0x38` | interrupt destination (upper, lower) in other widgets | no HEART register (the header comments them out) | none |
| `+0x40` | WID_ERR_CMDWORD | listed read-only (never pattern-written); the same code stores zero to it to clear the latch | bits 31:0 |
| `+0x48` | WID_LLP | read-only (a write may give a data bus error) | bits 25:0 |
| `+0x50` | WID_TARG_FLUSH | no access: only other widgets can read it | bits 31:0 |
| `+0x58` | not in the header | untested | none; read value and valid widths unknown |
| `+0x60` | WID_ERR_TYPE | write ones to clear | `0x3ff7fc0f` |
| `+0x68` | WID_ERR_MASK | read/write (pattern-tested) | bits 31:0 |
| `+0x70`, `+0x78` | WID_PIO_ERR_UPPER, LOWER | read-only | `0xfff7ffff`, bits 31:0 |
| `+0x80` | interrupt packet target (`HEART_XTALK_ISR`) | the address widgets write interrupt vectors to | |
| `+0x88` | not in the header | untested | none; read value and valid widths unknown |
| `+0x90` | WID_PIO_RTO_ADDR | read-only | bits 19:0 |

The widget status bits in the table follow the shared widget header: bits 31:24 receive LLP count, 23:16 transmit LLP
count, 4:0 pending requests. The widget control word (bits: bad-packet force 16, crossbar credit 15:12, receive and
transmit LLP counter clears 11 and 10, system endian 9, maximum transactions 8:4, widget id 3:0) and the error command
word layout (destination, source, packet type, transaction number, coherent, data size, GBR, VBPM, error, barrier;
header names) are the same for HEART as for any Crossbow widget. Whether HEART implements every control bit is
**unknown**. Slots `+0x58` and `+0x88` have no name in any source read (the widget header stops at `+0x54`, the HEART header lists `+0x60` next and `+0x80` after `+0x78`, and no diagnostic or kernel routine reads either), so a 32-bit or 64-bit read there has no recorded result: **unknown**. It would be settled by reads of physical `0x18000058` and `0x18000088` at 4 and 8 bytes on a real HEART from the PROM monitor, recording the returned value or a data bus error.

### Physical address decode width and aliasing

HEART carries 40-bit physical addresses on the processor bus: BERR_ADDR holds bits 39:0, the PIO error latch holds
39:32 in its upper word, and the kernel's reverse mapping from physical address to widget port treats bits 39:36 as the
widget port of the 64 GiB window ([section above](#how-the-kernel-turns-a-widget-offset-into-a-processor-physical-address)).
The memory-map diagnostic (established, per HEART revision) probes cached accesses one byte at a time and expects, with
*memsize* the installed RAM and cached physical addresses written as phys:

| Physical range | Expected | Revisions |
|---|---|---|
| `0` to `0x4000` | answers (the first 16 KiB of RAM is aliased here) | B and later |
| `0x20000000` to `0x20004000` | bus error (the aliased 16 KiB is not at its normal address) | B and later |
| `0x4000` to `0x1fc00000`, including the PIU at `0x0ff00000` | bus error | all |
| `0x1fc00000` to `0x20000000` (PROM window, cached alias) | answers | all |
| `0x20004000` to `0x20000000 + memsize` | answers | all |
| `0x20000000 + memsize` to `0x4_0000_0000` (16 GiB) | bus error | all |
| `0x4_0000_0000` to `0x4_0000_0000 + memsize`, and `0x4_2000_0000` to `0x4_2000_0000 + memsize` | answers: RAM repeats at 16 GiB and again at 16.5 GiB | **revision B only** |
| the rest of `0x4_0000_0000` to `0x8_0000_0000` (32 GiB) | bus error | B (outside the two repeats); all of it on C and later |
| `0x8_0000_0000` (2^35) to 2^40 | bus error as a cached access (the widget windows are reached uncached) | all |

So on revision B, HEART ignores the high decode bits for RAM; on C and later, it decodes bit 34 (established for what the diagnostic
expects, not measured). Physical addresses are 40 bits wide: BERR_ADDR holds bits 39:0, the PIO error latch holds address bits 39:32,
and the kernel decodes bits 39:36 as the widget port of a 64 GiB window. The uncached attribute is not part of the address: the
PIO error upper latch keeps a separate two-bit field (bits 21:20) and an 11-bit SysCmd field (bits 18:8, bit 15 the write command)
copied from the request, so the processor sends the uncached attribute and the system command with the address on SysAD and HEART
latches them (established from the header; what HEART does with the attribute on a successful access is unknown).
Whether HEART decodes physical bits 39:35 for RAM on C and later is shown only by the diagnostic's expectation above; reading a RAM
location through a cached mapping with bit 35 or 36 set on a revision D or F machine and comparing it with the plain alias settles it.

**What the low window shares its bytes with (inferred).** The window shares its bytes with the first 16 KiB of the memory at `0x20000000`. The IRIX 6.5.7 source describes a HEART-routed `0x0000` to `0x3fff` main-memory window for revision B and later, whose diagnostic expects faults across `0x20000000` to `0x20003fff`; the first 16 KiB above `0x20000000` is excluded from allocation; and the stock 6.5.30 IDE binary requires distinct data in the lower and upper 8 KiB of the window, which rules out an 8 KiB mirror. No processor access can show the sharing directly, because the processor cannot read the high address. A separate SRAM is not supported by any of this and not excluded either. The GDA is at physical `0x400` and 128-byte MPCONF records start at `0x600` (public Linux and OpenBSD read and write 16-, 32- and 64-bit fields there; the backing and the full decode are not identified). The stock PROM's discarded 64-bit load at physical zero and the 6.5.30 PROM's later 32-bit read at zero in a copy loop both read this RAM (established: PROM disassembly). **Unknown**: what a bus master reaches at `0x20000000` to `0x20003fff`; the window's contents at power-on and across reset; how HEART behaves with a 512 MiB or 1 GiB DIMM, where an alias at `0x40000000` or `0x80000000` has been suggested (the 256 MiB owner machine cannot test it); everything on HEART revision 4 (D), to which the owner's capture does not transfer; whether the window depends on the bank descriptors; whether it is ECC checked. A bus master writing at `0x20000000` with the result read at physical `0`, a revision-matched HEART memory-map specification, a measurement with a 512 MiB or 1 GiB DIMM, and a revision 4 measurement would settle these.

### Where RAM sits, and what a 32-bit address space reaches

**RAM starts at physical `0x20000000`; below it only a 16 KiB alias exists.**

| Physical range | What answers | Grade |
|---|---|---|
| `0` to `0x3fff` | the first 16 KiB of RAM (revision B and later); the `0x2000` read completed on the owner's Octane2 | established (diagnostic, IRIX header, PROM); `0x2000` read observed on one revision F board |
| `0x4000` to `0x0fffffff` | nothing: a cached access is a bus error (`0x0ff00000` is the PIU) | established (diagnostic) |
| `0x10000000` to `0x1fffffff` | sixteen 16 MiB widget windows at `0x10000000 + widget * 2^24`; the PROM aperture `0x1fc00000` is in widget 15's | established (kernel routines, above) |
| `0x20000000` upward | RAM: a bank starts at `0x20000000 + base field * 32 MiB`; the first 16 KiB of that space is not allocated | see below |

- RAM at `0x20000000` and above: the IRIX header places system memory from `0x20000000` to `0x8_0000_0000`; the 6.5.30 PROM's
  memory-base routine returns `0x20000000` (PROM `0x1fc51a4c`); OpenBSD adds `IP30_MEMORY_BASE` (`0x20000000`) to each bank's base
  (`sys/arch/sgi/sgi/ip30_machdep.c`, commit `2df91d80c104`, `ip30.h`); Linux does too (`arch/mips/sgi-ip30/ip30-setup.c`,
  `ip30_mem_init`, and `PHYS_OFFSET` in `mach-ip30/spaces.h`, commit `db2ddb871435`). Established from all four.
  **Established** on the owner's revision F Octane2 with 256 MiB: bank descriptor 0 reads `0x81470000` (base code 0) and the memory
  error address latched is `0x20f30688` (rows below), so HEART there reports RAM addresses starting at `0x20000000`. Other
  revisions and sizes: established only.
- A low alias larger than 16 KiB is not shown by any source. The widget windows occupy `0x10000000` to `0x1fffffff`, so RAM
  cannot also answer there (inferred from the map above); `0x4000` to `0x0fffffff` is expected to fault. A 512 MiB or 1 GiB
  machine has the same layout: its extra RAM sits above `0x20000000 + 256 MiB`, not at low addresses.
- **KSEG0 and KSEG1 cannot reach it.** Both are 512 MiB windows onto physical `0` to `0x1fffffff`, selected by subtracting
  `0x80000000` or `0xa0000000` (R10000 manual v2.0, printed p. 323; **established** for the CPU). On the Octane that range holds
  the 16 KiB alias, the PIU and the widget windows, so unmapped 32-bit addresses reach 16 KiB of RAM and no more. Reaching
  `0x20000000` and up from unmapped space needs xkphys, which is 64-bit kernel mode only (IRIX and Linux run there, kernel text at
  `0xa800000020000000` and up).
- **A TLB entry can map it, from 32-bit addressing too.** EntryLo's page frame field spans bits 33:6 and stands for physical
  address bits 39:12 (printed p. 240), independent of the virtual address, so physical `0x20000000` and above is the ordinary
  frame `0x20000` and up. Mapped segments (kuseg, ksseg, kseg3) work with KX clear; in 32-bit kernel mode 64-bit operations are
  always available, and even a 32-bit `mtc0` (sign-extended) reaches physical addresses below 2^37 (p. 240). **Established** for
  the CPU. That HEART answers such an access like an xkphys one is **inferred**: it sees only the physical address and the
  uncached attribute on SysAD, and IRIX and Linux user memory already reaches RAM through the TLB. The limits of a 32-bit OS are its
  own (page table and frame database widths, loader assumptions); nothing here settles them.
- **The PROM hands over a memory map a 32-bit loader can follow, with ARC addresses above 512 MiB.** The 6.5.30 PROM builds its
  ARC memory descriptors in `0x1fc51b10` to `0x1fc51bec` (read in full; each node is 40 bytes: type word at +0, base page at +8,
  page count at +0x10, next at +0x20; pages are 4 KiB). With RAM of at most 1 GiB: a free-memory descriptor from
  `0x20004000` for the installed size minus 16 KiB; a free descriptor at `0` for 2 pages; a firmware-permanent descriptor at
  `0x2000` for 2 pages (the rest of the alias). Above 1 GiB the free descriptor stops at `0x60000000` and the
  remainder is firmware-permanent, so ARC never offers memory past `0x60000000` as free (established for this
  image; no other IP30 PROM revision is held). The library then carves the exception block (page 0) and the parameter block
  (page 1) out of the descriptor at 0, and the PROM adds its stack and bss as temporary (IRIX 6.5.7 PROM source; not traced in the
  binary). Linux and OpenBSD both stop trusting ARC at the same 1 GiB (`IP30_MAX_PROM_MEMORY`, `IP30_MEMORY_ARCBIOS_LIMIT`) and read
  the rest from the bank registers. So the first free page a loader sees is `0x20004`; a loader or OS that turns a page into a
  KSEG0 address (`| 0x80000000`) or masks a physical address with `0x1fffffff` lands in the alias or a widget window. For example
  a 512 MiB machine's RAM page at `0x3105e000` masks to `0x1105e000`, the address of a reported NT stop (**inferred**: the arithmetic
  fits, the NT code was not read).
- What would settle the rest: a revision-matched HEART memory-map specification; a read of physical `0x4000` and `0x10000000` on a
  machine with 512 MiB or more, and of the low alias on a revision D board.

### Memory bank wrap

A bank that is configured to its real size does not wrap. The memory-map diagnostic (table above) expects a bus error for
the first byte past the installed memory (`0x20000000 + memsize`) and for every address up to 16 GiB, so an access past the end of
the last bank is an error, not an alias of the start (established; HEART revision B alone repeats RAM at 16 GiB and
16.5 GiB).

Aliasing inside a bank appears only while the PROM sizes it. The PROM first sets a bank to a large configuration, writes a
pattern at the start and the complement at an address with one candidate address bit set (bit 8 selects the second chip select,
bits 25 and 27 the row-address bits 12 and 14, one more bit a column bit), and a read-back that returns the other pattern means
the address bit is unconnected, so the bank wraps at that size: an address with the bit set aliases the address with it clear. It
then writes the real size into the bank's MEMCFG register (size field bits 21:16, in 32 MiB units, minus one; base bits 8:0 in
32 MiB units; valid bit 31; configuration bits 24:22). On HEART revisions before 6, a bank of 64 Mbit parts with four internal banks
aliases and the PROM invalidates the bank ("unsupported DIMM"). On revision 6 and later, with the bank at the maximum
configuration, the column and row-address signals CA9 and RA13 are tied together, so the PROM sees twice the real size: it checks
half-way through the bank, and if that address aliases the start it halves the size field. The size and configuration words the probe can produce are a sixteen-entry table in the PROM's sizing routine, indexed by which
address bits alias. What a revision D or F HEART does for an access past a bank's size when the next bank starts there is **unknown**
(banks are laid out back to back by their base fields); a read across a bank boundary with two differently sized DIMM pairs fitted
would settle it.

## Reads measured on an Octane2

One owner Octane2 (HEART revision field 6, R12000, 256 MiB) answered these reads from the PROM monitor, after firmware had initialised the board.
They are observed values for that board and access width only; none is a reset value, and none says what a write does.

| Physical address | Width | Result | Reading |
|---|---|---|---|
| `0x18000000` (widget ID, slot `+0x00`) | 64 | `0x000000006c00106d` | revision 6, part `0xc001`, manufacturer `0x36`, bit 0 set; matches the diagnostic's bit-0 expectation |
| `0x18000008` (widget status slot) | 64 | `0x0000000000000060` | bits 5 and 6 set, bits 7 to 15 clear, as the stock diagnostic expects; no bit meanings known |
| `0x18000028` (request timeout slot) | 64 | `0x28` | the value after PROM start-up; the kernel stores 40000 later |
| `0x2000` (low RAM alias) | 64 | 0 | read completes; alias wiring and a fixed-zero register are not told apart |
| `0x20003000` | 32, uncached | data bus error (Cause `EXC=DBE`; ISR timer bit set, Bridge input 2 pending in the PROM panic dump) | agrees with the memory-map diagnostic's expectation that the aliased 16 KiB is not at its normal address. Observed 2026-10-27. |
| `0xffffffffaff00020` to `+0x2c` (bank descriptors 0 to 3, `dump -w` x4) | 32 | `0x81470000`, `0`, `0`, `0` | HEART revision F, 256 MiB. Decoded with the public field definitions: valid bit 31 set, size code 7 (`(7+1) x 32 MiB = 256 MiB`), density code 5, base code 0 (physical `0x20000000`). One configured bank at PROM-monitor time; says nothing of the descriptor reset value, the DIMM sockets or the temporary aliases of the PROM's own probe. Observed 2026-09-27. |
| `0x3000` (store `0x12345678`, then read back) | 32 | read returns `0x12345678` | The low window is writable RAM; observed 2026-10-27. |
| `0x3ffc` | 32 | read completes (value 0) | established 2026-10-27 |
| `0x4000` | 32 | data bus error | With the row above, the low window is 16 KiB, taking it as contiguous between the probed addresses. Observed 2026-10-27. Nothing above `0x4000` was probed. |
| `0x0ff00000` (MODE) | 64 | `0xe92000000203fdff` | request-limit fields 59:57, 56:54, 53:51 each 4; IRIX had also run on this board in the session |
| `0x0ff00080` (STATUS) | 64 | `0x8118` | widget 8, processor 0, big-endian bit 8; bit 15 set and unnamed |
| `0x0ff00088`, `0x0ff00090` (BERR_ADDR, BERR_MISC) | 64 | `0xffffffffff`, `0x7fffff` | nonzero with no error pending; meaning of the fields unknown |
| `0x0ff00098`, `0x0ff000a0`, `0x0ff000a8` (MEM_ERR, BAD_MEM, PIU_ERR) | 64 | `0x20f30688`, 0, 0 | MEM_ERR is a physical address inside the one fitted bank |
| `0x0ff00050`, `0x0ff00058` (FC0_ADDR, FC1_ADDR) | 64 | `0x000fff001b100000`, 0 | whether the PROM wrote the first is not shown |
| `0x0ff000b0`, `0x0ff000b8` (MLAN_CLK_DIV, MLAN_CTL) | 64 | `0x3131`, `0x3` | MicroLAN slot done and wire high after the PROM's last slot |
| `0x0ff10000` to `0x0ff10018` (IMR0 to IMR3) | 64 | `0x8c0002000000003d`, 0, 0, 0 | mask 0 enables bits 63, 59, 58, 41, 5, 4, 3, 2, 0 |
| `0x0ff10030`, `0x0ff10038`, `0x0ff10040` (ISR, IMSR, CAUSE) | 64 | `0x0004000000000000`, 0, 0 | only bit 50 (timer) pending, not enabled in mask 0 |
| `0x18000024` (WID_CONTROL, low word) | 32 | `0x4218` | bits 14, 9, 4, 3 |
| `0x0ff20000` (COUNT), four reads | 64 | `0x29889feecb` to `0x29b06c17df` | 375,407,256 ticks in 30.03 s between the last two reads: 12.5011 MHz, about 0.1% |
| `0x0ff30000` (COMPARE) | 64 | `0xffffff` | see the register row |

Established, one board. Not established for the Octane revisions, for the power-on state, or for other widths.

## DMA from a widget

HEART has no descriptor format of its own: widgets (the Bridge, graphics) build the packets and HEART answers them as widget 8 in front of
memory. The kernel's `heart_dmamap_*` and `heart_dma_enabled` routines (`heart.o`, listed above) are stubs and a trivial shell around the
generic map code, so no DMA state lives in HEART registers that held code touches.

- The *OCTANE Technical Report* (printed pages 2-15 to 2-19) names HEART as the memory and Crossbow interface and gives its processor interface
  unit the monitoring of I/O-to-memory operations for cache coherence, with a write to a cached location as its example. Established as the
  report's statement. It does not say which incoming Crosstalk addresses HEART accepts, how it forms read responses or what it does on error.
- The widget side of a PCI DMA is Bridge revision D behaviour, not HEART's: 32-bit PCI addresses below 1 GiB are local, 1 to 2 GiB are page
  translated, and the direct window above `0x80000000` passes 31 address bits with the destination widget and upper address bits from the
  Bridge map register; when the map's upper address is zero and its 512 MiB offset bit is set the Bridge adds `0x20000000` (Bridge ASIC
  Specification 4.0, section 4.3 and printed pages 41 to 43 and 57 to 66; established for the Bridge).
- RAM starts at physical `0x20000000` (OpenBSD `ip30.h`). OpenBSD limits DMA to a 2 GiB range from zero, adds `0x80000000` to reach the direct
  window and leaves the offset bit clear, so PCI `0xa0000000` becomes Crosstalk `0x20000000`. The IRIX 6.5.7 PROM sets the offset bit instead, so PCI
  `0x80000000` reaches the same place. Established for both; the 6.5.30 PROM and kernel have not been shown issuing a SCSI DMA.
- Unknown: which incoming addresses HEART accepts, read-response formation, the coherence and error protocol for a DMA to an unmapped
  address; would be settled by a HEART specification or a Crosstalk bus capture of a Bridge DMA read and write.

## Timing and ordering

- Uncached stores are not ordered against a later load by anything the kernel read here states; the memory tests use a SYNC read as a write-buffer
  flush (see [SYNC and TRIGGER](#sync-and-trigger), established) and the probe routines flush with ID reads and a sync
  ([Access sequences](#access-sequences-established-unless-marked)).
- A store to an unanswered widget address is expected to show its error by the end of the probe's flush read pair, and WID_REQ_TIMEOUT is
  written 40000 by the kernel ([a refused or timed-out uncached store](#a-refused-or-timed-out-uncached-store); established).
- Unknown: the unit of the request timeout and the latency of HEART memory accesses; would be settled by a timed uncached read to an unclaimed
  widget at two programmed timeout values.

## Revision differences

The identification word carries the revision in bits 31:28; the IRIX header names revisions A to D as 1 to 4, and an owner read of an Octane2 (PROM
time, one 64-bit read at physical `0x18000000`) returned `0x6c00106d`, revision 6 (the F part; observed on one board). What held software does
differently by revision, all established:

- Interrupt allocation: below revision 3 a level-0 request starts at ISR bits 31:16 instead of 15:0
  ([the vector allocation section](#which-vector-irix-gives-a-device-interrupt-6530-kernel-read-in-the-listing)).
- Physical decode: revision B repeats RAM at 16 GiB and 16.5 GiB; C and later do not
  ([Physical address decode width and aliasing](#physical-address-decode-width-and-aliasing)).
- Memory sizing: before revision 6 a bank of 64 Mbit parts with four internal banks aliases and the PROM invalidates it; from revision 6 the PROM
  halves a size it sees doubled ([Memory bank wrap](#memory-bank-wrap)).
- Unknown: every other revision difference, including what changed between C and D; would be settled by a HEART specification or a register
  dump on an Octane with each revision.

## Byte order

The registers are 8-byte slots; the PIU registers take 8-byte accesses and the widget block keeps its 32-bit value in the low word (read at slot
+ 4 by the kernel), as for every Crossbow widget ([Addresses](#addresses-established)). The shipped PROM and IRIX are one big-endian build with no byte-order control (established). Where the mode word that
sets the processor's byte order comes from, and what a little-endian processor would see through HEART, is in
[reset-byte-order.md](../../platforms/ip30/reset-byte-order.md); it is unknown whether HEART supplies the word.

## Errata and driver workarounds

- The PROM invalidates a bank that aliases as "unsupported DIMM" on revisions before 6, and halves the size it measures on revision 6 and later
  (established; [Memory bank wrap](#memory-bank-wrap)).
- The kernel's write probe clears WID_ERR_TYPE and CAUSE before and after every probe and tests CAUSE bit 16 and Cause IP6 afterwards
  ([Access sequences](#access-sequences-established-unless-marked); established).
- Unknown: whether SGI published an errata list for any revision; would be settled by a HEART specification or release notes naming one.

## Board wiring

HEART is XIO widget 8 and the host end of the Octane's Crossbow; the processors reach it over SysAD (one or two, see
[dual-processor.md](../../platforms/ip30/dual-processor.md)); memory banks hang off its MEMCFG0 to 3 registers. Widgets 9 to 13 are XIO slots C, D, B, A
and the PCI module, widget 15 is the onboard Bridge ([xio-slots.md](../../platforms/ip30/xio-slots.md)). The PIU is at physical `0x0ff00000` and the widget
block at `0x18000000` ([Addresses](#addresses-established)).

## Open

Graded entries. "Established" lines are read from the files above; "inferred" lines say what they rest on. Each
entry ends with the route that would settle it. Collected in [questions/README.md](../../questions/README.md).

- **BAD_SYSWR_ERR (CAUSE bit 41): what sets it, what a failed or timed-out uncached store latches.**
  Established: bit 41 is `BadSysWrErr` in the kernel and `SYSAD_WR_ERR` in the monitor; enable bit is MODE bit 10
  (`BAD_SYSWR_ERE`). When set, the kernel reads BERR_ADDR (physical address, bits 39:0) and BERR_MISC (processor
  in bits 22:21) and flags the record as a write error. The kernel's own write probe (`wbadaddr`) never tests this
  bit: it expects a refused store to show up as IP6 pending or CAUSE bit 16. **Trigger (established, IRIX 6.5.7m source,
  the HEART error code in the IP30 kernel: the comment above the bus-error group in `heart_error_intr`):** a processor store into
  the HEART PIU register space whose size is not 4 or 8 bytes. BERR_ADDR and BERR_MISC record where it went and which
  processor sent it. The earlier inference that the bit means a store HEART refuses on
  the bus, such as a hole in the physical map, is **wrong**: a refused store shows up as a widget error (CAUSE bit 16), not here.
  Unknown: whether BERR_ADDR is valid for every setting. **The PROM error dump (read in full, 6.5.30 `IP30prom.bin`; established).** The routine at `0xffffffffbfc166f0` (the code at `0xbfc16680` is a data-line test just above it) takes an error kind in `a0`, prints a kind-specific message, then ERROREPC, the cache-error register, EPC, BadVAddr, cause and status, then reads and prints, with no store to any of them: HEART ISR (`+0x10030`), CAUSE (`+0x10040`), BERR_ADDR, BERR_MISC, MEM_ERR, BAD_MEM and PIU_ERR (`+0x88` to `+0xa8`); the widget block's `+0x40`, `+0x10`, `+0x18`, `+0x60`, `+0x70`, `+0x78` and `+0x90` (command word, address halves, type, the two PIO latches and the read-timeout address); four words of widget 0 (`+0xc`, `+0x44`, `+0x14`, `+0x1c`: status, error command, error upper and lower of the Crossbow); and a set of words of widget 15 (offsets `0x104`, `0x44`, `0x14`, `0x5c`, `0x64`, `0x6c`, `0xd4`, `0xdc`, plus three in the `0x2000` range). It then jumps to the PROM's halt path at `0xbfc1791c`. So the dump never clears CAUSE, the type register or the latches: whatever it prints stays latched. Whether BERR_ADDR is valid for each setting remains unknown.
- **BAD_SYSRD_ERR (bit 40).** Established: `BadSysRdErr` / `SYSAD_RD_ERR`; enable MODE bit 9; same latches and
  decode as bit 41, flagged read. Reads of unanswered addresses take the data bus error exception (`VEC_dbe`
  masks the error vectors first). **Trigger (established, same source):** a processor read request of a kind HEART does not accept,
  by target. PIU registers: a read of an unsupported size, or an upgrade request. I/O space: any coherent read or
  upgrade, and a block read outside PROM space while the cached-PIO enable is clear (MODE bit 18, `CACHED_PIO_EN`, a name in the IRIX header).
  PROM space: a block read while the cached-PROM enable is clear.
  The cached-PROM enable is MODE bit 17 (`CACHED_PROM_EN`, IRIX 6.5.5 HEART header; the 6.5.7 PROM sets it once its early checks pass and clears it before the RAM probe), established; the kernel and monitor tables do not name it.
- **PIUR_ACC_ERR (bit 42).** Established: named `PIUR_AccessErr` / `PIU_REG_ACC_ERR`; PIU_ERR holds the
  processor (bits 21:20) and the register offset (bits 19:3); the kernel treats it for its own processor as fatal
  and compares the offset with the decoded faulting address, so the trigger is an access whose address is in the
  PIU block. The Linux header says a write to the
  undefined register at offset 0x1000 triggers it, and the IRIX diagnostic's PIU access test expects a read or a
  write of that register to set bit 42 (established, see the section above). **Trigger (established, IRIX 6.5.7m
  source, the HEART error code, the `PIUR_AccessErr` comment):** an access to the PIU register space that names an undefined register or uses an
  illegal access type; PIU_ERR (`h_piur_acc_err`) logs it, and the handler reports "Heart PIU Register Access Error" with
  the access type (write when `HPE_ACC_TYPE_WR`, bit 22) and treats it as fatal for the processor that issued it.
  The diagnostic adds a read of the write-only CLR_ISR and a write of the read-only ISR to the cases that raise it.
  Unknown: whether other illegal types exist.
- **WIDGET_ERR (bit 16) and the widget error type.** Established: bit 16 is set when HEART's widget block holds an
  error; the type is in WID_ERR_TYPE: bit 2 `PIO_WR_TIMEOUT`, bit 3 `PIO_RD_TIMEOUT`, bit 1 `PIO_XTLK_ACC_ERR`, bit
  0 `PIO_WCR_ACC_ERR` (names and positions from the monitor table, decode paths from the kernel). A failed or
  timed-out processor store latches WID_PIO_ERR_UPPER/LOWER (address 39:0, processor 23:22 of UPPER, bit 15 the write flag,
  set for a store: established); a read timeout latches WID_PIO_RTO_ADDR (processor, widget port, address 23:12).
  WID_REQ_TIMEOUT is set to 40000 by the kernel. The kernel write probe expects the result, for a store to an
  unanswered widget address, by the end of one flush read pair. WID_ERR_MASK is written `0x3ff62c07`: bits 2:0 on,
  bit 3 off (read timeouts are reported through the bus error exception instead, inferred). The kernel stores the value back and the
  diagnostic writes ones to clear both WID_ERR_TYPE and CAUSE (write-one-to-clear, established). The diagnostic's
  wait routine polls the ISR for the HEART exception bit and then expects CAUSE to equal bit 16 exactly. Unknown: the unit of the
  timeout, which of bits 0, 1, 2 an unanswered store produces on silicon, whether CAUSE bit 16 or bits 40 to 42 is set for an
  address in no widget window. A measured store to an address no widget claims would settle it.
- **Level 4 vectors 51 to 63: which fires for what.** Established: widget error vectors are 51 + ((widget + 7) & 7)
  (`do_heart_intr_alloc`): widgets 9 to 15 give 51 to 57, widget 0 gives 58 (monitor names XBOW at 58, BASEIO at
  57, WID9 to WIDE at 51 to 56). Vectors 59 to 62 are per-processor bus error (BERR0 to 3), 63 is HEART_EXC; the
  kernel arms 59+n and 63 for each processor at reset and masks both on a data bus error. Vectors at or above 59
  go to `buserror_intr`; vectors below 59 go to the handler connected for them. Inferred: widget errors from a
  crossbar widget reach HEART as an interrupt packet to the vector the widget was configured with; HEART's own
  widget (8) takes no vector from that formula (it would give 58, shared with widget 0), and its block's errors raise bit 63 through CAUSE bit 16
  (established by the transcript, below). **Cause to vector (established, IRIX 6.5.7m, the HEART header, the
  `HC_PBUS_ERR` and `HC_HEART_EXC` macros and their comments):** vector 59 + n (processor bus error n) is asserted by the
  processor's own bits: SysState 36 + n, SysCmd 32 + n, NCorSysErr 28 + n, CorSysErr 24 + n, DataElmntErr 20 + n and MemAddrErrProc 4 + n.
  Vector 63 (HEART_EXC) is asserted by the all-processor bits: PE_SysCorErr 63:60, PIOWDB_OV 44, PIORWRB_OV 43, PIUR_AccessErr 42,
  BadSysWrErr 41, BadSysRdErr 40, WidgetError 16, MemAddrErrIO 2, NCorMemErr 1 and CorMemErr 0. So bit 16 asserts HEART_EXC, not a widget
  vector; the widget vectors 51 to 58 are the widgets' own interrupt packets. Whether the hardware ties each ISR bit to those CAUSE bits
  exactly this way is the header's statement, not a measurement. Next: the diagnostic's interrupt-register tests ("Heart Interrupt Registers").
- **Whether HEART drops a pending interrupt bit when a Bridge sends a clear packet.** **Unknown: no shipped software or published source depends on it.** The Bridge sends a clear packet only with its interrupt mode bit set; the IP27 build of IRIX leaves it clear at attach ([Bridge routing](../bridge/routing-and-diagnostics.md)); the IP30 build was not read for it, and its handler acknowledges through CLR_ISR (established). It would be settled by setting the mode bit on a Bridge pin, asserting then deasserting it, and reading ISR between and after. No software here can do that unprompted; the Bridge pages hold the packet encoding.
- **A widget interrupt packet whose vector is 64 or more.** **Unknown: no shipped software or published source depends on it.**
  The packet's vector is eight bits wide (data bits 7:0 in the Crossbow specification; the Bridge specification also gives an eight-bit field, section 11.1, printed p. 117, and INT_FLD at bits 7:0, section 3.8.7, table 35, p. 40; IRIX packs it at bits 31:24 of
  a widget's interrupt destination upper word, `INT_DEST_UPPER` in the HEART header), and HEART's interrupt status
  register has 64 bits. Whether HEART ignores the packet, masks the vector to six bits or raises an error is not stated anywhere
  read. It would be settled by sending a widget interrupt packet with vector 64 or more (for example from a Bridge programmed to a vector of 0x40) and reading ISR, CAUSE and WID_ERR_TYPE afterwards. No software here can send one: IRIX 6.5.7 `heart_intr_alloc` takes device vectors from 64-bit level masks (never above 63)
  and widget errors from the fixed 51 to 58, OpenBSD `xheart.c` allocates bits 3 to 15 for Bridge sources, and the census has no
  access to the widget's interrupt register at widget offset `0x80`, the register a widget's packet writes. Routes tried: IRIX 6.5.7
  `heart.h`, `heartio.h` and the kernel's HEART driver, the 6.5.30 `heart.o` readings, the PROM and `ide` census, OpenBSD. A model
  should log such a packet as unexpected and pick no behaviour.
- **Registers no held code reaches.** (COMPARE is no longer one of these: the IRIX 6.5.7 diagnostic source uses it, see its row.) FC0_TIMER, FC1_TIMER, MLAN_CLK_DIV, COMPARE, WID_STAT, WID_CONTROL, WID_LLP,
  WID_TARG_FLUSH: only the diagnostic's table names them. (MLAN_CTL, SDRAM_MODE and MEM_REF were in this list; the 6.5.30 PROM's MicroLAN routine writes MLAN_CTL, and the PROM's memory
  set-up writes the other two, see the table.) A check folded constant addresses linearly through the
  6.5.30 and 6.5-base PROMs, the 6.5-base and 6.5.30 `ide` and the 6.5-base `symmon` for the HEART window (kseg1
  `0xaff00000`, the `0x900000000ff00000` alias, and the widget-8 window) and found none of these eight; the `ide` base comes from a
  register the pass cannot follow, so that image is not covered (the `ide` table names them, which is how they are known). TRIGGER
  and SYNC are reached and their roles are given in the section above. Unknown: reset values. Valid end
  state unless a routine that sets them is found in code the pass could not follow. A PROM-monitor dump of each at power-on, before any firmware write, would give the reset values.
- **Small-data pointers.** The census follows loads of the widget-block pointers the kernel keeps in its small-data
  area only where the word holds an address inside a configured window; a pointer held in a register across a call
  is not followed. A widget-block access through such a pointer in a routine not listed above would be missed.

## Further evidence from the Octane HEART datasheet (established unless marked)

That datasheet was the project's own working note, not a published specification, so the mode above stays no-spec. Each statement in this section and in the next one carries its own rating and names its basis (shipped PROM or kernel address, an owner capture, or the R10000 manual by page); where a line names no basis, read it as inferred.

Disassembly addresses below are IP30 PROM 6.5.30 (SHA-256 `ee4722ca...a49972`) execution addresses (`0xbfc...` and `0x1fc...`) or the 6.5.30 IP30 kernel
(`0xa8000000...`), unless noted; they are software evidence, not hardware measurement.

**Owner reads on a HEART revision F Octane2 at PROM time (established, one read each, 64-bit).** Widget ID `0x18000000` returned `0x000000006c00106d`; widget status
`0x18000008` returned `0x60`; request timeout `0x18000028` returned `0x28`; widget error status (`+0x60`) returned 0 and the error mask (`+0x68`) `0x3ff7fc0f`;
physical `0x2000` returned 0 and a later capture shows the low window is 16 KiB with a bus error at `0x20003000`. None is a reset value, a write result or a
measurement of the Octane's own revision. The IRIX header numbers revisions A to D as 1 to 4, and the PROM prints the letter as `'A' + revision - 1`, so the F part reads 6 and E would be 5 (inferred; no E part has been read). A public inventory of an Octane reports HEART revision D (numeric 4); by the identification layout that part would read `0x4c00106d`, but no raw read of it is held (inferred). The stock diagnostic expects status bits 5 and 6
set and bits 7 to 15 clear. Nothing else in the common block has a measured 64-bit response; the 64-bit slot at `+0x00` holds the word at `+0x04`, and OpenBSD and Linux
name the low 32-bit word of each slot at slot + 4 (+0x04, +0x0c ...). The common block ends at `WIDGET_TFLUSH` `+0x50`; the Crossbow-specific area starts at `+0x58`. Crossbow
widget 0 specification facts are not transferred to HEART. Unknown: reset and read/write behaviour of the error address upper and lower words (`+0x10`, `+0x18`), control
(`+0x20`), interrupt destination (`+0x30`, `+0x38`), error command (`+0x40`), link configuration (`+0x48`) and flush (`+0x50`) slots and the upper half of every 64-bit
read; would be settled by one 64-bit read per slot from the same initialised monitor state, and cold-reset values by reads before firmware initialisation. The stock graphics diagnostic reads `+0x10` as a
64-bit word and branches on zero, which sets no revision-F value.

**ECC saved-address layout and syndromes (established, held IRIX 6.5.7 and 6.5.30 diagnostic).** The saved address is requester in bits 43 to 45 (values 0 to 3 are
processors, bit 45 an I/O requester), an address-error classification at bit 42 (clear for data errors), syndrome in bits 34 to 41 and physical address in bits 0 to 33. Saved
error data is separate from the corrected value the read returns; the held single-bit consumer checks that it differs by one bit. The decoder and three entries in the unchanged
diagnostic's table identify syndrome `0x13` as data bit 0 and `0x23` as data bit 1; the decoder classifies `0x30` as two-bit corruption, which is the XOR of those two columns (an
inference for a linear code; it clears neither the full encoder nor the double-bit exception route). The held cleanup writes cause and the pending interrupt status separately, and
selected-bit acknowledgement is also in public drivers; this supports separate cause and interrupt state but not latch replacement, assertion latency, cross-clearing or
correction-lock behaviour. The diagnostic writes a scratch doubleword with mode bit 19 set, restores mode, reads the word and polls cause; no run establishes which physical event
a revision F HEART reports or what it returns.

**Memory descriptors and sizing.** The PROM invalidates the four fitted-board descriptors, probes each bank with a temporary descriptor (`0x81bf0040` per bank, writer
`0x1fc31180`), tests presence at offsets 0 and 8 (`0x1fc31710`), derives capacity from a 16-word table at file offset `0xa2d58` through the routine at `0x1fc319e0`, checks a density bit
below HEART revision 6 (`0x1fc318c8`) and a half-size rule at revision 6 (`0x1fc3196c`), then tests the data lines at two words of each bank (`0x1fc36300`) and, after compaction,
writes each address at power-of-two offsets below the total and reads them back (`0x1fc36240`); neither touches every word. The capacity table tops out at 2 GiB (`0x01bf0040`, row `0x34`);
compaction (`0x1fc31aec`) places only banks whose size field is 63, 31, 15, 7, 3, 1 or 0 (2 GiB down to 32 MiB in powers of two) from temporary base `0x40` upwards in 32 MiB units,
largest bank first, then removes `0x40`; four 2 GiB banks end at base `0x140`, inside the nine-bit field. HEART has room for eight descriptors but the IP30 software addresses four. The
kernel only reads descriptors: its sizing helper reads the 32-bit word at `0xaff00020 + 4 * bank` and returns `(size field + 1) << 25` when bit 31 is set, else zero; a second helper returns the
base field shifted left by 25; neither reads the density field. Published capacities (established, owner's guides): Octane 007-3435-004 pp. 54 to 55 allows 32, 64, 128 and 256 MB DIMMs, 64 to
512 MiB a bank and at most 2 GiB; Octane2 007-4207-002 p. 47 allows DIMMs up to 1 GB, 64 MiB to 2 GiB a bank, at most 8 GiB, the highest-density pair in bank 1; both fill banks from bank 1 without a
gap with two matched DIMMs per bank. More than 2 GB needs HEART revision F and board 030-1467-001 (two SGI support posts, 1999 and 2000; that board is quoted at 4 GB and required for four-bank DIMMs).
Published `hinv` captures report totals of 320, 640 (revision D), 1024 (revision F) and 2048 MiB (dual 250 MHz Octane), not banks. In model runs the stock PROM wrote `0x81bf0000 0x81bf0040 0x81bf0080
0x81bf00c0` for 8 GiB and `0x814f0000 0x814f0010 0x814f0020 0x814f0030` for 2 GiB, `0x819f0000 0x814f0020` for 1536 MiB and `0x814f0000 0x81470010` for 768 MiB; this shows the PROM and kernel
accept the model's answers, not that the hardware answers so. The PROM writes mode bits 21, 11 and 4 and clears 21 after its RAM probe, writes `0x00084000` to memory refresh (`0x10`) and eight values
`(index << 16) | 0x21` to the memory mode register (`0x08`); the electrical effect is not established. The R10000's address space (established, R10000 manual v2.0): 40-bit physical address, EntryLo page
frame number in bits 33:6, uncached attribute on SysAD[59:58] so no physical address bit selects an attribute space, FrameMask clears EntryLo[33:18] when its bits are set. IRIX parks software flags in
EntryLo[33:32] and masks them with FrameMask `0x0000c000` before the TLB write (inferred, from an emulated Origin-class boot). HEART's bus-error address register carries 40 bits (bits 39:0) per the kernel
decoder; OpenBSD maps widget w's large window at `w << 36` (inferred), so bits 39:36 select a widget's 64 GiB large window and a 36-bit mask would alias every large window onto widget 0. Unknown: whether
HEART or Crossbow alias RAM or registers for nonzero 39:36 outside a widget large window, what widget 0's large window overlays, and the answer for absent widgets' large windows; would be settled by a
bounded uncached read of `w << 36` for absent widgets or a HEART specification.

**How the PROM measures one bank (6.5.30 `IP30prom.bin`, read in full from `0x1fc31180` to `0x1fc31b9c`; established, no hardware run).** The descriptor of bank *n* is the 32-bit word at `0xaff00020 + 4n`; the writer (`0x1fc31b78`) follows the store with a read of `0xb8000000` as a barrier. Layout as the code uses it: bit 31 valid, bits 8:0 base in 32 MiB units, bits 21:16 size minus one in 32 MiB units, and a three-bit field at 24:22 that the probe fills from its table (their hardware meaning is not shown). For each bank the PROM stores the temporary descriptor `0x81bf0040` (valid, 2 GiB, base `0x40`) and probes the window at physical `0xa0000000` (uncached) with `0x1fc316e0`: it stores `0x5555555555555555` at offset 0 and the same value shifted left one at offset 8, reads offset 0 back, and counts a mismatch at either doubleword as a data-line failure (bit 0 for offset 8, bit 1 for offset 0; any failure invalidates the bank after a diagnostic line). If both pass, `0x1fc319e0` runs four alias tests and builds a flag byte: for each offset (`+0x100`, `+0x08000000`, then `+0x02000000` and a last one) it writes a pattern at one address and its complement at the other, and sets the flag when the pattern survives (the two addresses are distinct storage). The flags are `0x20` for `+0x100`, `0x10` for `+128 MiB`, `0x08` for `+32 MiB` (tried only when `0x10` is clear) and `0x04` for the last offset, which is `+1 GiB` when the `+128 MiB` test passed or the HEART revision is 5 or below, and `+64 MiB` otherwise (revision read from the top nibble of the word at `0xb8000004`). The flag byte divided by 4 indexes the 16-word table at file offset `0xa2d58`, whose entries are descriptors with base `0x40`: `0x40`, `0x10040`, `0x430040`, `0x470040`, `0x8f0040`, `0x9f0040`, `0x40`, `0x40`, `0x1010040`, `0x1030040`, `0x1470040`, `0x14f0040`, `0x19f0040`, `0x1bf0040`, `0x40`, `0x40` (sizes 32 MiB to 2 GiB in doubling steps, with bit 24 set for every row whose `0x20` flag is set; the four rows that repeat `0x40` are impossible combinations). The result with the valid bit ORed in replaces the temporary descriptor. On revision 5 and below a row with bit 22 set gets a further density test (`0x1fc318c8`: zero at `+0x80` of the window, ones at `+0x02000080`, read both; if the two reads are equal the bank is rejected with a diagnostic line and its descriptor cleared), and on revision 6 and above a half-size test (`0x1fc3196c`: store zero at offset 0 and ones at `window + (size units << 24)`, read offset 0 and halve the size field if it is no longer zero). Compaction (`0x1fc31aec`, above) then rewrites the bases. So a little-endian PROM that wants the stock sizing needs only these stores and loads; nothing here is timing, and the memory mode and refresh values the PROM writes afterwards are in the paragraph above, with their electrical effect still unknown.

**Interrupt, counter and start-up expectations (held IRIX 6.5.7 sources).** The PROM zeroes all four processor masks before enabling interrupts, later enables the bus-error source per active processor and the
exception source for the boot processor; IRIX clears all four again and installs per-processor error and inter-processor sources; both write the interrupt set register for inter-processor requests; the PROM clears
received requests through the clear register; the kernel clears recorded error causes by writing back what it read. PROM processor-start waits and IRIX microsecond delays poll the counter as an advancing clock, the PROM
using 12,500,000 ticks as a one-second timeout, so a fixed counter prevents them completing. The PROM reads processor status to select the lowest-numbered active processor as boot master, changes processor-disable bits
while starting the others and enables cached PROM access after early checks; the firmware reset path requests system reset through the mode register. None establishes reset status bits, timing or reset propagation. The
processor status register at `0x1ff00080` has widget number in bits 3:0 (Linux `heart.h:230-240`); the 6.5.30 kernel reads its low nibble and puts it in bits 63:60 of PCI 64-bit DMA addresses, and the owner's `hinv` shows one
fitted processor; the full reset word is unknown. In a 6.5.30 run the SCSI response queue base was `0x8300000020970000`, carrying widget 8. Bridge interrupt packets carry the vector in data bits 7:0 and the set or clear
choice in bit 8 (Bridge specification pp. 39 to 40 and 117 to 119, Crossbow specification pp. 64 to 65, established); OpenBSD and Linux both select HEART interrupt destination offset `0x80`, and OpenBSD allocates Bridge sources from
HEART bits 3 to 15.

**MicroLAN (established).** OpenBSD writes a 64-bit command to processor-interface offset `0xb8` packing `(pulse << 10) | (sample << 2)`, polls until bit 1 reports completion and returns bit 0 as the sampled level; its reset
timing is pulse and sample `(500, 65)`, read bit `(6, 13)`, write one `(6, 110)`, write zero `(80, 30)`, bytes least significant bit first (driver timings, not a specification). The stock 6.5.30 PROM writes `0x82104` to the low 32-bit
word at `0xbc` and polls its bit 1 (poll at `0xffffffff9fc6d748`); the 32-bit access is a firmware requirement and the low-word reading follows the big-endian layout with no width measurement.

**Widget error registers and the failed-store path (established from disassembly; the published sample transcript is established).** Widget `+0x60` is the 64-bit error type and `+0x68` the error mask; the recognised classes are bits
0 to 3, 10 to 18 and 20 to 29, forming `0x3ff7fc0f` (IRIX 6.5.7 `heart.h`). The PROM writes that mask and writes all recognised bits back to status after probing (`0xbfc1339c`); the kernel zeroes the mask, reads and writes back status, zeroes
the 32-bit command word at `+0x44` and writes `0x3ff62c07` to the mask; that read-then-write-back pattern suggests write-one-to-clear and the mask is writable, though the diagnostic table calls status read-only for its generic register test. The
kernel's handler reads `+0x60` (error type), `+0x44` (common error command), `+0x14` and `+0x1c` (common error address upper and lower words), `+0x90` (PIO read-timeout address), `+0x70` and `+0x78` (PIO error upper and lower values), checking payloads
only when the matching type or cause validity bits are set. A read to an empty Crossbow port ends in a PIO read time-out (established, *Octane_ide Reference Guide* 108-0217-002 p. 55 transcript: widget 13, `0x900000001d00002c`, widget error type
`0x8`, captured address with processor number, widget 13, offset 0; ISR `0x8004000000000000`, mask `0x8000000000000000`, cause `0x10000`, CPU Cause bit 14). A write is inferred to fail the same way, by timeout, with type bit 2 ("write request time-out"
at kernel `0xa8000000203ac8d8`, decode table `0xa800000020423678`, tested at `0xa800000020026014`), type bit 1 "PIO XIO access error" and bit 0 "PIO widget configuration register access error"; the read time-out is type bit 3 (tested at
`0xa800000020024874`). The failing address latches in `+0x70` (address bits 39:32 in 7:0, processor number in 23:22, write flag in bit 15, set for a store: established from the IRIX 6.5.7 handler) and `+0x78` (address bits 31:0), loaded at `0xa800000020024100` and
`0xa80000002002410c`; for a read time-out it is in `+0x90` (processor in 19:18, widget port in 15:12, address bits 23:12 in 11:0; the sample `0xd000` is widget 13, offset 0). The kernel's guarded-store probe (`0xa80000002001c494` to `0xa80000002001c5dc`)
with interrupts off reads `+0x60`, stores a doubleword zero at `+0x40` (`sd $zero, 0x40(...)` at `0xa80000002001c4b0`, kseg1 alias of physical `0x18000000`), reads `+0x0`, writes the old `+0x60` back, reads and writes back cause (`0x10040`), reads
the processor ID as a flush, stores zero of the probed width and flushes with processor-ID and widget-ID reads and a `sync` twice, reads uncached physical address 0 as a barrier, and reports failure if CPU Cause bit 14 is pending or HEART cause bit 16
is set; it never tests cause bits 40, 41 or 42 or the bus-error address register `0x88`. HEART cause bit 16 is the widget error summary and raises ISR bit 63 (HEART exception; established from the transcript). The PROM zeroes the four masks early
(`0xbfc15a3c`, `0xbfc329fc`), writes the widget error mask (`0xbfc1339c`), arms bit `59+n` in each present processor's mask (`0xbfc133c0` to `0xbfc133e4`) and ORs bit 63 into the starting processor's mask (`0xbfc13444` to `0xbfc13450`), first clearing cause
bit 16 if ISR bit 63 is already set (`0xbfc133ec` to `0xbfc13410`); the kernel's reset (`0xa80000002003ed30`) arms `(1 << (n+42)) | (1 << (n+46)) | (1 << (n+59)) | (1 << 63)` for the calling processor and `0xa80000002003edd4` the same four bits for each processor it
starts, so bit 63 is unmasked after PROM and IRIX initialisation; IRIX dispatches ISR bits 59 and above to its error path (`0xa80000002003fe98` calling `0xa80000002016ed08`). The PROM's mode word has bit 13 set on every path (`0xbfc13344` to `0xbfc1334c`, `0xbfc134fc`
to `0xbfc13508`, stored at `0xbfc13380`); bit 13 is `INT_EN` in the monitor's table, and the constant the PROM ORs into MODE, `0x0201beff`, includes it (established). Whether it gates widget errors is unknown: the PROM sets it on every path read and nothing held clears it. Clearing it, provoking a read of an empty widget and reading CAUSE bit 16 and ISR bit 63 would settle it. Linux masks every vector, arms bits 51 to 58 and 63 plus its bus-error bit (59 or 60) on processors 0 and 1, and on a nonzero cause prints
"HEART ATTACK!" and panics (so a write time-out that sets bit 63 would panic it, inferred); OpenBSD arms only bits 3 to 15 and allocates nothing at level 4. The PROM's error snapshot routine (`0xbfc5bad4`) prints ISR, cause, bus-error, PIU and widget error registers and clears
(widget part only if cause bit 16 was set); `0xbfc5c030` does the same clear; neither panics. The stock `ide` fails its HEART check-out with "Heart Interrupt Status Register is not 0" when ISR (ignoring the timer bit) is nonzero, prints cause when ISR bit 63 is set and the widget
error type when cause bit 16 is set, fails on nonzero `+0x10` or `+0x18`, and its widget-error wait polls ISR bit 63 up to 255 times then checks cause bit 16 ("widget_err not set in H cause"). Widget 0's own error vector is ISR bit 58 and widget 15's is bit 57 (Linux and OpenBSD names); a Bridge
master abort reaches HEART as that interrupt packet, not as a PIO time-out (inferred). The request-timeout register (`+0x28`, low word `+0x2c`): the PROM stores `0x28` in the low word (`0xbfc13454`), the kernel stores `0x9c40` or `0x80` when a debug halfword is set (`0xa80000002003ee58` to
`0xa80000002003ee70`), the owner read returned `0x28`; the kernel's attach reads the word and writes `0x80` only if the value is lower (held 6.5.7 `giobr.c` lines 793 to 804). Its unit, whether it times writes and which chip times a dropped write are unknown. Unknown: the interval between a refused store and its report; whether `+0x70`
and `+0x78` hold the full 40-bit address of a store stopped at an empty widget; whether a second error overwrites or is dropped; whether type bits clear by write-one; reset values; the power-on mask; which processor is chosen when several have bit 63 armed (the kernel arms bit 63 in every processor's mask at start-up, the boot processor in its interrupt set-up and each other processor in its own, and the error code arbitrates with a shared in-progress map, so software does not choose one; what the chip does with several armed masks is the hardware's and is unknown); whether the Crossbow also sets a link or widget-0 status bit for a request to a dead
link; the width of other stores and reads at `+0x40` (`+0x40` takes a 64-bit zero store in the kernel probe; its read is never issued there).

**DMA path and coherence (published documents).** The Bridge specification rev 4.0 (revision-D silicon, sections 4.3 and Figure 4, printed pp. 57 to 66) divides 32-bit PCI DMA addresses into local space below 1 GiB (apart from a per-device flush window at `0x3fff0000` to `0x3fffffff`), page-translated space from 1 to 2 GiB and a 2 GiB direct window
above `0x80000000`; in the direct window the map register supplies the destination widget and upper Crosstalk address bits and the low 31 bits pass through; when the map's upper address field is zero and its 512 MiB offset bit is set the Bridge adds `0x20000000`; the initiating device's register selects direct-window byte swapping and coherent attributes
(pp. 41 to 43, 58, 61, 65 to 66). OpenBSD limits DMA allocations to the first 2 GiB, maps a physical address into the direct window by adding `0x80000000` and programs the map for widget 8 with the 512 MiB offset bit clear, so PCI `0xa0000000` reaches Crosstalk `0x20000000` (`ip30_machdep.c` 142-148, `xbridge.c` 1988-1995, 2048-2068). The IRIX 6.5.7 PROM instead
programs a direct map for HEART with the offset enabled, so PCI `0x80000000` reaches Crosstalk `0x20000000` (the PROM library's Bridge code, rev 1.87 lines 109-129, 908-929, and its IP30 board code, rev 1.115 lines 1020-1079); the 6.5.30 IP30 kernel does set the offset bit: its direct-map set-up compares the translated address with `0x20000000` and then writes add-512 set, offset 0, so PCI `0x80000000` reaches `0x20000000` (established; addresses and the miniroot kernel's copy are on the [Bridge page](../bridge/README.md), section on DMA translation). Whether the 6.5.30 PROM writes the same word was not searched. The Octane Technical Report (pp. 2-15 to 2-19) identifies HEART as the memory and Crossbow interface and assigns I/O-to-memory coherence monitoring to
its processor interface unit; it gives no accepted-address list, read response generation or coherence and error protocol. HEART's returned coherency state, duplicate tags and reset straps are unknown.

## Further facts from the Octane HEART datasheet

- **EntryLo example (R10000 manual v2.0, printed pp. 239 to 240 and 260; established for the field layout).** An EntryLo of `0x1f_0081_532f` decodes as cache attribute 5, dirty, valid, global, page frame
  field (bits 33:6) `0xc02054c`, with bits 36:34 set outside the field. EntryLo bit n is physical bit n+6, so bits 33:32 are physical 39:38; the manual defines no physical bit for 36:34 and says to write
  reserved bits 61:34 as zero. With FrameMask `0x0000c000` applied, the processor drives `0x2054_c000` (bits 39:36 clear, RAM), so those flags are not evidence that HEART ignores high address bits: HEART never
  sees them (inferred). A quoted RAM address `0x2056_4000` that came with the example does not match its own frame number, so the pair came from different entries or a transcription slip. Unknown: the EntryLo and
  FrameMask the PROM writes; a TLB-write trace would settle it.
- **Absent PCI device probe (established, 6.5.30 IP30 kernel).** A guarded configuration read of absent PCI device 5 through the Bridge Type 0 aperture (`0x1f025000`) takes a catchable data bus error; the
  kernel then reads widget `+0x60`, `+0x44`, `+0x14`, `+0x1c`, `+0x90`, `+0x70` and `+0x78` in that order before classifying the error. It checks the payload registers only when the matching cause or error-type bits are set,
  so with those clear its guarded-probe path derives the faulting address from the trapped instruction, acknowledges the error and returns failure to the probe caller. Whether the physical HEART logs zero after a Bridge
  master timeout is unknown.
- **PIO read-timeout transcript.** The published `ide` transcript (108-0217-002, PDF p. 55, printed A-3) shows the empty-port read as a data bus error with widget error type `0x8`, cause `0x10000`, ISR
  `0x8004000000000000` and mask `0x8000000000000000` (established).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register inventory](#register-inventory) and [registers.md](registers.md) |
| reset values | Unknown: reset values of all registers (no held code compares a register with a reset value; the [reads on an Octane2](#reads-measured-on-an-octane2) are after firmware); would be settled by a register dump at power-on before any firmware write. See [Reset expectations](#reset-expectations) |
| bring-up sequence | [Access sequences](#access-sequences-established-unless-marked) and [Reset expectations](#reset-expectations) |
| interrupts | [Interrupt vectors](#interrupt-vectors-established-names-from-the-monitor-table-at-0x48858) and [Cause bits](#cause-bits-established-names-from-the-kernel-and-monitor-tables) |
| DMA and descriptor formats | [DMA from a widget](#dma-from-a-widget) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error handling in the kernel](#error-handling-in-the-kernel-dobuserr_common-read-for-the-cause-paths-below) and [Failed uncached accesses](#failed-uncached-accesses-widget-slots-and-memory-wrap-irix-657-source) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Routines in the IP30 heart.o build](#routines-in-the-ip30-hearto-build) and [Against the public driver](#against-the-public-driver-reported-after-the-reading-above) |
| pixel formats and arithmetic | Not applicable: HEART moves no pixel data; graphics widgets sit behind the Crossbow |
| algorithms | [Memory bank wrap](#memory-bank-wrap) (the PROM's size probe) and [Interrupt vectors](#interrupt-vectors-established-names-from-the-monitor-table-at-0x48858) (vector allocation) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Used by

- [HEART error, timer and reset routines of the IP30 kernel](../../software/kernel/ip30/heart-routines.md)

## Cold read

Last read at 0f1117da052c on 2026-12-21: 13 gaps fixed, 12 hardware-only, 10 model approximations listed below.

- Reset values: the model resets MEM_REF, MEM_ARB and SDRAM_MODE to zero; the IRIX header gives MEM_REF power-on defaults of 2 lines and period `0x1000`. WID_ERR_MASK resets to zero (the PROM then writes `0x3ff7fc0f`).
- The widget PIO error latch never sets bit 15 of WID_PIO_ERR_UPPER; the page records bit 15 as the write flag, set for a store.
- BERR_ADDR, BERR_MISC and PIU_ERR read zero and are never latched, and WID_ERR_CMDWORD is never set; the page gives their layouts and the causes that fill them.
- The saved memory-error record puts the requester in bits 44:43 and keeps bit 42 clear; the IRIX header gives the requester in bits 45:43 and bit 42 as the address-error flag. The layout is established, not an approximation.
- COMPARE is stored and never fires; the diagnostic source expects ISR bit 50 to become pending when COUNT reaches it.
- MODE bit 25 (`COR_ECC_LCK`) makes the model refuse injection and forced writes; the page leaves what the bit blocks unknown.
- A widget error's bit 63 ignores MODE bit 13 in the model; whether HEART gates it is unknown.
- The model reports a failed store or read into CAUSE and WID_ERR_TYPE at once; the page leaves the delay unknown.
- MLAN one-wire pulse and sample counts are timed as microseconds; the unit is unknown.
- The `octane` (revision 4) identification word, status word and mode request limits are model choices; only the revision F values were read.
