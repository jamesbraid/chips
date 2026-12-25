# CRIME

The CRIME register map (registers, fields, resets) is kept in the crime repository, `devices/crime` there. This directory holds the census of the IRIX 6.5.30 IP32 binaries and the notes read from them, as evidence only; this repository no longer has a CRIME unit or header.

Also known as: the O2 memory controller, CPU interface and interrupt controller; Petty Crime (ID 0xA revision 0); CRIME 1.1, 1.3, 1.4 and 1.5, the IP32 (O2) system controller.

Mode: **spec-backed** (see [references/documents/specs.md](../../references/documents/specs.md): CRIME 1.5 Specification, revision 0.3; its CPU
interface and memory controller register map is transcribed in
`references/documents/specs/crime-1.5-specification-rev0.3.registers.md`). O2 (IP32) memory controller, CPU interface,
interrupt controller and timer. This page covers the CPU interface, the error registers, the interrupt registers,
the timer and the memory controller. The rendering engine (base `0x15000000`) is covered in full by the separate graphics
workspace; this page keeps only its register-level evidence from the IRIX 6.5.30 objects (the sections from
"Rendering engine registers" on), and what the engine draws, shades or textures is not described here.

Every fact below was first read from the IRIX 6.5.30 IP32 files: the kernel object (`kernel.o`, relocatable) and
`trap.o`, the CPU PROM image, the diagnostic (`ide.IP32`) and the monitor (`symmon.IP32`). There is no linked IP32
kernel, so a kernel routine is cited as `name` at its `kernel.o` offset. The published specification and the public
Linux and NetBSD drivers were read afterwards, to report agreement and conflict, never to supply a fact. OpenBSD's
CRIME code was looked for and not retrieved; nothing here depends on it.
Census: [census/](census/census.md) (`census.tsv`, `fields.tsv`, `context.tsv`, `census-sites.tsv`,
`census-windows.tsv`), config [`tools/configs/crime.json`](../../tools/configs/crime.json). Register header: the crime repository (`CRIME.h` and `CRIME_DECODE.h`), which is canonical for CRIME; this repository no longer generates a CRIME header.

## Addresses and widths

Rating: established. What the shipped IRIX 6.5.30 code does is read from binaries, which shows what software expects of the chip; a hardware fact is established only where a specification page or the public IRIX header is cited.

- The register block is at physical `0x14000000`. Every image builds it as `lui 0xb400` (the uncached 32-bit window);
  the kernel's exception and interrupt paths use that constant directly, with no pointer in memory.
- Every kernel, monitor and PROM access in the census is a doubleword `ld` or `sd` (census width 8). The exceptions are
  32-bit `lw` reads by the diagnostic and by PROM routines: the identification register at `+4` (the low word of the
  doubleword) and the bank control registers, read as word pairs from `0x208` to `0x244`. The specification says the
  registers accept doubleword access only, so whether a word read works is unknown, and the shipped code relies on it
  (see "Against the published specification").
- The PROM's memory sizing indexes the bank control registers (`0x208 + 8n`). The census records the base slot of each
  routine that spells an offset and misses those loops; they are read by hand below.
- No scanned image touches `0x248` (refresh counter) or `0x4048` (the 1.5 location of the CPU error status). The
  census window covers `0x0` to `0x40ff`.
  The IP32 PROM firmware segment (file offset `0x9300`, loaded at `0x81000000`) is in the census as `ip32-prom-segment`
  (19 sites, established): it reaches `0x0`, `0x4`, `0x8`, `0x38`, `0x200` and `0x208`. The bank loads at `0x210` to
  `0x240` are found by hand, not by the scan (inferred).

## What identifies the chip

Rating: established. What the shipped IRIX 6.5.30 code does is read from binaries, which shows what software expects of the chip; a hardware fact is established only where a specification page or the public IRIX header is cited.

- `get_crimerev` (`kernel.o` `0x11838`, read in full) loads the identification doubleword at `0x0`. It takes the low
  nibble as `rev` and the upper 32 bits (bits 63:32) as `hi`. If `hi` is 0 it returns 0 when `rev` is 0 and 0x11 for any
  other `rev`; if `hi` is 1 it returns 0x13; any other `hi` returns 0x14. The result is cached in kernel data.
  Callers test only zero versus non-zero (the error decode, `mlreset`, `ecc_meminit`).
- The PROM and the diagnostic read the identification word at `+4` and compare it with 0xa0 and 0xa1 only: 0xa0
  selects the path for revision 0, 0xa1 the path for revision 1.1. No shipped routine compares it with another value.
  The PROM's low-level helper at `0xbfc06708` returns `id & 0xf`. The compares sit in the routine at `0x8102f8d0` (0xa0 builds no graphics record, 0xa1 names it `SGI-CRM, Rev B` or `Rev C` by bit 0 of the engine control word) and `display_init` (0xa1 only; see [software/firmware/ip32/prom-firmware-gbe.md](../../software/firmware/ip32/prom-firmware-gbe.md)).
- Why the kernel reads bits 63:32: the upper word is a minor-revision discriminator of the pre-1.5 parts (0 is 1.1, 1 is 1.3, larger is 1.4), by the IRIX return values and NetBSD's attach text agreeing ([devices/crime/coverage.md](coverage.md)). What a 1.5 holds there is **unknown**; the specification's identification register has only bits 7:0
  (ID value 7:4, revision 3:0). See the open entry. A shipped part does hold a nonzero upper word: the QEMU manual page for CRIME reads the NYCBUG dmesgd 5290 NetBSD 9.99.31 report of an R12000 O2 as `rev 1.4 (CRIME_ID: 17592186044577)`, that is `0x1000000000a1`, upper word `0x1000` (established for that machine; the report was re-read on 2026-12-21 and prints exactly that line, for a NetBSD/sgimips 9.99.31 boot on an O2 with an R12000, revision 2.3), and the OpenBSD 5.2-current report (dmesgd 2432) prints `crime rev 10.1`, read as ID nibble and revision, so the low byte is `0xa1` (inferred from the print format). No public capture shows `0xb1`.
- A CRIME 1.5 resets to `0xb1` (spec Table 5-8). It does not satisfy the IP32 graphics probe: `crimeProbe` returns 0 for it, and `crime_earlyinit` treats only a return of 1 as success (established: `crime_earlyinit` returns 0 at once when `crimeProbe` returns 0, by the branch at 0x4e98 to 0x52cc and on to the common return at 0x5180; it initialises no graphics state on that path). The PROM compares the word with `0xa0` and `0xa1` only, so `0xb1` matches neither graphics path. The kernel's own `get_crimerev` never tests the high nibble (the published source has the "No CRIME chip found" panic compiled out), so a `0xb1` part is classed as revision 1.1 from its low nibble and takes the `0x48` status layout. Established; whether a real 1.5 boots the shipped IRIX 6.5.30 graphics is unknown.

## Register inventory

The census reaches 26 register rows (offsets `0x0` to `0x58`, `0x200`, `0x208` to `0x240`, `0x250` to `0x270`) from the
kernel object, the graphics object, the monitor, the diagnostic and the PROM (230 access sites). 24 rows are in the
specification's map; `0x50` and `0x58` are not. Counting the eight bank control registers as one kind, the census
reaches 19 register kinds; with the two the code never reaches (`0x248`, `0x4048`) the page grades 21 kinds:
**19 established, 1 inferred (`0x50`), 1 mixed (`0x30`: layout established, kernel use inferred), none unknown**; the unknowns are inside entries (counted below), not whole registers.

### Graded register table

Width and access are what the instructions do. Each entry starts with the physical address, the form the register
map and the inventory use; the offset from `0x14000000` is in brackets. The grade says whether the role is
established (the routine read in full, a symbol or string the binary carries, or code arithmetic), inferred (a reading
from a store pattern or from a name the binary carries, with the reasoning given) or unknown. Names are the
specification's, with the table in brackets, except `0x50` and `0x58`.

- `0x14000000` (`0x0`): ID / revision (spec Table 5-8, p. 5-26). Established.
  Eight bytes wide, with a four-byte read at +4. Read only.
  `get_crimerev` reads the doubleword at 0x1184c and keeps the low nibble as the revision and bits 63:32 as a second value.
  `__sysad_wbflush` reads it at 0x13ec after a `sync` to drain posted stores. The PROM and the diagnostic read it too.
- `0x14000008` (`0x8`): CPU interface control (spec Table 5-9, pp. 5-26 to 5-27). Established.
  Read and written at eight bytes. Touched by `mlreset`, `flushbus`, the probes, `crm_softreset`, `crm_hardreset`, the PROM and the diagnostic.
  `mlreset` reads it at 0x8754 and writes the value it builds at 0x87ac. For a processor whose implementation field (PRId bits 15:8) is below 0x23 it clears bits 13, 12 and 9; otherwise it clears bit 9 and sets bits 13:12.
  `crm_softreset` stores 0x400 and `crm_hardreset` stores 0x800, each followed by a loop that never returns. `flushbus` reads it at 0x11cd4 to drain the bus.
- `0x14000010` (`0x10`): Interrupt Status (spec Table 5-10, p. 5-28). Established.
  Read, and written with 0 by `mlreset`. Touched by `intr`, the routine at 0xa2cc, the routine at 0x8168 (the body after `add_ioboard`), the diagnostic and the graphics object.
  `intr` reads it at 0xa5d4, ANDs it with the enable mask its interrupted context saved, and returns 0 or 1. The routine at 0xa2cc reads it at 0xa304 and 0xa32c.
  `mlreset` stores 0 to it at 0x87bc.
- `0x14000018` (`0x18`): Interrupt Enable (spec Table 5-11, p. 5-29). Established.
  Read and written at eight bytes. Touched by `splx`, `spl0`, `splhi`, `spl7`, `splprof`, `splint`, `VEC_int`, `kpreemption`, `mlreset` and the PROM.
  The `spl*` routines write a per-level mask taken from a kernel table, 8 bytes a level.
  `VEC_int` reads it at 0xc and writes it at 0x2c and 0x64. `kpreemption` writes it at 0x1d8, and `mlreset` stores 0 at 0x87b4.
- `0x14000020` (`0x20`): Software Interrupt (spec Table 5-12, p. 5-29). Established.
  Read and written at eight bytes. Touched by `intr`, `synthclock`, `synthackkgclock` and the PROM. `intr` returns 0 or 1.
  `synthclock` clears bit 28 (AND with 0xefffffff) before its store at 0xa02c. `synthackkgclock` clears bit 29 (AND with 0xdfffffff).
  `intr` reads it at 0xa6bc and stores it back at 0xa700 with bit 28 or 29 set from the pending counters `cause_ip5_count` and `cause_ip6_count`. Only bits 28 and 29 are touched.
- `0x14000028` (`0x28`): Hardware Interrupt (spec Table 5-13, pp. 5-29 to 5-30). Established.
  Read and written at eight bytes. Touched by `badaddr`, `wbadaddr`, the other probes, the graphics object's `crime_init` and the PROM.
  `badaddr` reads it at 0x14364 and tests mask 0x300080 (bits 21, 20 and 7) to see whether the probe failed. `crime_init` clears bits 19:16, and the PROM stores 0.
- `0x14000030` (`0x30`): Watchdog Timer (spec Table 5-14, p. 5-30). Established for the layout, inferred for the kernel's use.
  The specification lists it read/write: a read returns the 20-bit watchdog value in bits 19:0 (it counts once per 64 timer cycles) and the soft (warm reset) time-out flag in bit 20, both reset to 0. The crime repository calls that bit `warm_reset_timeout`; the specification's table names it "Watchdog soft (warm reset) Time Out". The published IRIX header disagrees on the layout (value in 14:0, flags at bits 16 and 19; the specification's is used here). The shipped code only writes it: `mlreset` stores 0 at 0x887c, and nothing scanned reads or sets it, so the watchdog stays off in these images.
- `0x14000038` (`0x38`): Crime Timer (spec Table 5-15, p. 5-31). Established.
  Read and written at eight bytes. Touched by `delay_calibrate`, `_ticksper1024inst`, `_cpuclkper100ticks`, `absolute_rtc_current_time`, the monitor, the diagnostic and the PROM.
  A free-running counter. `absolute_rtc_current_time` reads it at 0x11828 and returns the low 32 bits.
  `_cpuclkper100ticks` stores 0 at 0x14130 and waits for 23496 ticks. The PROM's microsecond delay polls the low 32 bits against 66 ticks a microsecond.
- `0x14000040` (`0x40`): CPU Error Address (spec Table 5-16, p. 5-32). Established.
  Read only, at eight bytes. Touched by `VEC_dbe`, `VEC_ibe`, `ecc_handler`, the save routine at 0xff08 and the monitor.
  `ecc_handler` reads it at 0xda1c and saves it raw to `crm_cpu_error_addr`. `VEC_dbe` reads it at 0x1c2e8 and `VEC_ibe` at 0x20dec. The address is printed as read, not shifted.
- `0x14000048` (`0x48`): CPU/VICE error status at the CRIME 1.1 location (references/documents/specs/crime-1.5-specification-rev0.3.pdf, location in Table 5-7, p. 5-25, fields in Table 5-17, p. 5-32). Established.
  Read and written at eight bytes. Touched by `VEC_dbe`, `VEC_ibe`, the `dobuserr` path, the probes, `ecc_handler`, `mlreset` and the monitor.
  `mlreset` stores 0 to it at 0x8760. `badaddr` stores 0 at 0x142a4 and reads it back at 0x142b0. `ecc_handler` reads it at 0xd9ec and clears it with a store of 0 at 0xda64.
  `get_crimerev` picks the layout: a non-zero result selects the three-bit layout, zero the ten-bit one.
- `0x14000050` (`0x50`): CPU error enable, the name the public NetBSD driver gives it (not in the CRIME 1.5 map). Inferred.
  Written only, at eight bytes. `mlreset` stores 0x3ff at 0x89a0 when `get_crimerev` returned 0: one enable bit per bit of the ten-bit status layout (inferred from the value). The PROM stores 0 at 0xbfc083bc during cold start. The published IRIX header says the register exists only in Petty Crime and that a write on revision 1 and above bus-errors, which fits `mlreset`'s guard but not the PROM's unconditional store (established; what the PROM's store does on a later part is not known).
- `0x14000058` (`0x58`): VICE error address (not in the CRIME 1.5 map). Established (offset, name and 30-bit mask, bits 29:0) from the public IRIX source header, which names it the VICE error address; which failed access latches is the name's meaning and the kernel's use of it (established), and the reset value is unknown.
  Read only. Touched by `VEC_dbe`, `VEC_ibe`, the save routine at 0xff08 and the monitor.
  `VEC_dbe` reads it at 0x1c318 and `VEC_ibe` at 0x20e1c. The save routine reads it at 0xff2c and saves it to `crm_vice_error_addr`, which is passed to `vice_err`. No routine read tests its bits.
- `0x14000200` (`0x200`): MC Status/Control (spec Table 6-13, p. 6-30). Established.
  Read and written at eight bytes. Touched by `ecc_enable`, `ecc_disable`, the PROM, the monitor and the diagnostic.
  `ecc_enable` stores 1 at 0x9254 only once memory is initialised and checking is enabled. `ecc_disable` stores 0 at 0x9268.
  The monitor's `wbflush` reads it at 0xa002852c as a write-buffer drain.
- `0x14000208` (`0x208`): Bank 0 control (spec Table 6-14, p. 6-32). Established.
  The monitor reads it as a doubleword and the diagnostic as a word. The PROM's indexed sizing writes it.
  The monitor's `cpu_get_memsize` reads it at 0xa0027e44 and counts 128 MB when bit 8 is set, 32 MB otherwise.
  The diagnostic reads its low word at 0xa00f0230 (the word at register offset +4, so `0x20c`, `0x214` and so on up to `0x244` for bank 7; a word load at the register's own address would return the high half on a big-endian CPU). The PROM's sizing stores the candidate address's bits 29:25 in the low 5 bits, with bit 8 set.
- `0x14000210` (`0x210`): Bank 1 control (spec Table 6-14, p. 6-32). Established.
  The monitor's indexed loop and the diagnostic read it, and the PROM's indexed sizing writes it.
  The monitor's loop reads it at 0xa0027e78. It skips the bank when its value equals bank 0's; otherwise bit 8 picks 128 MB or 32 MB.
  The diagnostic's word read is at 0xa00f0260.
- `0x14000218` (`0x218`): Bank 2 control (spec Table 6-14, p. 6-32). Established.
  The same monitor loop reaches it at 0xa0027e78 as it does bank 1. The diagnostic reads its low word at 0xa00f02a8 and applies the same size rule.
- `0x14000220` (`0x220`): Bank 3 control (spec Table 6-14, p. 6-32). Established.
  The diagnostic's sizing routine reads its low word at 0xa00f02f0. Bit 8 of that word picks 128 MB or 32 MB.
- `0x14000228` (`0x228`): Bank 4 control (spec Table 6-14, p. 6-32). Established.
  A word read at 0xa00f0338 in the diagnostic's sizing routine. The value's bit 8 selects the size.
- `0x14000230` (`0x230`): Bank 5 control (spec Table 6-14, p. 6-32). Established.
  The diagnostic loads its low word at 0xa00f0380, and the bank's size follows from that word's bit 8.
- `0x14000238` (`0x238`): Bank 6 control (spec Table 6-14, p. 6-32). Established.
  The low word is read at 0xa00f03c8. Bit 8 gives 128 MB or 32 MB.
- `0x14000240` (`0x240`): Bank 7 control (spec Table 6-14, p. 6-32). Established.
  The diagnostic's sizing routine reads the word at 0xa00f0410, and the bank's own bit 8 sets its size.
- `0x14000248` (`0x248`): Refresh Counter (references/documents/specs/crime-1.5-specification-rev0.3.pdf, Table 6-15, p. 6-32). Established from the specification for the name, access and field: bits 10:0 hold the refresh count value, read and write, reset value given as "count value" and not printed; the published IRIX header gives the same 11-bit mask. No scanned image reaches it, so the code's use of the count is unknown.
- `0x14000250` (`0x250`): Memory Error Status (spec Table 6-16, pp. 6-32 to 6-33). Established.
  Read and written at eight bytes. Touched by `VEC_dbe`, `VEC_ibe`, `dobuserre`, the probes, `ecc_handler`, the scrub routine at 0xff50, `mlreset` and the monitor.
  `ecc_handler` reads it at 0xda04 and tests the hard-error CPU-access bit (0x240000). `mlreset` stores 0 to it at 0x8768.
  The scrub routine at 0xff50 stores 0 after it scrubs the faulting line. The decode routine at 0x105c4 prints the status bits.
- `0x14000258` (`0x258`): Memory Error Address (spec Table 6-17, p. 6-34). Established.
  Read only. Touched by `VEC_dbe`, `VEC_ibe`, `ecc_handler`, the save routine at 0xff08 and the monitor.
  `ecc_handler` reads it at 0xda24, `VEC_dbe` at 0x1c308 and `VEC_ibe` at 0x20e0c. The value is saved raw to `crm_mem_error_addr` and printed as read.
- `0x14000260` (`0x260`): ECC Syndrome Bits (spec Table 6-18, p. 6-34). Established.
  Four bytes, one per 64-bit slice of the 256-bit memory word (bits 7:0 the lowest slice, 31:24 the highest), read only, reset 0. The syndrome is captured when an ECC error is latched, and is zero for a read that switched checking off. IRIX decodes the first non-zero byte of a correctable error with the R4000 ECC code, the one the specification points to: a one-bit syndrome is a check-bit error, and a multi-bit syndrome that matches a table entry names a single data bit in that slice (established; the code's own table is in the R4000 manual and is not reproduced here). Values after a double-bit error are not described. Touched by `dobuserre`, the save routine at 0xff08 and the monitor.
  `dobuserre` reads it at 0x10290 and the save routine reads it at 0xff3c. The value is saved to `crm_mem_error_ecc_syn`.
- `0x14000268` (`0x268`): ECC Generated Check Bits (spec Table 6-19, p. 6-34). Established.
  Same byte-per-slice layout as `0x260`, read only, reset 0: the check bits the controller generated for the failing word. Read by `dobuserre` at 0x10288 and by the save routine at 0xff34. The copy goes to `crm_mem_error_ecc_chk`.
  The monitor prints it as well.
- `0x14000270` (`0x270`): ECC Replacement Check Bits (spec Table 6-20, p. 6-35). Established (the specification defines it and the public IRIX header and its debug-only `set_ecc` use it as the check bits to inject; see Against the published specification); only the monitor's label pairing below is inferred.
  Written and read. Touched by the PROM and the monitor. Bits 7:0 hold one check byte, which the controller copies four times to make the 32 check bits of the 256-bit word (Table 6-20).
  The PROM's sloader stores an argument register to it at 0xbfc00208. A monitor routine at 0xa0010538 reads it and prints it as "MEM Ecc Repl". The pairing of the register with that label rests on the monitor's print order.
- `0x14004048` (`0x4048`): CPU/VICE Error Status, the CRIME 1.5 location (references/documents/specs/crime-1.5-specification-rev0.3.pdf, location in Table 5-7, p. 5-25, fields in Table 5-17, p. 5-32). Established from the specification for the layout: bits 8:3 hold address bits 39:34 of a CPU PIO error, bit 2 is the CPU illegal-address flag, bits 1 and 0 are the two write-parity flags, which the specification says are no longer supported. The bits are set by hardware and cleared by software. No scanned image reaches the register, and whether a fitted part implements this offset at all is unknown (see CPU error status location below).

`crm_cpu_error_stat`, `crm_cpu_error_addr`, `crm_vice_error_addr`, `crm_mem_error_stat`, `crm_mem_error_addr`,
`crm_mem_error_ecc_syn` and `crm_mem_error_ecc_chk` are the kernel's own global symbols; they tie `0x48`, `0x40`,
`0x58`, `0x250`, `0x258`, `0x260` and `0x268` to their roles. The monitor's strings "Crime CPU Error Addr", "CPU Error
Stat", "VICE Error Addr", "MEM Error Stat", "MEM Error Addr", "MEM Ecc Syn", "MEM Ecc Chk" and "MEM Ecc Repl" follow the
order of its eight saved loads (`0x40`, `0x48`, `0x58`, `0x250`, `0x258`, `0x260`, `0x268`, `0x270`); only the last
pairing, `0x270` with "Repl", rests on that order alone, hence inferred; the register's role itself is established by the specification and the header.

### CPU interface control (`0x8`)

Field layout (established, specification Table 5-9, printed pages 5-26 and 5-27; the other bullets say what the code does with them):

| Bits | Field | Access | Reset |
|---|---|---|---|
| 13 | R5000 SysADC check control (not used in CRIME 1.5) | read/write | 0 |
| 12 | CRIME SysADC check control (not used in CRIME 1.5) | read/write | 0 |
| 11 | cold reset, set by software or the watchdog and cleared by hardware | read/write | 0 |
| 10 | soft reset (not used in CRIME 1.5) | read/write | 0 |
| 9 | watchdog enable | read/write | 0 |
| 8 | endianness, 1 for big | read only | none |
| 7:5 | JUICE: coherent loads above 8 MB (001) to 32 MB (111), in 4 MB steps, are ignored; 000 ignores all coherent loads | read/write | 001 |
| 4:0 | reserved | read only | 0 |

- Written bits (established): `mlreset` reads the register, then writes it. For a processor whose implementation field
  (`PRId` bits 15:8) is below 0x23 it clears bits 13, 12 and 9 (mask `0x3200`); otherwise it clears bit 9 and sets bits
  13:12 (`0x3000`). The PROM's reset code reads bits 13:12 and compares them with `0x3000`. The specification lists bit
  13 as the "R5000 SysADC check control" and bit 12 as the "CRIME SysADC check control", both marked not used in
  CRIME 1.5, and bit 9 as the watchdog enable. No census site sets bit 9, so these images never enable the watchdog.
- Reset (established): `crm_softreset` stores `0x400` and `crm_hardreset` stores `0x800`, each followed by a loop that
  never returns; the PROM, the monitor and the diagnostic carry the same pair. The specification names bit 10 "soft
  reset" (not used in 1.5) and bit 11 "cold reset".
- The PROM clears bit 0 (read, AND with -2, write) in two routines (`0xbfc05c34`, `0xbfc06214`). The specification marks
  bits 4:0 reserved. Both routines print "ECC off" straight after the store (the routine at `0xbfc05c34` is the memory-sizing step of the first power-on test stage and the one at `0xbfc06214` its bootstrap-copy step), so the PROM treats bit 0 as an ECC disable (established, PROM strings read at the print calls). Whether the chip gives bit 0 that meaning is **unknown**: the specification marks it reserved, and no shipped kernel code sets or clears it; a read of the ECC-related state with bit 0 set and clear on a part would settle it.
- Reads of `0x8` and `0x200` serve as write-buffer drains (`flushbus`, the probes, the monitor's `wbflush`, the
  diagnostic's drain routine). The code is established; that a read from CRIME waits for the stores ahead of it is
  inferred.

### Timer (`0x38`)

Established: the PROM's microsecond delay stores 0 then polls the low 32 bits (sign-extended) until they exceed `66 * n`;
`_cpuclkper100ticks` stores 0 and waits for 23496 ticks while counting the processor's own cycle counter;
`delay_calibrate` multiplies a tick difference by 15 and divides by 100000; `absolute_rtc_current_time` returns the low 32
bits. So the counter is writable and 32 bits of it are used; the PROM's 66 ticks per microsecond puts it near 66.7 MHz
(the public Linux driver's tick is 15 ns). All 34 timer sites in the kernel, PROM, monitor and diagnostic are doubleword accesses at `0x38` (23 loads, 11 stores); none is a word load at `0x3c`. The PROM's start-up wait at `0xbfc0098c` adds a constant to the doubleword and compares with a 64-bit subtract, which works whether or not the counter is wider than 32 bits. The specification gives the value as bits 31:0 (Table 5-15), so nothing established defines a wider count. IRIX's `query_cyclecntr` (`kernel.o`, `0x1180c`) hands callers `0xb400003c` as the address of the counter's low word with a resolution of 15000, established that a four-byte read there works; no scanned image loads it itself, and whether the chip honours it is the unknown word-width question below.

### Interrupt registers (`0x10` to `0x28`)

- Structure (established, specification section 5.7 and Table 5-5, printed pages 5-18 to 5-23): interrupt status (`0x10`) is the
  read-only OR of the hardware (`0x28`) and software (`0x20`) registers, and each bit ANDed with its enable bit (`0x18`) joins the
  others of its group on one processor line: IP2 takes bits 31, 27:22 and 5:3; IP3 bits 19:8 and 2:0; IP4 bit 28; IP5 bits 29 and 6;
  IP6 bits 30, 21, 20 and 7. The edge causes (30, 24:22 and 19:16) stay latched in the hardware register until software writes 0 to
  the bit; level causes follow their source.
- Dispatch (`intr`, `0xa578`): reads `0x10`, ANDs it with the enable mask the interrupted context saved in its exception
  frame, finds the vector. The `spl*` routines rewrite `0x18` on every priority change from a table indexed by level;
  `crime_intr_enable` and `crime_intr_disable` set and clear one bit in the level-0 entry of that table only (see their routine entries), so the hardware mask changes on the next priority change.
- `mlreset` stores 0 to `0x18` and `0x10`, then registers vectors with `setcrimevector(bit, level, handler, ...)`: bit 28
  level 1 (`synthclock`), bit 29 level 2 (`synthackkgclock`), bits 21 and 20 level 3, both with `buserror_intr`.
  Inferred: the level argument is the R10000 interrupt number minus 3. All four registrations agree with the
  specification's Table 5-5 under that rule (bit 28 to IP4, 29 to IP5, 20 and 21 to IP6); `setcrimevector` accepts 0 to 5.
- Software interrupt (`0x20`): `synthclock` clears bit 28 (AND `0xefffffff`). `synthackkgclock` clears bit 29 (AND `0xdfffffff`); `intr` reads the register and stores it back with bit 28 or 29 set
  from the pending-clock counters `cause_ip5_count` and `cause_ip6_count`. Established. `intr` returns 0 or 1.
- Hardware interrupt (`0x28`): the graphics object's `crime_init` reads it, ANDs `0xfff0ffff` and stores it back,
  clearing the four GBE interrupt bits 19:16 (the specification says a GBE interrupt is cleared by writing 0 to its bit).
  The probes test bits 21, 20 and 7 (below).
- Writable bits (established, specification Table 5-13, printed pages 5-29 and 5-30, and section 5.7.2, printed page 5-21): the hardware register's read/write bits are 30, 29:28, 24:22 and 19:16, every other bit is read-only, and bit 31 is a registered copy of the 100 MHz VICE interrupt pin. The software interrupt register (Table 5-12, printed page 5-29) is read/write in bits 31:30, 29:28 and 24:0, and the enable register (Table 5-11) in all 32 bits; every reset value is 0. The scanned code writes this register only to clear bits 19:16 and, in the PROM, with 0. QEMU's legacy profile latches bit 31 where the specification latches bit 30 (a model difference; the specification's side looks right, and no scanned code depends on it).
- Cross-references to the graphics side: `crimeFifoFullHandler` reads `0x10` and tests bit 26 (rendering engine FIFO full,
  level sensitive). `0x8168` is the body that follows the 8-byte `add_ioboard` symbol in IP32's `kernel.o` (the symbol at `0x8160`
  is a bare return; objdump labels the body `add_ioboard+0x8`, past the recorded size). It writes two registers in the VICE window
  (`0xb700e014`, `0xb70001bc`), then tests bit 31 (VICE interrupt).

## Error registers

Rating: established. What the shipped IRIX 6.5.30 code does is read from binaries, which shows what software expects of the chip; a hardware fact is established only where a specification page or the public IRIX header is cited.

### CPU error status (`0x48`) and address (`0x40`)

The kernel handles two layouts, chosen by `get_crimerev` (zero or not). Its symbol names for the two printing routines are
the reverse of the obvious reading: `print_buserr_rev1` (`0x102ec`) prints the three-bit layout, used when `get_crimerev`
is non-zero; `print_buserr_rev0` (`0x103fc`) prints the ten-bit layout, used when it is 0. Established, from both routines
read in full and their message strings.

**Three-bit layout** (revision non-zero), printed as `CPU Error/Addr 0x<stat & 5><...>: 0x<addr>` and `VICE Error/Addr`:

| bit | meaning in the kernel's strings | Grade |
|---:|---|---|
| 2 | CPU "Invalid address" | established |
| 1 | VICE "Write parity error" | established |
| 0 | CPU "Write parity error" | established |

The routine tests `stat & 5` for the CPU line and `stat & 2` for the VICE line; bits 8:3 are never tested (the
specification adds address bits 39:34 there, "if it can be implemented"). The address is printed as read, not shifted left
by two.

**Ten-bit layout** (revision 0): CPU group, tested mask `0x217`: bit 9 "Invalid read address", bit 4 "Illegal instruction",
bit 3 "SysAD parity error", bit 2 "SysCMD parity error", bit 1 "Invalid write address", bit 0 "Invalid register address".
VICE group, mask `0x1e0`: bit 8 "Illegal instruction", bit 7 "SysAD parity error", bit 6 "SysCMD parity error", bit 5
"Invalid address". Bit 3 is tested for its string but is not in the `0x217` "anything to report" mask, so with the kernel
debug flag (`kdebug`) zero a lone SysAD parity bit prints nothing. `mlreset` stores `0x3ff` into `0x50` for revision 0,
the ten bits of this layout (inferred from the value; the register's role is the public driver's name only).

What the kernel does after decoding (`dobuserr` `0x102b0` and the routine at `0x10754`, read as far as the status bits): a
CPU-group error in user mode (mode argument 2) prints "Process %d [%s] sent SIGBUS due to Bus Error"; any other mode
prints "IRIX Killed due to Bus Error at PC". A VICE-group error is passed to `vice_err`. The status is cleared by storing 0
to `0x48` and `0x250` in `VEC_dbe`, `VEC_ibe`, the save routine at `0xff08` and the probes (sequences below).

### Memory error status (`0x250`), address (`0x258`), ECC registers

Decode routine at `kernel.o` `0x105c4` (read in full), printed as `MEMORY Error/Addr 0x<stat><<kind> during <access>>`:

**Grade of the table.** Established: which status bit selects which printed string, and the mask arithmetic (the decode routine read in full). Inferred: that each string names the hardware condition that sets its bit, as for every kernel-string table here. The specification text quoted in the rows is a published source.

| bits | meaning in the kernel's strings | Grade |
|---|---|---|
| 27, 26, 25 | invalid memory address on R/M/W, on write, on read (mask `0x0e000000`; exactly one tested at a time) | established |
| 22 | multiple ECC errors, "on R/M/W" if bit 24 is set, otherwise "on read" | established |
| 21 | hard ECC error, same bit-24 rule | established |
| 20 | soft ECC error, same bit-24 rule | established |
| 24 | R/M/W flag for 22, 21 and 20 (specification: "ECC read error during a read-modify-write") | established (the specification gives the same bit meaning) |
| 18, 17, 16, 15, 7 | access source: CPU, VICE, GBE, RE, MACE (the single bit under mask `0x78080`; none or several prints "UNKNOWN ACCESS TYPE") | established |
| 23 | ECC read error; the kernel never tests it | established by the specification (Table 6-16, printed page 6-33) only |
| 19 | reserved, read/write, reset 0 | established by the specification only |
| 14:8, 6:0 | rendering engine source id and MACE source id, qualifying bits 15 and 7; the kernel never reads them | established by the specification only |

The specification does not define a hard or a soft ECC error. Reading a soft error as a corrected single-bit error and a hard error as an uncorrected one fits its ECC text (inferred; an emulator that never injects ECC errors does not need the distinction).

`ecc_handler` (`0xd894`, the R10000 cache-error exception path) reads `0x48`, `0x250`, `0x40` and `0x258`, tests
`0x250 & 0x240000` (hard error with CPU access), `0x48 & 5 == 5` and, for the ten-bit layout, `0x48 & 0x201 == 0x201`, and in
each case stores 0 to the status register. `ecc_error_correction` (`0xff50`) stores 0 to `0x250` after scrubbing the
faulting line through `scrub_memory`. The code is established; the intent of each combination is inferred.

### Probe sequence (how the kernel learns that an uncached access failed)

`badaddr`, `badaddr_val`, `wbadaddr`, `wbadaddr_val` and `earlybadaddr` (`0x14270` to `0x14a0c`) were read in full. They
share one shape:

1. store 0 to `0x48`, then 0 to `0x250`; read `0x250` and `0x48` back (drain).
2. store 0 to the MACE PCI error flags at `0xbf080004`; read them back.
3. perform the access: a read by width (`lb`, `lh`, `lw`, `ld`) or a store of 0 by width.
4. read `0x8` to drain (the write probes read it twice and then read physical address 0 through the uncached window).
5. read `0x28` and AND with `0x00300080` (bits 21, 20 and 7). If non-zero, call `baerror`, which repeats steps 1 and 2
   and returns failure.

So IRIX decides that a failed uncached read or write happened from the hardware interrupt register, not from an
exception, and groups memory error (21), CPU interface error (20) and MACE PCI error (7).

### Bus error exception path

`VEC_dbe` (`0x1c2d4`) and `VEC_ibe` (`0x20dc0`) run the same sequence: load `0x48`, `0x40`, `0x250`, `0x258` and `0x58` into
the `crm_*` globals; store 0 to `0x250` then `0x48`; read `0x48` and `0x250` back; clear the MACE PCI error flags at
`0xbf080004`; jump to the common trap code. `dobuserr` calls the save routine at `0xff08`, which reads those five plus
`0x268` and `0x260`, then stores 0 to `0x48` and `0x250`.

## Access sequences

Rating: established. What the shipped IRIX 6.5.30 code does is read from binaries, which shows what software expects of the chip; a hardware fact is established only where a specification page or the public IRIX header is cited.

- Cold start (PROM): store 0 to `0x200`, `0x18`, `0x20`, `0x28` and `0x50` in turn (`0xbfc08390` to `0xbfc083bc`). The
  sloader's first routine stores an argument register to `0x270` and 0 to `0x200`.
- `mlreset`: read `0x8`; store 0 to `0x48` and `0x250`; call `get_crimerev`; if it is 0 store `0x3ff` to `0x50`; write `0x8` as
  above; store 0 to `0x18` then `0x10`; call `flushbus`; register the vectors; store 0 to `0x30`; clear the MACE PCI error flags.
- ECC: `ecc_enable` stores 1 to `0x200` only when the memory has been initialised and checking is enabled
  (`ecc_meminited`, `ecc_checking_enabled`); `ecc_disable` stores 0. Bit 1 (replacement select) is not written by any
  scanned image.
- Memory sizing: `cpu_get_memsize` (monitor) loads bank 0 control and counts 128 MB (`0x8000000`) if bit 8 is set, 32 MB
  otherwise; for banks 1 to 7 it skips a bank whose register equals bank 0's, else adds 128 MB or 32 MB by that bank's own
  bit 8. The diagnostic's sizing routine reads the banks as word pairs and applies the same rule. The PROM's sizing
  (`0xbfc05c28` on) clears bit 0 of `0x8`, stores `((candidate >> 25) & 0x1f) | 0x100` into the bank control registers
  (indexed), writes patterns at four addresses of the candidate range (base, `+0x1fffff8`, `+0x2000000`, `+0x7fffff8`) and
  reads them back to choose 32 MB or 128 MB per bank (its strings: "bank%d = 0x%lx (32M)" and "(128M)").

## Against the published specification

The comparison covers every register the census reached: 24 of 26 rows are in the map; `0x50` and `0x58` are not. Page
numbers are printed pages of the CRIME 1.5 Specification, revision 0.3.

**Agreements (read in the code first):**

- Identification (p. 5-26): ID 7:4, revision 3:0; the code takes the low nibble and compares the low word with 0xa0 and
  0xa1, which the specification gives for Petty Crime (ID 0xa, revision 0) and CRIME 1.1 (ID 0xa, revision 1).
- CPU interface control (pp. 5-26 to 5-27): bits 13:12 SysADC controls, 11 cold reset, 10 soft reset, 9 watchdog enable.
  The values the code stores (`0x3000`, `0x400`, `0x800`, bit 9 cleared) are those bits.
- Interrupt bit assignment (Table 5-5, pp. 5-18 to 5-20): bits 28 and 29 software interrupts and their IP levels, bit 20
  CPU interface error and bit 21 memory error, both at IP6, bit 31 VICE, bit 26 RE FIFO full (level), bits 19:16 GBE (edge).
- CPU error status (p. 5-32): bit 2 CPU illegal address, bit 1 VICE write parity, bit 0 CPU write parity: exactly the
  kernel's three-bit layout. The address register (p. 5-32) is treated by the kernel as an opaque doubleword.
- Memory error status (pp. 6-32 to 6-33): bits 27, 26, 25 invalid address (RMW, write, read), 24 ECC read error during
  RMW, 23 ECC read error, 22 multiple hard errors, 21 hard error, 20 soft error, 18 CPU, 17 VICE, 16 GBE, 15 RE, 7 MACE:
  the kernel's decode matches every bit it uses. Bank control (p. 6-32): bit 8 SDRAM size, 7:5 reserved (read only, reset 0), 4:0 compare bits (reset to the bank number), as the sizing
  routines use them. Memory controller control (p. 6-30): bit 0 ECC enable.
- Timer (p. 5-31): 31:0 value; the specification's 66.7 MHz is consistent with the PROM's 66 ticks per microsecond.

**Conflicts and differences:**

- **CPU error status location.** The specification puts the CRIME 1.5 register at `0x4048` and says CRIME 1.1 has it at
  `0x48` (p. 5-25). Every IP32 routine reads and clears `0x48`; none touches `0x4048`. Whether a CRIME 1.5 aliases `0x48`
  is **unknown**; a read of `0x48` and `0x4048` after a forced illegal address on a 1.5 part, or the CRIME 1.1 specification, would settle it.
- **Identification upper word.** The kernel uses bits 63:32 as part of the revision; the specification defines only 7:0.
  Unknown (open entry).
- **Ten-bit status layout.** The specification documents bits 2:0 and, as 8:3, address bits 39:34. The kernel's
  revision-0 layout, bits 9 and 4:0 for the CPU and 8:5 for VICE, is not in the specification.
- **Interrupt bits 20 and 21 in the prose.** Section 5.7.2.2 (p. 5-21) says bit 21 is the CPU transaction error and
  section 5.7.2.3 (p. 5-22) says bit 20 is the memory ECC error; Table 5-5, Table 5-10 and the kernel's decode say 20 is
  CPU and 21 is memory, as do the public drivers. The kernel gives both bits one handler, so it cannot decide.
- **Registers `0x50` and `0x58`.** In neither the map nor any table. The kernel reads `0x58` and calls it the VICE error
  address. `0x50` is stored to by `mlreset` and the PROM; the public NetBSD driver names it CPU error enable.
- **Interrupt status written.** `mlreset` stores 0 to the interrupt status register, which the specification lists as
  read-only, straight after storing 0 to the interrupt enable. The census's disagreement check compares offsets and widths only,
  so it reports none; this one was found by reading. Effect unknown: the code reads nothing back, and the published IRIX
  source gives no reason for the store. Would be settled by reading `0x10` with an interrupt pending before and after such a store on a
  part (owner approval), or by the CRIME 1.1 specification.
- **Access width.** The specification says doubleword access only; the diagnostic and PROM routines read the
  identification word and the bank controls with 32-bit loads. Unknown whether the chip honours that.
- **Not confirmed by the shipped code, read in the public IRIX 6.5.7m source** (the CRIME header, the IP32 kernel error-handling code
  and the IP32 kernel initialisation code; established for that release, inferred for the shipped builds): memory control bit 1 is `USE_ECC_REPL`. The debug-only
  `set_ecc` writes the check bits to `0x270`, sets the bit in `0x200`, performs one doubleword store with interrupts off and clears the bit again, so the
  next store to memory carries those check bits instead of computed ones: the register holds a check-bit value to inject (32-bit mask). The
  watchdog enable (control bit 9, `DOG_ENA`) is cleared by `mlreset` in the normal build and set only in a build option named for another board
  (`USE_McGriff`); `mlreset` stores 0 to `0x30` to clear the timer. The header names bits 14:0 the timer value (`0x7fff`), bit 16 a power-on-reset flag and bit
  19 a warm-reset flag, with a 21-bit mask. `0x58` is the VICE error address (30-bit mask), read when the error state is saved. The refresh
  counter (`0x248`) has an 11-bit mask in the header and no user anywhere in that source: no shipped or published software depends on it. The JUICE
  field stays open: the header and Linux give control bits 3:0 and 7:4 as queue marks, the specification gives 7:5 as JUICE. Still not confirmed by any code:
  second-error behaviour.

## Against the public drivers (reported after the reading above)

- Linux `arch/mips/include/asm/ip32/crime.h` and `sgi-ip32/crime.c` (v6.12): same offsets; ID low nibble `0x0f`, ID bits
  `0xf0`, revisions `0x00`, `0x11`, `0x13`, `0x14` (the values `get_crimerev` returns); CPU error status mask `0x7` with
  bit 2 illegal address, 1 VICE write parity, 0 CPU write parity; memory error bit names equal the kernel's;
  `CRIME_NS_PER_TICK` 15 and `CRIME_MASTER_FREQ` 66666500 match the timer. The handlers print status and address and clear
  the status by storing 0; the CPU error handler shifts the address left by two. Disagreement: Linux defines control bits
  3:0 and 7:4 as queue marks and bit 8 as endianness, while the specification gives 7:5 as the JUICE field and 4:0 as
  reserved. The kernel code here touches none of these.
- NetBSD `sys/arch/sgimips/dev/crimereg.h` and `crime.c`: names `0x50` CPU error enable and `0x58` VICE error address,
  matching what the kernel does. Its bank control macros put bank 1 at `0x218`, bank 2 at `0x210` and so on in swapped
  pairs, and bank 7 at `0x248`, which is the refresh counter; the shipped sizing code and the specification both read the
  eight banks in order from `0x208`. NetBSD's timer mask is 48 bits against the specification's 32.

## Reset expectations

Source for the values: CRIME 1.5 Specification, revision 0.3 (6/2/97), the Reset Value column of each register table:
Table 5-8 (ID-Revision) and Table 5-9 (CPU Interface Control), printed pages 5-26 and 5-27; Tables 5-11 to 5-13
(interrupt enable, software and hardware interrupt), printed pages 5-29 and 5-30; Tables 5-14 and 5-15 (watchdog and
timer), printed pages 5-30 and 5-31; Tables 6-13 to 6-20 (memory control, bank control, refresh, memory error
status, address, ECC syndrome and check bits, replacement), printed pages 6-30 to 6-35, and Tables 5-16 and 5-17 (CPU error
address and status), printed page 5-32. Established as a published draft's statement of the reset state, not as
a measurement of a part. The per-register table with the same values is in
[the crime repository's registers page](https://github.com/jamesbraid/crime/blob/main/devices/crime/registers.md).

- ID-Revision: ID value 0xB and revision 1 (so 0xb1) for CRIME 1.5; the note on the same page gives 0xa0 and 0xa1 for Petty
  Crime and CRIME 1.1, the values the shipped code compares against.
- CPU interface control: all bits 0 except the JUICE field, bits 7:5, which reset to 001 (so `0x20`); bit 8 (endianness) is
  read-only with reset "NA", set by the processor's mode stream, and bits 4:0 are reserved and read as zero.
- Interrupt enable, software interrupt, hardware interrupt, watchdog and timer: all fields 0. Memory control (`0x200`): both
  defined bits 0, so ECC checking is off after reset. Memory error status and its source fields, memory error address, ECC syndrome and check bits, CPU error address and CPU/VICE error status bits 2:0: all 0 (address bits 8:3 of the error status print `XX`). ECC replacement (`0x270`): 0.
- Bank control registers: bank `n` resets to `n` in bits 4:0 (bank 0 to 0 through bank 7 to 7) and 0 in bit 8 (16 Mbit parts).
- Unknown: the refresh counter's reset (Table 6-15 prints only "count value"), the error-status address bits 8:3 (`XX`), and
  the reset of `0x50` and `0x58`, which the tables read do not give. The 0 for the CPU error status is the 1.5 register's (at `0x4048`); for the CRIME 1.1 location `0x48` it is inferred. Would be settled by a later revision of the
  specification or a read on a part before the PROM runs, which needs the owner's approval; no shipped software depends on them.
- Established: no scanned routine reads a register before writing it except `0x8` (`mlreset` and the PROM
  read-modify-write it), so the code neither confirms nor contradicts the table. It agrees in intent: the PROM stores 0 to
  `0x200`, `0x18`, `0x20`, `0x28` and `0x50`, and `mlreset` stores 0 to `0x18`, `0x10`, `0x30`, `0x48` and `0x250`.

## Write-error questions

What sets each error bit, what is latched on a failed or timed-out uncached access, and which vectors fire. Graded
entries: "established" lines are read from the files above or cited from a specification page; each ends with what is
not known.

1. **What sets CPU error status bit 2 and which addresses count?** Established: bit 2 is the "Invalid address" of the
   three-bit layout; the kernel prints it and, in user mode, raises SIGBUS, otherwise "IRIX Killed due to Bus Error".
   Established by the specification: the CPU error address "is recorded in the event of SysAD Parity Error, Invalid
   Address" (p. 5-32), bus errors are generated "for all cache reads not to memory address space" (p. 9-5), and uncached
   accelerated writes are not supported to I/O (p. 9-5). Inferred: a CPU access to a physical address nothing in Table 3-1
   decodes (p. 3-4) sets it. Unknown: which reserved ranges count, whether read and write differ in the three-bit layout
   (the ten-bit layout has separate bits 9 and 1), and whether a wrong-width access is an illegal address. The kernel
   never causes the error on purpose; its probes accept any of bits 21, 20 and 7.
2. **What is latched on a failed uncached write or read?** Established: the exception paths and the save routine read the
   CPU error address (`0x40`), status (`0x48`), VICE address (`0x58`) and the memory error pair, and print the address
   raw. Established by the specification: the address register holds address bits 33:2 and the address of the error
   (p. 5-32); the memory error address holds a 30-bit address (p. 6-34). Established by the specification for memory errors (section 6.2.5, printed pages 6-25 and 6-26): the first hard error latches the status and address and a second only sets the multiple-error bit. Unknown: the same for CPU errors (no
   code reads that case and the CPU error text is silent), whether status bits 8:3 are implemented, and what `0x58` holds after a CPU error. A test on a 1.5 part: store to an address no table decodes, then read `0x40`, `0x4048`, `0x48` and `0x58`, and repeat with a second bad address before clearing.
3. **How does the kernel learn that an uncached store failed?** Established: the five-step probe above (drain, read the
   hardware interrupt register, test bits 21, 20 and 7); it never reads the status register to tell a write from a read.
   Unknown: whether the same failed store also takes a bus error exception on an R10000, and whether an uncached read of
   an undecoded address returns data or only sets the bits (the probe does not look at the value).
4. **Which interrupts fire?** Established: the kernel registers `buserror_intr` for CRIME interrupt bits 21 and 20. A
   handler for the MACE PCI error exists (`pci_error_intr`, `0x10b48`): it reads the MACE flags at `0xbf080004`, panics
   ("catastrophic error on PCI bus") for any of flag bits `0x3d000000` and otherwise clears them. No object read registers
   it, so which CRIME bit it is attached to is not read (the specification's Table 5-5 gives bit 7, "MACE PCI Error
   Conditions", IP6). `crmerr_intr` (`0x9f54`) only prints "CRIME/VICE error" and is likewise unregistered in the objects
   read. Inferred: bits 20 and 21 reach processor interrupt 6 (level argument 3 plus the specification's table). Unknown:
   the order between the exception and the interrupt for one failure, and whether the interrupt asserts with its enable
   bit clear (the probes read the unmasked hardware register; the enable register at `0x18` gates delivery per Table 5-11).
5. **Timed-out accesses.** Established (absence in the scanned code) and the specification: nothing in the scanned code or the specification gives CRIME a bus time-out other
   than the watchdog (`0x30`, pp. 5-30 to 5-31). A MACE-side failure appears as bit 7 and the MACE flags. Unknown: whether
   any CPU access to MACE space can time out inside CRIME. Route: the MACE chip page (not read here).
6. **Memory addresses.** Established by the specification (section 6.2.5, printed page 6-25, Table 6-16): a memory address error is a request address that matches no bank control register, and it sets status bits 25, 26 or 27 (read, write, R/M/W) with the source bit and the address; the kernel decode above reads the same bits. The invalid range is therefore the addresses outside every bank's compare window (Table 6-14), holes and the area above the populated total included. Unknown: whether a CPU uncached store to such an address is posted and reported only through these bits. The PROM's sizing
   probes unpopulated ranges without reading `0x250` in the routines read, so it does not show it.
7. **Second errors and clears.** Established by the specification (Tables 5-17 and 6-16, printed pages 5-32 and 6-32): the status bits are set by hardware and cleared by software; the kernel and both public
   drivers store 0 to clear. Unknown: whether a store of 1 does anything, and what a new error between
   the read and the clear does.

Every Unknown in the questions above would be settled by a read or store test on a CRIME 1.5 part (the owner's approval is required), by a later revision of the specification, or by the CRIME 1.1 specification for the 1.1 cases; no shipped software depends on them.

## Byte order

- Established (CRIME 1.5 Specification, Table 5-9, printed page 5-27): control bit 8 reports the system's endianness (1 is
  big-endian), is read-only and has no reset value. The processor takes its byte order from its mode stream, which CRIME
  clocks out of a serial ROM on the CPU module at reset; the full account, with the R5000 variants and what firmware can
  and cannot change, is in [the crime repository](https://github.com/jamesbraid/crime/blob/main/devices/crime/README.md#where-the-cpu-modules-mode-bits-and-byte-order-come-from).
- Established: every IRIX access to the block is a doubleword, and the 32-bit reads of the identification
  word and bank controls take the low word at `+4`, which is the big-endian low half ([Addresses and widths](#addresses-and-widths)).
  The shipped O2 kernels run big-endian only.
- Unknown: whether a CRIME 1.5 honours a 32-bit access to a register (the specification says doubleword only); would be settled by a word-width read of a register on a CRIME 1.5 part, which needs the owner's approval; see
  [Against the published specification](#against-the-published-specification). Little-endian processor operation is
  covered in the crime repository's memory page, section "CPU access widths and a little-endian processor".

## DMA, banks and descriptors

CPU address windows CRIME answers (established, specification Table 3-1 and section 3.1.2, printed pages 3-3 and 3-4; the full map with the other ASICs' windows is in [the crime repository](https://github.com/jamesbraid/crime/blob/main/devices/re/memory.md#cpu-address-windows-and-aliases)):

| Physical address | Size | Window |
|---|---|---|
| `0x00000000` | 256 MB | low memory, the alias KSEG0 reaches |
| `0x10000000`, `0x12000000` | 32 MB each | frame buffer and depth buffer, linear access |
| `0x14000000` | 32 MB | CRIME registers |
| `0x20000000` | 512 MB | high memory alias; the table marks the responder with a question mark and the text says it aliases the upper 512 MB of the 1 GB window below (inferred: same memory as offset 512 MB and up of the full window) |
| `0x40000000` | 1 GB | full memory |
| `0x80000000` | 1 GB | memory with ECC checking and correction suppressed; ECC is still generated on writes and a partial write still reads, merges and writes back |

A memory location must be reached through only one of the low alias, the high alias and the full window, or the caches see incoherent copies. The frame and depth buffer windows' mapping onto tiled memory is unknown (no shipped code touches them).

- Established (Specification Table 6-14, printed page 6-32): the memory controller serves eight banks. A bank is selected
  when bits 4:0 of its control register match request address bits 29:25 (16 Mbit parts) or bits 4:2 match bits 29:27
  (64 Mbit parts, bit 8 set). The PROM's sizing loop and the monitor's `cpu_get_memsize` read the same fields
  ([Access sequences](#access-sequences)); the page's inferred reading is that a bank is 32 MB or 128 MB.
- Established (Table 6-16, printed pages 6-32 and 6-33): five masters reach memory through CRIME, and the memory error
  status names which one failed: CPU (bit 18), VICE (17), GBE (16), the rendering engine (15, with a source id in 14:8) and MACE
  (7, with a source id in 6:0). The IRIX decode agrees ([Memory error status](#memory-error-status-0x250-address-0x258-ecc-registers)).
- The descriptor and translation formats each master uses are not CRIME's own: the rendering engine's tile translation tables
  are in [TLB pages](#tlb-pages) and the memory transfer engine in [Memory transfer engine registers](#memory-transfer-engine-registers),
  with the layout of a table entry in [the crime repository](https://github.com/jamesbraid/crime/blob/main/devices/re/memory.md#cpu-address-windows-and-aliases);
  MACE's per-channel descriptor blocks are on [the MACE video page](../mace_video_out/mace-video.md#dma-and-descriptor-formats)
  and the MACE audio and Ethernet pages; the VICE descriptors are on [the VICE page](../vice/README.md).
- Established (Specification section 6.2.3.2 and Tables 6-3 to 6-5, printed pages 6-13 and 6-14): the memory controller has five
  client queues (GBE, VICE, RE, CPU, MACE) and refresh, and an arbiter grants slots, each a run of requests from one client:
  GBE up to 16 memory words with no page crossing, VICE up to 8 words with one page crossing or one read-modify-write,
  RE, CPU and MACE up to 8 words or one read-modify-write, refresh 2 rows. The algorithm gives GBE 1/2 of the slots, MACE 1/4,
  VICE 1/8, RE 1/16, CPU 1/32 and refresh 1/64; a client whose queue grant came first can retire after a higher-priority
  client's. The longest slot is 12 cycles for 8 words, 18 for VICE with a crossing, 20 for GBE and 14 for refresh.
- Unknown: the arbiter's choice of next client inside a round, which the text calls "an arbitration algorithm" and does not print;
  only the slot shares are published. Would be settled by the specification's RTL or a later revision.

## Timing and ordering

- Established (Specification Tables 5-14 and 5-15, printed pages 5-30 and 5-31): the timer counts at about 66.7 MHz (the public Linux driver uses a 15 ns tick). The
  watchdog counter advances once per 64 timer cycles; it raises a flag at 0.5 s and, on CRIME 1.5, a cold reset at 1.0 s with
  no other action at 0.5 s. The watchdog is enabled only by control bit 9, which no scanned image sets.
- Established (IRIX `flushbus`, the probes and the monitor's write-buffer drain): a read of `0x8` or `0x200` after
  stores is used as a barrier, so IRIX assumes a read from CRIME completes after the stores ahead of it. The probe order is in
  [Probe sequence](#probe-sequence-how-the-kernel-learns-that-an-uncached-access-failed).
- Established (Specification section 6.2.5, printed pages 6-25 and 6-26): for memory errors, the first hard error updates both the memory error
  status and address; a second hard error only sets the multiple-error bit (22); the first soft error with no hard error updates both; a
  memory address error with no ECC error updates both. The ECC syndrome is captured with an ECC error. An address error is a request
  address that matches no bank control register.
- Unknown: the cycle count of a processor store to a CRIME register and whether the interrupt registers update in the cycle of the event;
  the specification gives memory-read latency (printed pages 5-11 to 5-13) but not register-write latency. Would be settled by a hardware
  measurement, which needs the owner's approval; no shipped software depends on it.

## Revision differences

- Established (Specification page 5-26, notes to Table 5-8): Petty Crime is ID 0xA revision 0, CRIME 1.1 is ID 0xA revision 1,
  and CRIME 1.5 is ID 0xB revision 1. The kernel's classification of 1.1, 1.3 and 1.4 by the upper identification word is in
  [What identifies the chip](#what-identifies-the-chip).
- Established (Tables 5-9 and 5-14 notes, printed pages 5-26 to 5-31): CRIME 1.5 drops the soft reset (control bit 10), the
  SysADC check controls (bits 13:12) and the warm reset; its watchdog goes to cold reset after one second. The specification
  (printed page 5-25) puts the 1.5 CPU error status at `0x4048`, where 1.1 has `0x48` ([Against the published specification](#against-the-published-specification)).
- Unknown: the 1.2, 1.3 and 1.4 differences beyond what the identification word tells, and whether a 1.5 aliases `0x48`.
  Would be settled by the CRIME 1.1 specification, which is not held, or a read on a part.

## Algorithms

- Established (Specification Table 6-20, printed page 6-35, and the public IRIX 6.5.7m header): the memory controller
  generates and checks ECC over the memory words; memory control bit 1 makes it write the low byte of `0x270` as the check
  bits of the next store instead of computed ones ([Against the published specification](#against-the-published-specification)).
  The code and the syndrome decode are in [the crime repository](https://github.com/jamesbraid/crime/blob/main/devices/re/memory.md#ecc-coding-read-suppression-and-error-latching).
- Established (Table 5-9, printed page 5-27): the JUICE field, control bits 7:5, ignores coherent loads above a memory limit
  that rises in 4 MB steps from 8 MB (001) to 32 MB (111); 000 ignores all coherent loads. The IRIX header disagrees on which bits these are
  ([Against the public drivers](#against-the-public-drivers-reported-after-the-reading-above)).
- Established (Table 5-14 note, printed page 5-31): the watchdog interval is 2^19 timer ticks of 64 cycles.

## Board wiring

- Established (Specification Table 5-5, printed pages 5-18 to 5-20): the sources reach the processor as listed in
  [Interrupt registers](#interrupt-registers-0x10-to-0x28), with the 16 MACE inputs in bits 15:0, GBE in 19:16, memory error at 21,
  CPU interface error at 20, the rendering engine at 22 to 27 and VICE at 31. MACE-routed sources, including the three video
  channels, are listed in [the MACE video page](../mace_video_out/mace-video.md#windows-and-interrupts).
- Established (CRIME 1.5 specification, chapter 8): on an R10000 module CRIME clocks the 64-bit mode word out of a serial ROM
  on the module (`MODE_CLK` out, `MODE_DIN` in). The R5000-family variants, the pin that carries byte order and the unknowns
  are in [the crime repository](https://github.com/jamesbraid/crime/blob/main/devices/crime/README.md#where-the-cpu-modules-mode-bits-and-byte-order-come-from).
- Unknown: the R5000 and RM7000 modules' `BigEndian` and mode-stream wiring. Would be settled by the CPU module schematic or a
  decoded photograph; see [the open entry](../../questions/README.md).

## Rendering engine registers (pixel pipeline, first group)

The CRIME 1.5 Specification, revision 0.3, puts the rendering engine at physical `0x15000000` and splits it into five
4 KB pages: interface buffer, TLB, pixel pipeline, memory transfer engine and status (p. 7-6 and Figure 7-3, p. 7-7). This section
grades the pixel pipeline registers at `+0x2000` that the IP32 kernel's two shadow-loading routines copy to the chip;
the specification pages are cited per register. The texture, memory transfer engine and TLB registers
are graded in later sections; the TLB sections cover two of the seven tables.

How the kernel reaches them, read in full from `crime.a(crime.o)` and `crime.a(crime_debug.o)` (established):

- The first word of the `crimeBoards` array (`crime.o` `.data` bytes 0 to 3) is `0xb5000000`, the uncached address of
  physical `0x15000000`; the second word is `0xb6000000`, the uncached address of the GBE window at `0x16000000`.
  `crime_init` stores the first word at byte 120 of a 560-byte record it allocates (the `lw` at 0x53d4, the `sw` at
  0x53d8). `crimePcxSwap` (address `0x2e54`) loads the word at byte 120 of its first argument into `s0` and passes it as
  the first argument of `crmLoadGlobalsFromShadow` (address `0x3434`, 328 bytes) at 0x2f30 and of
  `crmLoadNonglobalsFromShadow` (address `0x3240`, 500 bytes) at 0x2f3c. The second argument of both is the word at byte
  8 of `crimePcxSwap`'s third argument, the shadow record. Each loader first reads a flag word at shadow +496.
- Each loader copies one shadow word to the register at the same number plus `0x2000`, so shadow +0x20 holds the value
  for offset `0x2020`. A word copy is `lw` and `sw`, a doubleword copy is `ld` and `sd`.
- `crmIsGlobalRegWrite` (`crime_debug.o`, address `0x0`) answers for offsets `0x2000` to `0x21ff` with a byte of a
  128-byte table in `.data` indexed by `(offset >> 2) & 0x3ff`. The byte is 0 for a word of a non-global register and 1
  for a word of a global one. It is 2 for every four-byte position the specification's map leaves empty, except
  `0x2098` and `0x2134`, which hold 0.

### Field layouts the specification leaves open

The specification's text for these is missing, blank or self-contradictory. The register pages in
[the crime repository](https://github.com/jamesbraid/crime/blob/main/devices/re/registers.md) own the answers; in short:

- `Fog.Fs` and `Fog.dfdx` (`0x2178`, `0x2180`): the register map (Table 7-3, p. 7-13) gives 9.12 two's complement; the stepper text (section 7.3.7.9, Table 7-18, p. 7-50) gives 1.20. The shipped library writes the factor times 255 times 4096, truncated, which is the 9.12 reading (established).
- `Antialias.line` (`0x2190`): slope in bits 31:16 and ideal minor coordinate in 15:0, 2.12 in the register map and 2.14 in the register table (p. 7-24); the precision is unresolved, and the library's arithmetic fits 2.14 (inferred). `Antialias.cov` (`0x2194`): two 7-bit coverage values; the library puts the start value in bits 15:8 and the end value in 7:0 (inferred).
- `Blend.constColor` (`0x21a0`): the library packs red in 31:24, green in 23:16, blue in 15:8, alpha in 7:0 (established); the specification draws no layout.
- `Depth.func` (`0x21c0`): func in bits 27:25 (never 0 to always 7, the GL order) and the 24-bit clear depth in 23:0, from what the driver stores (inferred). The specification's field table is empty.
- `Stencil.mode` (`0x21e0`): reference 31:24, comparison mask 23:16, comparison code 14:12, then three operation codes in 11:8, 7:4 and 3:0, from what the library builds (established; engine meaning inferred). The specification calls the section TBD.
- `Texture.format` (`0x2118`): the library writes `10 - log2(size)` into the two 4-bit shift fields (bits 47:44 for s, 43:40 for t; inferred from the library's scaling). The specification names the fields without describing them.
- `MTE.stippleMask` (`0x3010`): the X server builds a word whose pixel 0 is bit 31 and rotates it by the start column masked with 31, 15 or 7 for 8, 16 or 32-bit pixels; the engine is inferred to number bits from the 32-byte block that holds the row's first byte, most significant first (inferred).

### Buffer, clip and draw mode

- `0x15002000` (`0x2000`): `BufMode.src`, the colour buffer and pixel format that pixel transfers read from (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-9 and Table 7-4 p. 7-15). Established.
  Fields `bufType` [12:10], `bufDepth` [9:8], `pixType` [7:4], `pixDepth` [3:2], `doublePix` [1] and `doublePixSel` [0];
  `bufType` picks one of three framebuffer TLBs or two linear TLBs, and `pixType` 15 is YCrCb, which only the source
  register allows. Bits 31:13 are reserved.
  `crmLoadGlobalsFromShadow` stores to it first of all: an `lw` of shadow +0 at 0x3438 and the `sw` at 0x343c, before any
  flag test. Its table byte is 1.
- `0x15002008` (`0x2008`): `BufMode.dst`, the colour buffer and pixel format that drawing and transfers write to (CRIME
  1.5 Specification rev 0.3, Table 7-3 p. 7-9 and Table 7-5 p. 7-16). Established.
  It has the `BufMode.src` fields except that `pixType` 15 is not allowed.
  The global loader's second store is the `sw` at 0x3444 of shadow +8, unconditional like the first. Its table byte is 1.
- `0x15002010` (`0x2010`): `ClipMode`, which of the clip ID test and five screen mask tests are on and whether each
  mask passes the pixels inside or outside it (CRIME 1.5 Specification rev 0.3, Table 7-6 p. 7-17). Established.
  Bit 11 `enCid`, bit 10 `cidMapSel`, bits 9 to 5 `enScrMask0` to `enScrMask4`, bits 4 to 0 `scrMaskMode0` to
  `scrMaskMode4` (1 passes inside the mask).
  Third in the global loader, shadow +0x10 stored at 0x344c. Table byte 1.
- `0x15002018` (`0x2018`): `DrawMode`, the per-stage enable bits of the pixel pipeline: GL against X mode, pixel
  transfer, scissor, stipples, shading, texture, fog, antialiasing, alpha test, blend, dither, logic op, masks, depth
  and stencil (CRIME 1.5 Specification rev 0.3, Table 7-7 p. 7-18). Established.
  Bit 23 `enNoConflict`, bit 22 `enGL`, bit 21 `enPixelXfer`, bit 20 `enScissorTest`, bit 16 `enShade`, bit 15
  `enTexture`, bit 8 `enLogicOp`, bit 7 `enColorMask`, bit 2 `enDepthTest` and bit 0 `enStencilTest` are among the
  bits it defines; bits 31:24 are reserved.
  The fourth store of the global loader, shadow +0x18 at 0x3454. Table byte 1.

### Screen masks, scissor and window offsets

- `0x15002020` (`0x2020`): `ScrMask[0]`, the first framebuffer-space rectangle that `ClipMode` can test pixels against
  (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-9 and Table 7-11 p. 7-20). Established.
  A 64-bit register: `min.x` [63:48], `min.y` [47:32] (both inclusive), `max.x` [31:16], `max.y` [15:0] (both exclusive).
  The global loader moves it as a doubleword, `ld` of shadow +0x20 at 0x3458 and `sd` at 0x345c. Both table bytes (for
  0x2020 and 0x2024) are 1.
- `0x15002028` (`0x2028`): `ScrMask[1]`, the second screen mask, tested when `ClipMode` bit 8 is set (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-9 and Table 7-6 p. 7-17). Established.
  Same 64-bit rectangle layout as `ScrMask[0]`. The map's description repeats "screen mask 0" for every element of the
  array, and the enable bits in `ClipMode` give the numbering.
  Doubleword `ld` at 0x3460, `sd` at 0x3464. Table bytes 1 and 1.
- `0x15002030` (`0x2030`): `ScrMask[2]`, the third screen mask, tested when `ClipMode` bit 7 is set (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-9 and Table 7-6 p. 7-17). Established.
  The rectangle layout is the same as for `ScrMask[0]`; `ClipMode` bit 2 chooses inside or outside.
  The loader's `ld` is at 0x3468 and its `sd` at 0x346c, shadow +0x30. Table bytes 1 and 1.
- `0x15002038` (`0x2038`): `ScrMask[3]`, the fourth screen mask, tested when `ClipMode` bit 6 is set (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-9 and Table 7-6 p. 7-17). Established.
  The same rectangle layout; `ClipMode` bit 1 chooses inside or outside.
  Loaded by the `ld` at 0x3470 from shadow +0x38 and stored by the `sd` at 0x3474. Table bytes 1 and 1.
- `0x15002040` (`0x2040`): `ScrMask[4]`, the fifth and last screen mask, tested when `ClipMode` bit 5 is set (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-9 and Table 7-6 p. 7-17). Established.
  The same rectangle layout; `ClipMode` bit 0 chooses inside or outside.
  The last doubleword pair of that run: `ld` at 0x3478 of shadow +0x40, `sd` at 0x347c. Table bytes 1 and 1.
- `0x15002048` (`0x2048`): `Scissor`, the GL scissor rectangle in window coordinates, applied when `DrawMode` bit 20 is
  set (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-9 and Table 7-10 p. 7-20). Established.
  A 64-bit register with the same layout as a screen mask, `min.x` [63:48] to `max.y` [15:0], but the coordinates are
  window-relative rather than framebuffer-relative.
  Unlike the masks, the global loader reaches it only after the flag word's 0x80 bit has been tested clear: the `ld` is
  at 0x3500 and the `sd` at 0x350c, shadow +0x48. Table bytes 1 and 1.
- `0x15002050` (`0x2050`): `WinOffset.src`, the x and y offset that turns window coordinates into framebuffer
  coordinates for the source side of a transfer (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-9 and Table 7-9
  p. 7-19). Established.
  Bits 31:16 hold `x` and bits 15:0 hold `y`; the description of the `y` field in the specification's table repeats
  "x-coordinate offset", which reads as a typing slip.
  The global loader's `lw` at 0x3480 reads shadow +0x50 and the `sw` is at 0x3484. Table byte 1.
- `0x15002058` (`0x2058`): `WinOffset.dst`, the same window-to-framebuffer offset for the destination side (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-9 and Table 7-9 p. 7-19). Established.
  It holds `x` in bits 31:16 and `y` in bits 15:0.
  Shadow +0x58 is read at 0x3488 and stored at 0x348c, right after the source offset. Table byte 1.

### Primitive and vertices

- `0x15002060` (`0x2060`): `Primitive`, the op-code word that names the geometric primitive the pixel pipeline renders
  next, a non-global write-only register (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-9 and Table 7-8 p. 7-19).
  Established.
  Bits 31:24 `opCode` (0 point, 1 line, 2 triangle, 3 rectangle), bit 18 `lineSkipLastEP`, bits 17:16 `edgeType` (four
  traversal directions), bits 15:0 `lineWidth`, which is half the width in subpixels.
  The first store of `crmLoadNonglobalsFromShadow`, with no condition: `lw` of shadow +0x60 at 0x3244, `sw` at 0x3248.
  Table byte 0.
- `0x15002080` (`0x2080`): `Vertex.GL[0].x`, the x coordinate of the first vertex of a GL primitive, a 13.6 fixed
  point value (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-10). Established.
  The non-global loader writes the six GL vertex words only when the flag word's 0x80 bit is clear: the `beqz` at 0x32bc
  jumps to them then, and with the bit set the loader copies three X vertex words instead and returns. This is the first
  GL word, the `sw` at 0x32e8 of shadow +0x80. Table byte 0.
- `0x15002084` (`0x2084`): `Vertex.GL[0].y`, the y coordinate of the first GL vertex in the same 13.6 fixed point
  format (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-10). Established.
  Stored by the `sw` at 0x32f0 from shadow +0x84, directly after the x word, on the same path as the other GL vertex
  words. Table byte 0.
- `0x15002088` (`0x2088`): `Vertex.GL[1].x`, the x coordinate of the second GL vertex, the end of a line or the
  second corner of a triangle or rectangle (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-10). Established.
  It is a 13.6 fixed point value. The loader's `sw` is at 0x32f8 and its source is shadow +0x88. Table byte 0.
- `0x1500208c` (`0x208c`): `Vertex.GL[1].y`, the matching y coordinate of the second GL vertex (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-10). Established.
  The 13.6 fixed point format again; shadow +0x8c is stored at 0x3300 in the same run. Table byte 0.
- `0x15002090` (`0x2090`): `Vertex.GL[2].x`, the x coordinate of the third vertex, used by triangles (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-10). Established.
  Format 13.6 fixed point. The loader stores shadow +0x90 at 0x330c, just before the flag bits 0x10, 0x08 and 0x20 are
  isolated for the later groups. Table byte 0.
- `0x15002094` (`0x2094`): `Vertex.GL[2].y`, the y coordinate of the third vertex (CRIME 1.5 Specification rev 0.3,
  Table 7-3 p. 7-10). Established.
  13.6 fixed point. It is the last word of the GL vertex run: its `sw` at 0x3324 sits in the delay slot of the `beqz` at
  0x3320, so it executes whether or not that branch is taken, from shadow +0x94. Table byte 0.

### Pixel transfer, stipple and colour

- `0x150020a0` (`0x20a0`): `PixelXfer.src.addr`, the start address of the framebuffer or linear buffer that a pixel
  transfer reads (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-10). Established.
  It is a 32-bit write-only register.
  In `crmLoadNonglobalsFromShadow` it follows `Primitive` unconditionally: `lw` of shadow +0xa0 at 0x324c, `sw` at
  0x3250. Table byte 0.
- `0x150020a8` (`0x20a8`): `PixelXfer.src.xStep`, the step in the source buffer for each pixel along x (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-10). Established.
  The loader reads shadow +0xa8 at 0x3254 and stores it at 0x3258; no flag guards it. Table byte 0.
- `0x150020ac` (`0x20ac`): `PixelXfer.src.yStep`, the step in the source buffer for each row along y (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-10). Established.
  Its `sw` is at 0x3260, from shadow +0xac, on the unconditional part of the loader. Table byte 0.
- `0x150020b0` (`0x20b0`): `PixelXfer.dst.linAddr`, the start address of a linear destination buffer for a pixel
  transfer (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-10). Established.
  Stored at 0x3268 from shadow +0xb0, between the source steps and the stride. Table byte 0.
- `0x150020b4` (`0x20b4`): `PixelXfer.dst.linStride`, the row stride of that linear destination buffer (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-10). Established.
  The last transfer register of the run: shadow +0xb4 is loaded at 0x326c and stored at 0x3274. Table byte 0.
- `0x150020c0` (`0x20c0`): `Stipple.mode`, which pattern word the stipple unit starts at and how long each is held
  (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-10 and Table 7-12 p. 7-21). Established.
  Fields `index` [28:24] (start word, 0 to 31), `maxIndex` [20:16], `repeatCnt` [15:8] and `maxRepeat` [7:0]; the
  specification also reserves bits 23:20, which overlaps `maxIndex`.
  The non-global loader copies it, with the pattern word after it, only when flag bit 0x01 is set: the `beqz` at 0x3284
  skips the pair, whose `lw` is at 0x328c and `sw` at 0x3290 from shadow +0xc0. Table byte 0.
- `0x150020c4` (`0x20c4`): `Stipple.pattern`, the 32-bit pattern word that line and polygon stippling take bits from
  (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-10). Established.
  It is a full word with no field split.
  The same flag-0x01 pair as `Stipple.mode`: the `lw` at 0x3294 reads shadow +0xc4 and the `sw` at 0x3298 stores it.
  Table byte 0.
- `0x150020d0` (`0x20d0`): `Shade.fgColor`, the flat shade colour or foreground colour of a primitive (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-10). Established.
  Write-only and non-global in the specification's map.
  Its store at 0x3288 sits in the delay slot of the `beqz` at 0x3284, so it runs whichever way that flag test goes; the
  value is shadow +0xd0, read at 0x327c. Table byte 0.
- `0x150020d8` (`0x20d8`): `Shade.bgColor`, the background colour for opaque stippling (CRIME 1.5 Specification rev
  0.3, Table 7-3 p. 7-10). Established.
  The only global register of the colour group, readable and writable.
  `crmLoadGlobalsFromShadow` restores it with the `lw` at 0x34a4 from shadow +0xd8 and a store at 0x34b0 in the delay
  slot of the `beqz` at 0x34ac, so it is unconditional even though it is written after the flag test of bit 0x04.
  Table byte 1.

### Logic op and colour mask

- `0x150021b0` (`0x21b0`): `LogicOp`, the logic operation applied when `DrawMode` bit 8 enables it (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-13). Established.
  A global 32-bit register, readable and writable.
  It is the twelfth store of the global loader, after the eleven buffer, mask and offset registers: `lw` at 0x3490, `sw`
  at 0x3494. Table byte 1.
- `0x150021b8` (`0x21b8`): `ColorMask`, the colour buffer plane mask applied when `DrawMode` bit 7 enables it (CRIME
  1.5 Specification rev 0.3, Table 7-3 p. 7-13). Established.
  A global 32-bit register, readable and writable.
  Shadow +0x1b8 is read at 0x3498 and stored at 0x34a0, directly after `LogicOp`. Table byte 1.

### X-primitive vertices

The non-global loader tests the flag word's 0x80 bit at 0x32bc after the memory-transfer and stipple groups. With the bit
set it falls through into the three X vertex copies below and returns at 0x32dc; the GL vertices, fog, depth, shade and
texture groups are then not loaded. With the bit clear it branches to the GL vertex copies at 0x32e4 (established).

- `0x15002070` (`0x2070`): `Vertex.X[0]`, the packed (x0,y0) first vertex of an X-window primitive (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-9). Established.
  The spec's map lists it as a 32-bit non-global write-only register and gives no field split for the packed pair.
  The `lw` at 0x32c4 reads shadow +0x70 and the `sw` at 0x32c8 stores it, the first copy of the flag-0x80 path. Table
  byte 0, as for every vertex register.
- `0x15002074` (`0x2074`): `Vertex.X[1]`, the packed (x1,y1) second vertex (CRIME 1.5 Specification rev 0.3, Table 7-3
  p. 7-9). Established.
  Same 32-bit non-global write-only class as the first vertex word. Loaded from shadow +0x74 at 0x32cc and stored at
  0x32d0, directly behind `Vertex.X[0]`. Table byte 0.
- `0x15002078` (`0x2078`): `Vertex.X[2]`, the packed (x2,y2) third vertex, the one that matters for triangles (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-10). Established.
  The loader reads shadow +0x78 at 0x32d4 and stores it at 0x32d8, the last copy before the `jr ra` at 0x32dc, so a
  flag-0x80 pass ends with this word. Table byte 0; the byte for the next word, 0x207c, is 2 (an empty position).

### Shade interpolation registers

All twelve are 32-bit non-global write-only registers holding 9.12 two's complement values (spec Table 7-3 pp. 7-10 and
7-11; section 7.3.7.1, pp. 7-44 to 7-45, adds that the hardware iterates them in 21-bit steppers and keeps the
integer part clamped to 8 bits). Their table byte is 0. The non-global loader stores them in address order, shadow
offset equal to register offset minus 0x2000, one `lw` and `sw` pair each, only when flag bit 0x10 is set: the test at
0x3370 branches to 0x33d8 over the whole run, and the run is reached only on the flag-0x80-clear path.

- `0x150020e0` (`0x20e0`): `Shade.Rs`, the starting red value of a smooth-shaded primitive (CRIME 1.5 Specification
  rev 0.3, Table 7-3 p. 7-10). Established.
  First of the twelve: `lw` at 0x3378 from shadow +0xe0, `sw` at 0x337c. Per the specification adding 0.5 to the
  initial value makes the truncating hardware round.
- `0x150020e4` (`0x20e4`): `Shade.Gs`, the starting green value (Table 7-3 p. 7-11). Established.
  `lw` at 0x3380, `sw` at 0x3384, second in the run.
- `0x150020e8` (`0x20e8`): `Shade.Bs`, the starting blue value (Table 7-3 p. 7-11). Established.
  Third of the run: `lw` at 0x3388, `sw` at 0x338c.
- `0x150020ec` (`0x20ec`): `Shade.As`, the starting alpha value (Table 7-3 p. 7-11). Established.
  The fourth copy, `lw` at 0x3390 and `sw` at 0x3394. The specification also uses this stepper for colour-index
  smooth shading, loaded with 12.8 values for 12-bit indices and 8.12 values for 8-bit ones (p. 7-45).
- `0x150020f0` (`0x20f0`): `Shade.drdx`, the red slope per step in x (Table 7-3 p. 7-11). Established.
  Fifth in the run, `lw` at 0x3398 and `sw` at 0x339c.
- `0x150020f4` (`0x20f4`): `Shade.dgdx`, the green slope per step in x (Table 7-3 p. 7-11). Established.
  Sixth: `lw` at 0x33a0, `sw` at 0x33a4. The x slopes are not contiguous: red, green here, blue and alpha after the y
  slopes of red and green.
- `0x150020f8` (`0x20f8`): `Shade.drdy`, the red slope per step in y (Table 7-3 p. 7-11). Established.
  Seventh: `lw` at 0x33a8, `sw` at 0x33ac.
- `0x150020fc` (`0x20fc`): `Shade.dgdy`, the green slope per step in y (Table 7-3 p. 7-11). Established.
  Eighth: `lw` at 0x33b0, `sw` at 0x33b4.
- `0x15002100` (`0x2100`): `Shade.dbdx`, the blue slope per step in x (Table 7-3 p. 7-11). Established.
  Ninth: `lw` at 0x33b8, `sw` at 0x33bc.
- `0x15002104` (`0x2104`): `Shade.dadx`, the alpha slope per step in x (Table 7-3 p. 7-11). Established.
  Tenth: `lw` at 0x33c0, `sw` at 0x33c4.
- `0x15002108` (`0x2108`): `Shade.dbdy`, the blue slope per step in y (Table 7-3 p. 7-11). Established.
  Eleventh: `lw` at 0x33c8, `sw` at 0x33cc.
- `0x1500210c` (`0x210c`): `Shade.dady`, the alpha slope per step in y (Table 7-3 p. 7-11). Established.
  Last of the run: `lw` at 0x33d0 and `sw` at 0x33d4, after which the loader tests flag 0x08 at 0x33d8. The table byte
  for the following word, 0x2110, is 1 (the first global register of the texture group).

### Fog and antialias

The non-global loader copies five registers when flag bit 0x40 is set. The test at 0x3320 sits ahead of the group, and
the delay slot of its `beq` is the `sw` of `Vertex.GL[2].y` at 0x3324, which runs whichever way the branch goes. The five
copies come in the order 0x2178, 0x2180, 0x2188, 0x2190, 0x2194, and on the flag-clear path the loader jumps to the
depth test at 0x3350 instead. One global register of the group, `Fog.color`, is in the global loader below.

- `0x15002170` (`0x2170`): `Fog.color`, the RGB colour that fogged fragments blend toward (CRIME 1.5 Specification rev
  0.3, Table 7-3 p. 7-12; section 7.3.7.9 p. 7-49 gives the blend as f*(Cr-Fc)+Fc, alpha untouched). Established.
  A global register, readable and writable, table byte 1. The global loader copies it first in its flag-0x40 group: `lw`
  of shadow +0x170 at 0x3510, `sw` at 0x3514. The group is reached only when the flag word's 0x80 bit tested clear at
  0x34ec; the 0x40 test is the `beq` at 0x3508, whose delay slot is the `Scissor` store.
- `0x15002178` (`0x2178`): `Fog.Fs`, the fog blend factor at the primitive's reference point, the start of the linear
  interpolation (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-13). Established.
  Non-global and write-only. The specification table calls it a 9.12 value and section 7.3.7.9 (p. 7-50, Table 7-18)
  calls the stepper 1.20; the loader moves the raw word, so the loader settles neither; the shipped library's arithmetic fits 9.12 (established, see Field layouts the specification leaves open). It is the first copy of the
  flag-0x40 group: `lw` at 0x3328, `sw` at 0x332c.
- `0x15002180` (`0x2180`): `Fog.dfdx`, the change of the fog factor per pixel step in x (Table 7-3 p. 7-13). Established.
  Second copy of the group, `lw` at 0x3330 and `sw` at 0x3334. Table byte 0. The 9.12 against 1.20 disagreement
  noted for `Fog.Fs` applies here too.
- `0x15002188` (`0x2188`): `Fog.dfdy`, the change of the fog factor per pixel step in y (Table 7-3 p. 7-13).
  Established.
  Third copy: `lw` at 0x3338, `sw` at 0x333c. The specification's description names df/dy here and df/dx for the
  previous register, so unlike the texture slope registers it needs no correction. Table byte 0.
- `0x15002190` (`0x2190`): `Antialias.line`, the line slope and the ideal line's starting minor coordinate packed in one
  word (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-13). Established.
  The loader stores it fourth in the group: `lw` at 0x3340, `sw` at 0x3344. The specification gives its field table
  (slope [31:16], ideal start [15:0], p. 7-24) as 2.14 two's complement, the register map as 2.12, and section
  7.3.7.10 (p. 7-51) asks the host for a 2.12 slope in [-1, 1]. Which of 2.12 and 2.14 the hardware uses is unknown from the
  loader, which copies the word unchanged; the shipped library's arithmetic fits 2.14 (inferred, see Field layouts the specification leaves open). Table byte 0.
- `0x15002194` (`0x2194`): `Antialias.cov`, the start and end endpoint coverage values of an antialiased line (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-13). Established.
  The map describes two 7-bit coverage values and gives no bit positions; the library puts the start value in bits 15:8 and the end value in 7:0 (inferred, see Field layouts the specification leaves open). Last of the group: `lw` at 0x3348, `sw` at 0x334c. Table byte 0; the byte at 0x2198 is 1.

### Alpha test and blend

All three are global registers (table byte 1) copied by the global loader in the flag-0x40 group: after `Fog.color` at
0x3510 come `Blend.constColor`, `Blend.func` and `AlphaTest`, in that order, not in address order.

- `0x15002198` (`0x2198`): `AlphaTest`, the comparison function and 8-bit reference that fragment alpha is tested against
  once `DrawMode` bit 11 enables the test (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-13 and section 7.3.1.15 p.
  7-24). Established.
  `func` is bits 11:8 (0 NEVER, 1 LESS, 2 EQUAL, 3 LEQUAL, 4 GREATER, 5 NOTEQUAL, 6 GEQUAL, 7 ALWAYS, Table 7-19), `ref`
  is bits 7:0, bits 31:12 are reserved. The map prints its name with a trailing dot. It is the last copy of the group:
  `lw` at 0x3528, `sw` at 0x352c.
- `0x150021a0` (`0x21a0`): `Blend.constColor`, the RGBA constant that the CONSTANT_COLOR and CONSTANT_ALPHA blend factors
  use (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-13; blend factors on p. 7-25). Established.
  The spec's map says only "blend RGBA constant color"; which byte is which channel is not given in the extracted pages; the library packs red in 31:24, green 23:16, blue 15:8 and alpha 7:0 (established, see Field layouts the specification leaves open). The loader reads shadow +0x1a0 at 0x3518 and stores it at 0x351c, second in the group.
- `0x150021a8` (`0x21a8`): `Blend.func`, the blend operation and the two blend factors (CRIME 1.5 Specification rev 0.3,
  Table 7-3 p. 7-13 and section 7.3.1.16 pp. 7-24 to 7-25). Established.
  Fields: `op` [11:8] (0 ADD, 1 MIN, 2 MAX, 3 SUBTRACT, 4 REVERSE_SUBTRACT), `src` [7:4] (0 to 12, ZERO through
  SRC_ALPHA_SATURATE) and `dst` [3:0] (0 to 11, ZERO through ONE_MINUS_CONSTANT_ALPHA; the destination list has no
  saturate and lists SRC_COLOR where the source list has DST_COLOR). Third in the group: `lw` at 0x3520, `sw` at 0x3524.

### Depth and stencil

- `0x150021c0` (`0x21c0`): `Depth.func`, the comparison between the fragment's depth and the stored depth, enabled by
  `DrawMode` bit 2 (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-13 and section 7.3.7.17 p. 7-57). Established.
  The function values are the eight of Table 7-25 (NEVER, LESS, EQUAL, LEQUAL, GREATER, NOTEQUAL, GEQUAL, ALWAYS); the
  specification's register layout table has no body in the extracted pages; the driver's stores put func in bits 27:25 and the clear depth in 23:0 (inferred, see Field layouts the specification leaves open). A global register (table byte 1): in the global loader's flag-0x20 group, whose test is at 0x3530 and whose
  first copy is `lw` at 0x3538 and `sw` at 0x353c, shadow +0x1c0.
- `0x150021c8` (`0x21c8`): `Depth.Zs`, the starting depth of the primitive's depth plane (CRIME 1.5 Specification rev
  0.3, Table 7-3 p. 7-13 and Table 7-24 p. 7-57). Established.
  A 64-bit non-global write-only register holding a 25.12 two's complement value. The non-global loader moves it as a
  doubleword (`ld` at 0x3358, `sd` at 0x335c) as the first of three in its flag-0x20 group, the test being the `beq` at
  0x3350. Table byte 0.
- `0x150021d0` (`0x21d0`): `Depth.dzdx`, the depth slope per pixel step in x, 25.12 (CRIME 1.5 Specification rev 0.3,
  Table 7-3 p. 7-13). Established.
  Doubleword copy, `ld` at 0x3360 and `sd` at 0x3364, the second of the depth trio. Table byte 0.
- `0x150021d8` (`0x21d8`): `Depth.dzdy`, the depth slope per pixel step in y, 25.12 (CRIME 1.5 Specification rev 0.3,
  Table 7-3 p. 7-13). Established.
  The closing doubleword of the trio: `ld` at 0x3368, `sd` at 0x336c, followed by the flag-0x10 test for the shade run
  at 0x3370. Table byte 0.
- `0x150021e0` (`0x21e0`): `Stencil.mode`, the stencil test parameters: comparison function, reference and the three
  stencil operations (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-13; Tables 7-26 and 7-27 p. 7-58). Established.
  The function values are the eight of Table 7-26 and the operations ZERO, KEEP, REPLACE, INCR, DECR and INVERT. The
  specification's stencil test text says "TBD" and its register layout table has no body in the extracted pages.
  The library builds the word as reference 31:24, comparison mask 23:16, comparison code 14:12 and three operation codes in 11:8, 7:4 and 3:0 (established; what the engine does with them is inferred, see Field layouts the specification leaves open). Unknown: the hardware's own field positions; the route is the unpublished field table of the 1.5 specification. Global (table byte 1): the second copy of the
  global loader's flag-0x20 group, `lw` at 0x3540 and `sw` at 0x3544 from shadow +0x1e0.
- `0x150021e8` (`0x21e8`): `Stencil.mask`, the stencil buffer bit mask (CRIME 1.5 Specification rev 0.3, Table 7-3
  p. 7-14). Established.
  The map gives its type as global read/write and its description as one line; no layout is printed. It is the last
  register of the global loader's flag-0x20 group, `lw` at 0x3548 and `sw` at 0x354c, after which the loader tests flag
  0x08 at 0x3550. Table byte 1.

### Texture registers

All thirteen rows are loaded by the two shadow loaders under flag bit 0x08 of the shadow record's flag word
(the word at shadow +496). The global loader ends with this group: it skips it when flag 0x80 is set (the return at
0x34f4) and otherwise tests 0x08 at 0x3550. The non-global loader reaches its texture group at 0x33d8, after the shade
run, so only on the flag-0x80-clear path. A scan of all 702 IP32 member objects for these displacements as load and store immediates
finds only the two loaders; no other member object touches a texture register by displacement (established for the
member objects, not for the PROM, diagnostic or monitor images).

- `0x15002110` (`0x2110`): `Texture.mode`, the texturing mode word (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-11
  and Table 7-13 pp. 7-22 to 7-23). Established.
  The specification's field table, in order from the top: bit 24 marks a subtiled map; bits 23:20 pick the texel
  format (RGB is 1, RGBA 2, RGBA4 4, alpha-only 5, intensity 6, luminance 7, luminance-alpha 8); bits 19:18 give the
  texel size (1 for 16 bits, 2 for 32 bits); bits 17:14 hold the base mipmap level and bits 13:10 the last one; bits 9:7
  choose the minifying filter (six values from NEAREST to LINEAR_MIPMAP_LINEAR) and bit 6 the magnifying filter; bits
  5:4 and 3:2 give the wrap mode of the two coordinates (CLAMP, REPEAT, CLAMP_TO_EDGE, CLAMP_TO_BORDER); bits 1:0 pick
  the application function (MODULATE, DECAL, BLEND, REPLACE). The global
  loader copies it first of its flag-0x08 group: `lw` of shadow +0x110 at 0x3558, `sw` at 0x355c. Table byte 1, and the
  next word (0x2114) is 2, so the register occupies one word.
- `0x15002118` (`0x2118`): `Texture.format`, the coordinate-format word for a texture map: shift counts and index masks
  (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-11 and Table 7-14 p. 7-23). Established.
  The specification's field table: bits 47:44 and 43:40 are the shift counts for the two coordinates, bits 39:36 and
  35:32 the shift counts used when wrapping, bits 31:16 the index mask for the first coordinate and bits 15:0 the mask
  for the second, with 63:48 reserved. The loader moves it as a doubleword, `ld` at
  0x3560 and `sd` at 0x3564 from shadow +0x118, second of the global group. Table bytes 1 and 1 for its two words. The
  specification does not say how the shifts relate to the map size; the loaders copy the value unchanged, and the library writes `10 - log2(size)` into the two shift fields (inferred, see Field layouts the specification leaves open).
- `0x15002120` (`0x2120`): `Texture.SQs`, the starting s/w value of a perspective-correct texture coordinate (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-11). Established.
  A 64-bit non-global write-only register. First of the non-global texture group: `ld` of shadow +0x120 at 0x33e0, `sd`
  at 0x33e4. Table byte 0 for both words. The specification prints no number format for it.
- `0x15002128` (`0x2128`): `Texture.TQs`, the starting t/w value, the partner of `Texture.SQs` (CRIME 1.5 Specification
  rev 0.3, Table 7-3 p. 7-12). Established.
  Doubleword copy, `ld` at 0x33e8 and `sd` at 0x33ec, directly after `Texture.SQs`. Table byte 0.
- `0x15002130` (`0x2130`): `Texture.Qs`, the starting 1/w value (CRIME 1.5 Specification rev 0.3, Table 7-3 p. 7-12).
  Established.
  The map gives it 32 bits. The loader's `lw` at 0x33f0 and `sw` at 0x33f4 copy shadow +0x130, and a second word copy
  follows at 0x33f8 and 0x33fc from shadow +0x134 to `0x2134`, an address the specification's map leaves empty. The
  shipped table gives byte 0 for `0x2134`, so the debug check treats it as a non-global register word. Inferred: it is
  the unused second half of a doubleword slot, not a second register. Unknown: whether the chip decodes it; a store to `0x2134` and a read-back on a part (owner approval), or the engine's RTL, would settle it.
- `0x15002138` (`0x2138`): `Texture.dsqdx`, the per-pixel step of s/w in x (CRIME 1.5 Specification rev 0.3, Table 7-3
  p. 7-12). Established.
  Doubleword, `ld` at 0x3400 and `sd` at 0x3404 from shadow +0x138. The specification prints "d(s/w)/dx" for both this
  register and `Texture.dsqdy`; the order of the stores (this one before `0x2140`) is the only thing that separates
  them in the code. Table byte 0.
- `0x15002140` (`0x2140`): `Texture.dsqdy`, the per-pixel step of s/w in y (CRIME 1.5 Specification rev 0.3, Table 7-3
  p. 7-12). Established for the copy, inferred for the direction.
  The specification's description repeats `d(s/w)/dx`, so the y direction rests on the register name and its position
  after the x slope. `ld` at 0x3408, `sd` at 0x340c from
  shadow +0x140. Table byte 0.
- `0x15002148` (`0x2148`): `Texture.dtqdx`, the per-pixel step of t/w in x (CRIME 1.5 Specification rev 0.3, Table 7-3
  p. 7-12). Established.
  Third doubleword of the slope run: `ld` at 0x3410, `sd` at 0x3414, shadow +0x148. Table byte 0.
- `0x15002150` (`0x2150`): `Texture.dtqdy`, the per-pixel step of t/w in y (CRIME 1.5 Specification rev 0.3, Table 7-3
  p. 7-12). Established for the copy, inferred for the direction.
  Last doubleword of the run: `ld` at 0x3418, `sd` at 0x341c, shadow +0x150. As with `Texture.dsqdy`, the printed
  description says `/dx`; the name decides the direction. Table byte 0.
- `0x15002158` (`0x2158`): `Texture.dqdx`, the per-pixel step of 1/w in x (CRIME 1.5 Specification rev 0.3, Table 7-3
  p. 7-12). Established.
  The step registers switch to 32-bit words here: `lw` at 0x3420, `sw` at 0x3424, shadow +0x158. Table byte 0.
- `0x1500215c` (`0x215c`): `Texture.dqdy`, the per-pixel step of 1/w in y (CRIME 1.5 Specification rev 0.3, Table 7-3
  p. 7-12). Established for the copy, inferred for the direction.
  The specification's description repeats `d(1/w)/dx`, so the y direction rests on the register name and its position
  after `Texture.dqdx`. The final copy of the loader: `lw` at 0x3428, and the `sw` at 0x3430 sits in the delay slot of the `jr ra` at 0x342c,
  so it completes before the return. Table byte 0.
- `0x15002160` (`0x2160`): `Texture.borderColor`, the colour used for CLAMP_TO_BORDER sampling (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-12). Established for the copy, inferred for the role.
  The two wrap fields of `Texture.mode` include the value CLAMP_TO_BORDER, which needs a colour to clamp to; no code
  touches the word other than the copy. It is a global register (table byte 1) loaded by the global loader third in its flag-0x08 group:
  `lw` of shadow +0x160 at 0x3568, `sw` at 0x356c. The pixel layout of the colour is not printed.
- `0x15002168` (`0x2168`): `Texture.envColor`, the constant colour of the BLEND texture function (CRIME 1.5
  Specification rev 0.3, Table 7-3 p. 7-12). Established for the copy, inferred for the role.
  The role is the name together with the `func` value BLEND in `Texture.mode`. The last store of the global loader: the
  `lw` at 0x3570 reads shadow +0x168 and the `sw` at 0x3578 sits in the delay slot of the `jr ra` at 0x3574. Table
  byte 1.

### Pixel pipeline null and flush

- `0x150021f0` (`0x21f0`): `PixPipeNull`, a register that takes a write and loads no state (CRIME 1.5 Specification
  rev 0.3, Table 7-3 p. 7-14). Established for how software writes it, inferred for its effect.
  The shadow loaders never write it. Four routines form its address with `0x800` ORed in, `0x29f0`, and store zero
  there: `crime_sboxfi` (`crime.a(crime_tp.o)`; address formed at 0x1a8 and 0x1b4, store at 0x1c4, after the vertex
  pair goes to `0x2070` at 0x1b8), `crime_pnt2i` (formed at 0x274 and 0x280, store at 0x290), `crime_drawbitmap` (formed
  at 0x5b4 and 0x5bc, store at 0x604 in the delay slot of the loop branch) and `crime_load_linear_tlb`
  (`crime.a(crime_dma.o)`; formed at 0xaec and 0xaf4, store at 0xb00 in the delay slot of the `jal` to `crmIdleWait`).
  The specification says the host starts a primitive by offsetting its last register write by START_OFFSET bytes but
  the extracted pages give no value; the shipped use of `0x800` here and for the MTE destination end below is the
  evidence that the offset is 0x800. Inferred: a zero write to the offset alias of this register starts the queued primitive without
  loading any parameter. The specification calls the register non-global (`NG`) while the shipped global-register table
  has byte 1 (global) for `0x21f0`; the two disagree and the table is the shipped fact (the specification's register map, Table 7-3 p. 7-14, is the only place the register appears). Unknown: which is right for the
  chip; a store to `0x21f0` while the pipe is busy on a part would settle it (owner approval).
- `0x150021f8` (`0x21f8`): `PixPipeFlush`, the command that drains the pixel pipeline to memory (CRIME 1.5 Specification
  rev 0.3, Table 7-3 p. 7-14). Established for how software writes it, inferred for its effect.
  Software writes zero to it after starting a primitive and before waiting for the engine to idle: in `crime_sboxfi` the
  `sw` at 0x1d0 is the delay slot of the `jal` to `crmIdleWait` at 0x1cc, so the flush is issued before the wait
  begins; `crime_pnt2i` does the same at 0x29c, `crime_drawbitmap` stores it at 0x4a0 just ahead of its `crmIdleWait`
  call at 0x4a4, and `crm_copy_swap_boxes` (`crime.a(crime_retrace.o)`) stores it at 0x1c9c in the delay slot of the
  branch at 0x1c98 to its common exit. Table byte 1 (global, as the specification says).

### Memory transfer engine registers

Twelve registers at `0x15003000`. Seven are reloaded by the global shadow loader and three by the non-global loader,
both under flag bit 0x04, which is tested ahead of the flag-0x80 test in each loader, so the group loads even when 0x80
is set (global loader: `andi` at 0x349c and `beqz` at 0x34ac; non-global loader: `andi` at 0x3280 and `beqz` at 0x329c). Software also drives the engine directly in `crime_clear_buffer` (`crime.a(crime_dma.o)`,
0xb3c) and `crmSwapBufd` (`crime.a(crime_retrace.o)`, 0x1cdc), and `crm_copy_swap_boxes` (0x19e4) fills the address
registers for a copy. The engine's last register write is made at `0x3838`, the destination end address with `0x800`
ORed in: `crime_clear_buffer` forms it at 0xbe8 and 0xbf0 (`0x3038`, then the OR), and `crm_copy_swap_boxes` forms it
at 0x1a44 and 0x1a4c.

- `0x15003000` (`0x3000`): `MTE.mode`, the transfer mode: clear or copy, stipple enable, pixel depth, source and
  destination buffer types and the two ECC bits (CRIME 1.5 Specification rev 0.3, Table 7-15 p. 7-27 and section
  7.3.2.1 pp. 7-28 to 7-29). Established.
  The specification's field table: bit 11 selects clear (0) or copy (1); bit 10 enables the stipple mask during a clear;
  bits 9:8 give the pixel size (0 for 8 bits, 1 for 16, 2 for 32); bits 7:5 name the table that maps the source buffer
  and bits 4:2 the one that maps the destination (0 to 2 framebuffer tables A to C, 3 texture, 4 and 5 linear tables A
  and B, 6 clip ID); bit 1 turns on ECC for source reads and bit 0 for destination writes. `crime_clear_buffer` builds the value as the pixel size code
  (the pixel size byte 1, 2 or 4 halved) shifted left 8 ORed with the buffer type byte shifted left 2, bit 11 clear, so
  it selects clear mode with ECC off and stipple off; a pixel size other than 1, 2 or 4 returns 22. `crmSwapBufd` stores
  the constant 0x820 with the `sw` at 0x1de4 (`li` at 0x1de0): copy, 8-bit, source TLB B, destination TLB A. The global
  loader copies shadow +0x200 first, `lw` at 0x34b4 and `sw` at 0x34b8. The register is outside the pixel pipeline
  page, so the global-register table has no byte for it.
- `0x15003008` (`0x3008`): `MTE.byteMask`, the 32-bit byte-lane mask applied to destination writes (CRIME 1.5
  Specification rev 0.3, Table 7-15 p. 7-27). Established for the writes, inferred for the lane meaning.
  `crmSwapBufd` stores -1 at 0x1ddc, all lanes enabled, for a plain copy. `crime_clear_buffer` stores the second word of
  its parameter record to shadow +0x208 (0xe8c) and then to the register (0xe94). The global loader copies shadow
  +0x208 at 0x34bc and 0x34c0.
- `0x15003010` (`0x3010`): `MTE.stippleMask`, the 32-bit stipple used when `MTE.mode` bit 10 enables stipple during a
  clear (CRIME 1.5 Specification rev 0.3, Table 7-15 p. 7-27). Established for the loader copy.
  Non-global and write-only per the map. Only the non-global loader writes it: `lw` of shadow +0x210 at 0x32a4, `sw` at
  0x32a8, first of its flag-0x04 group. No routine in the member objects stores it directly, and the clear routine
  always builds a mode word with bit 10 clear, so no shipped path in those objects makes the engine apply it. The specification
  does not print the mapping of mask bits to pixels; the reading from the X server's use is under
  [Field layouts the specification leaves open](#field-layouts-the-specification-leaves-open) (inferred).
- `0x15003018` (`0x3018`): `MTE.fgValue`, the value a clear writes into every destination pixel (CRIME 1.5
  Specification rev 0.3, Table 7-15 p. 7-27). Established.
  `crime_clear_buffer` stores the first word of its parameter record to shadow +0x218 (0xe7c) and to the register (0xe84),
  ahead of the mask. The global loader copies shadow +0x218, `lw` at 0x34c4 and `sw` at 0x34c8, third of its flag-0x04 group.
- `0x15003020` (`0x3020`): `MTE.src0`, the source buffer's start address, a framebuffer coordinate pair or a linear
  address depending on the source type (CRIME 1.5 Specification rev 0.3, Table 7-15 p. 7-27). Established.
  `crm_copy_swap_boxes` stores one packed value to it and to `MTE.dst0`: the `sw` at 0x1bac writes `src0` and the `sw`
  at 0x1bbc writes `dst0` from the same register, so the copy moves a rectangle between two buffers at the same
  coordinates. A second pair of stores at 0x1c2c and 0x1c3c repeats the pattern for the remainder of a split copy. The
  global loader copies shadow +0x220, `lw` at 0x34cc and `sw` at 0x34d0.
- `0x15003028` (`0x3028`): `MTE.src1`, the source buffer's end address (CRIME 1.5 Specification rev 0.3, Table 7-15
  p. 7-27). Established for the writes, inferred for the role.
  The map describes it as a start address, like `MTE.src0`. The shipped copy routine stores to it the same value it
  stores to `MTE.dst1`, which the map calls the end address, so it reads as the end. Stored with that value: `crm_copy_swap_boxes` writes one computed end value at 0x1bb4 here and the
  same register contents to the destination end through the `0x3838` alias at 0x1bc0. The global loader copies shadow
  +0x228 with the `lw` at 0x34d4 and the `sw` at 0x34d8.
- `0x15003030` (`0x3030`): `MTE.dst0`, the destination buffer's start address (CRIME 1.5 Specification rev 0.3, Table
  7-15 p. 7-27). Established.
  `crime_clear_buffer` stores the rectangle start per loop pass, shadow +0x230 first (the `sw` at 0xe00) then the
  register (0xe08), as the first of the two address stores. The non-global loader copies shadow +0x230 at 0x32ac and 0x32b0, second of its three. Write-only
  and non-global per the map.
- `0x15003038` (`0x3038`): `MTE.dst1`, the destination buffer's end address (CRIME 1.5 Specification rev 0.3, Table 7-15
  p. 7-27). Established.
  The per-rectangle store in `crime_clear_buffer` goes to the alias `0x3838` (the `sw` at 0xe20 through the pointer
  formed at 0xbe8 and 0xbf0), with a shadow copy at +0x238 (0xe14). The non-global loader's own copy writes the
  unaliased `0x3038` (`lw` at 0x32b4, `sw` at 0x32b8), so a state reload loads the value without starting a transfer.
  Inferred: the aliased write starts the transfer.
- `0x15003040` (`0x3040`): `MTE.srcYStep`, the source framebuffer y stride value, the step between source rows (CRIME
  1.5 Specification rev 0.3, Table 7-15 p. 7-28). Established for the writes.
  `crmSwapBufd` stores 1 at 0x1dec (`li` at 0x1de8; the same register is stored to `MTE.dstYStep` at 0x1df0). The global loader copies
  shadow +0x240 at 0x34dc and 0x34e0, sixth of seven. The specification does not give the unit. Inferred: it is a signed row step, not a byte pitch: IRIX writes only `+1`, and
  the public NetBSD driver writes `-1` for a copy that runs from the bottom up.
- `0x15003048` (`0x3048`): `MTE.dstYStep`, the destination framebuffer row stride (CRIME 1.5 Specification rev 0.3, Table
  7-15 p. 7-28). Established for the writes.
  `crime_clear_buffer` stores 1 to shadow +0x248 (0xe9c) and then to the register (0xea0); `crmSwapBufd` stores 1 at
  0x1df0. Last of the global group: shadow +0x248 loaded at 0x34e4 and stored at 0x34e8. Its unit is open, as for the source step.
- `0x15003070` (`0x3070`): `MTE.null`, the engine's null register (references/documents/specs/crime-1.5-specification-rev0.3.pdf, Table 7-15, p. 7-28). Established from the specification for its name, access and class: write only, 32 bits, non-global. The specification documents no effect beyond the name "null register", and no IP32 member routine stores to it.
  No routine read in the IP32 member objects stores or loads it: the two shadow loaders, `crime_clear_buffer`,
  `crmSwapBufd` and `crm_copy_swap_boxes` use the flush register instead, and a scan of all 702 member objects for the
  displacement 12400 finds nothing. Whether the PROM, diagnostic, monitor or an X server module writes it is not
  settled; questions/README.md lists the routes.
- `0x15003078` (`0x3078`): `MTE.flush`, the command that drains the engine (CRIME 1.5 Specification rev 0.3, Table 7-15
  p. 7-28). Established for how software writes it, inferred for its effect.
  Software stores zero and then waits for the engine to go idle: `crime_clear_buffer` stores at 0xec4 and calls
  `crmIdleWait` at 0xec8 with 500000 (`lui` at 0xec0, `ori` in the delay slot at 0xecc), `crmSwapBufd` stores at 0x1e18
  and calls it at 0x1e1c with 999999, and `crm_copy_swap_boxes` stores at 0x1c78 before it writes the pixel-pipeline
  vertex pair at 0x1c90. `crime_clear_buffer` skips the store when its loop drew no rectangle (the `beqz` at 0xeb0
  on the register that the first-rectangle path sets to 1 at 0xe98).


### Interface buffer registers

The first page of the rendering engine (`+0x0`) is the interface buffer. The three registers below are graded from the
specification (CRIME 1.5 Specification rev 0.3, Table 7-1, pp. 7-7 and 7-8). No scanned image reaches them.

- `0x15000000` (`0x0`): `IntfBuf.data[128]`, the interface buffer data RAM (references/documents/specs/crime-1.5-specification-rev0.3.pdf, Table 7-1, p. 7-7). Established from the specification for the name, size and access: 128 entries of 64 bits, read and write. The specification's name for the role is "interface buffer register data RAM"; what the engine stores in it is not given.
- `0x15000200` (`0x200`): `IntfBuf.addr[128]`, the interface buffer address RAM (references/documents/specs/crime-1.5-specification-rev0.3.pdf, Table 7-1, p. 7-8). Established from the specification for the name, size and access: 128 entries of 64 bits, read and write. The specification's name for the role is "interface buffer register address RAM"; the address each entry holds is not given.
- `0x15000400` (`0x400`): `IntfBuf.ctl`, the interface buffer control parameters (references/documents/specs/crime-1.5-specification-rev0.3.pdf, Table 7-1, p. 7-8). Established from the specification for the name, size and access: one 32-bit register, write only. The specification gives no field layout.

### TLB pages

The second page of the rendering engine (`+0x1000`) holds seven translation tables (CRIME 1.5 Specification rev 0.3,
Table 7-2 p. 7-8). This section grades the two that the code loads with a doubleword store per entry and that this
reading covered in full. The framebuffer and linear tables are graded from the specification alone, at the end of this section. A store of zero to `+0x4008`
follows each of these loads (the `sw` at 0x225c for the texture table, the one at 0x24e8 for the clip-ID table); that
word is in the status page (`+0x4000`, `crmIdleWait` polls it). The crime repository grades it: the combined idle bit (28) and the interface-buffer fill level (24:18) are established from shipped reads, the transfer-engine idle bit (25) and the start field (5:0) are inferred, and the other bits come from the public NetBSD driver ([status register](https://github.com/jamesbraid/crime/blob/main/devices/re/registers.md)). The store of zero to `+0x4008` is covered in [the interface buffer page](https://github.com/jamesbraid/crime/blob/main/devices/re/interface-buffer.md).

- `0x15001600` (`0x1600`): `TLB.tex[28]`, 28 doublewords holding texture-map tile translations (Table 7-2 p. 7-8).
  Established for the load, inferred for the entry layout.
  `crmLoadTexTlb` (`crime.a(crime_tiles.o)`, 0x1d28) walks a table of 16-byte records, two per pass of a loop bounded at
  28 (`sltiu` at 0x1d4c and 0x1d6c). It reads a destination from the word at +4 of the record and a 64-bit entry from
  +8, and stores the entry (`sd` at 0x1d58 and 0x1d80) at that destination ORed with `0xa0000000`.
  `crmDefineTex` fills the destinations when it allocates a record: the loop at 0x1ce4 stores, for entry `i`, the
  register base from word +120 of its board argument plus `0x1600` plus 8 `i`, truncated to 32 bits (`dsll32` and
  `dsrl32` at 0x1ce8 and 0x1cf4), as a doubleword at record +16 `i` (the `sd` at 0x1d00); the bound is 28. The count
  agrees with the specification's 28. `crimeInitHW` (`crime.a(crime_init.o)`) clears the table with `sd` of zero at
  0xcb4, 0xcc4 and 0xcdc, three entries per pass. The layout of an entry: the texture entries are 16-bit tile numbers, four per doubleword, with bit 15 the valid bit (inferred; see the
  [TLB formats page](https://github.com/jamesbraid/crime/blob/main/devices/re/memory.md)).
- `0x150016e0` (`0x16e0`): `TLB.cid[4]`, four doublewords of clip-ID tile translations (Table 7-2 p. 7-8). Established
  for the load, inferred for the entry layout.
  `crmLoadCidTlb` (`crime.a(crime_tiles.o)`, 0x2464) runs index 0 to 15 regardless of the count it was given. For each
  index below the count in the word at +4 of its second argument it reads a halfword (`lhu` at 0x24b4) and puts it into
  halfword `i & 3` of an 8-byte stack buffer (`sh` at 0x24b8, big-endian, so the first of each group is bits 63:48);
  indices at or above the count leave their halfword zero. On the fourth of each group it stores the doubleword at
  `+0x16e0` plus 8 for the group number (`sd` at 0x24e4) and clears the buffer. Sixteen halfwords make the four
  doublewords, so every entry is written. The only call is the `jal` at 0x97c in `crime.a(crime.o)`, during start-up. Inferred: each
  doubleword holds four 16-bit tile numbers. The same crime repository page gives the framebuffer entries (a 16-bit tile number, physical address shifted right by 16, four per register) and the linear entries (two 32-bit page numbers per register, bit 31 set); the specification prints no entry layout for any table (Table 7-2).
- `0x15001000` (`0x1000`): `TLB.fbA[64]`, the framebuffer 64 KB tile TLB A (references/documents/specs/crime-1.5-specification-rev0.3.pdf, Table 7-2, p. 7-8). Established from the specification for the name, size and access: 64 doublewords, read and write, global. The specification gives no entry layout, and no scanned image reaches the table; the crime repository page cited above gives a 16-bit tile number per entry, four to a doubleword (inferred), and which tiles a table maps is up to the driver.
- `0x15001200` (`0x1200`): `TLB.fbB[64]`, the framebuffer 64 KB tile TLB B (references/documents/specs/crime-1.5-specification-rev0.3.pdf, Table 7-2, p. 7-8). Established from the specification for the name, size and access: 64 doublewords, read and write, global. Entry layout as for `TLB.fbA` (crime repository, inferred).
- `0x15001400` (`0x1400`): `TLB.fbC[64]`, the framebuffer 64 KB tile TLB C (references/documents/specs/crime-1.5-specification-rev0.3.pdf, Table 7-2, p. 7-8). Established from the specification for the name, size and access: 64 doublewords, read and write, global. Entry layout as for `TLB.fbA` (crime repository, inferred).
- `0x15001700` (`0x1700`): `TLB.linearA[16]`, the linear 4 KB page TLB A (references/documents/specs/crime-1.5-specification-rev0.3.pdf, Table 7-2, p. 7-8). Established from the specification for the name, size and access: 16 doublewords, read and write, global. Entry layout as for `TLB.fbA` (crime repository, inferred).
- `0x15001780` (`0x1780`): `TLB.linearB[16]`, the linear 4 KB page TLB B (references/documents/specs/crime-1.5-specification-rev0.3.pdf, Table 7-2, p. 7-8). Established from the specification for the name, size and access: 16 doublewords, read and write, global. Entry layout as for `TLB.fbA` (crime repository, inferred).

## Routines in the IP32 build

One entry per routine, read from the object or member named in its entry, with the relocations for the calls. Addresses
are offsets inside that object.

### Graphics member routines (`crime.a`)

- `crime_cmov2i` (`crime.a(crime_tp.o)`, address `0x2b0`, 20 bytes): stores `a1` at byte 0 and `a2` at byte 4 of a
  two-word static record in `.bss`, then returns with v0 untouched. Established.
- `crime_color` (`crime.a(crime_tp.o)`, address `0x0`, 44 bytes): stores one word to `.bss` and leaves it in v0. For
  `a1` below 255 the word is `a1 + 1`; for 255 or more it is 255. The 8-bit value is repeated in all four bytes of the
  word. Established.
- `crime_getdesc` (`crime.a(crime_tp.o)`, address `0x978`, 24 bytes): returns 1 when the second argument is 1 and 0
  otherwise. The compare at +0x4 and the return at +0x10 are the whole body, so it reads no memory and writes no
  device. Established.
- `crime_positioncursor` (`crime.a(crime_tp.o)`, address `0x990`, 44 bytes): writes one word at the GBE window's
  `0x70000` offset that packs `a1` into bits 11:0 and `a2` into bits 27:16, each masked to 12 bits. It returns 0 and
  does not use `a0`. The window base is the pointer at byte 4 of `crimeBoards`. Established for the store. Inferred:
  that pointer is the display back end (GBE) window base, since `0x70000` lies inside that window's 16 MB.
- `crime_unblank` (`crime.a(crime_tp.o)`, address `0x944`, 52 bytes): calls `gbeBlankScreen`. The first, fourth
  and fifth arguments are zero. The second is the word at byte 8 of `crimeBoards`, and the third is the word at
  byte 4 of it. It returns what the callee returns. Established.
- `crime_FpSchedForRetrace` (`crime.a(crime_retrace.o)`, address `0x1098`, 60 bytes): reads the byte at offset 40 of
  the record that the word at byte 124 of `a0` points to. It clears the word at byte 836 of the record that the word at
  byte 140 points to. If the byte is zero it stores 1 when `a1` is zero and 2 when `a1` is nonzero. Established.
- `crime_retrace_callback` (`crime.a(crime_retrace.o)`, address `0xb70`, 16 bytes): stores `a1` and `a2` in two words
  of the small-data area at gp offsets -30696 and -30692, and returns 0. Established.
- `crime_getustmsc` (`crime.a(crime_retrace.o)`, address `0x3274`, 68 bytes): picks the 64-byte record of `crimeBoards`
  indexed by `a0`, follows its word at byte 12, and calls `crm_getustmsc` with the word at byte 128 as the first
  argument, the word at byte 140 as the second and the word at byte 48 of the record at byte 124 as the third. It
  drops its own `a1` and returns 0. Established.
- `crimeDownload` (`crime.o`, address `0xa6c`, 8 bytes): returns 0. The return at +0x0 and its delay slot at +0x4,
  which clears v0, are the whole body, so it touches no memory and no device. Established.
- `crimeLockOut` (`crime.o`, address `0x36c8`, 8 bytes): returns 1. The return at +0x0 and its delay slot at +0x4,
  which sets v0 to 1, are the whole body, so it touches no memory and no device. Established.
- `crimePcxSwitch` (`crime.o`, address `0x36d0`, 8 bytes): returns 0. The return at +0x0 and its delay slot at +0x4,
  which clears v0, are the whole body, so it touches no memory and no device. Established.
- `crmIsGlobalRegWrite` (`crime.a(crime_debug.o)`, address `0x0`, 56 bytes): takes a register offset in `a0`. It
  returns 1 below `0x2000` and from `0x2200` up. For offsets `0x2000` to `0x21ff` it returns the byte at index
  `(a0 >> 2) & 0x3ff` of a table in `.data`, which covers 128 words. Established.
- `crm_curproc_vtop` (`crime.a(crime_dma.o)`, address `0x0`, 128 bytes): calls `curproc_vtop` with its first three
  arguments and 4 as the fourth. If that returns 0 it returns 14. Otherwise it counts the pages from `a1` plus the page
  offset of `a0`, rounded up, and reads that many words from the third argument. It returns 14 if any word is zero and
  0 if none is. Established.
- `crimeEmptyWaitTimeout` (`crime.a(crime.o)`, address `0x120`, 136 bytes): the timeout routine for the FIFO-empty wait.
  It raises the level with `splhi`. When the word at byte 544 of `a0` is nonzero it calls `crime_intr_disable` with 25,
  clears the word at byte 316, restores the level with `splx`, and calls `crimeError` with the word at byte 120 of `a0`
  and a `.rodata` address. It then clears the words at bytes 544 and 60 of `a0` and decrements the word at byte 44 of
  the record at byte 24 of the record at byte 40 of `a0`. When byte 544 is zero it only restores the level and returns
  the `splx` result. Established for the paths. Inferred: `crimeFifoFullHandler` arms this routine with `timeout` and a
  200-unit delay (the constant 0xc8).
- `crimeInfo` (`crime.a(crime.o)`, address `0x384`, 88 bytes): caps the count in `a2` at 496: a count of 497 or more
  becomes 496. It calls `copyout` with the word at byte 124 of `a0` as the first argument, `a1` unchanged as the second
  and the count as the third. A nonzero `copyout` result makes it return 14. Otherwise it stores the count in the word
  that `a3` points to and returns 0. Established.
- `crmNextIncarnation` (`crime.a(crime.o)`, address `0x3dc`, 56 bytes): adds 1 to the small-data word at gp offset -30712
  under `splhi` and `splx`, and returns the new value in v0. Established.
- `crimeDetach` (`crime.a(crime.o)`, address `0x514`, 64 bytes): clears the word at byte 28 of `a0` and passes its old
  value to `gfxdd_munmap` as the first argument. It then decrements the word at byte 320 of the record at byte 24 of `a0`
  and returns 0. Established.
- `crimeInitialize` (`crime.a(crime.o)`, address `0x554`, 76 bytes): clears the byte at offset 152 of the record at byte
  24 of `a0`. The delay slot of the call clears the halfword at byte 120 of `crimeBoards`, and the call is
  `htp_register_board` with four zero arguments. The routine then sets the byte at offset 152 to 1 and returns 0.
  Established.
- `crimeSetNullClip` (`crime.a(crime.o)`, address `0xa74`, 56 bytes):
  stores 0 at `+0x34` and `+0x24` of `a0`, -1 at `+0x20`, 0 at `+0x18`, `+0x14` and `+0x10`, -1 at `+0xc` and `+0x8`,
  and 1 at `+0x2c` and `+0x28`, then returns 0. The stores go out in that order, `+0x20` third. Established.
- `crimePositionCursor` (`crime.a(crime.o)`, address `0xaac`, 92 bytes):
  stores `a1` at `+0x9c` and `a2` at `+0xa0` of `a0`. It reads the word at `+0x38` of the record at `+0x7c` of `a0`.
  When bit 1 of that word is set and `a2` is 513 or more, `a2` drops by 512 first. The x value is `a1` minus the byte
  at `+0x9a`, and the y value is `a2` minus the byte at `+0x9b`. Each is masked to 12 bits, and y goes to bits 27:16.
  The packed word is stored at `+0x94`, the byte at `+0x99` is set to 1, and the routine returns 0. Established.
- `crm_freedrawable` (`crime.a(crime.o)`, address `0xb08`, 80 bytes): unlinks the record `a0` from a list. The forward
  link is the word at byte 0 and the back link is the word at byte 4. The back record's byte 0 gets the forward link, and
  when the forward link is nonzero its byte 4 gets the back link. It then clears 108 bytes at `a0` with `bzero` and
  returns the result of `kern_free` on `a0`. The back link is not checked for zero. Established for the sequence.
  Inferred: the record is a 108-byte node of a doubly linked list.
- `crm_createdrawable` (`crime.a(crime.o)`, address `0xb58`, 72 bytes): allocates 108 bytes with `kern_malloc`, clears
  them with `bzero`, stores 16 at byte 36 and its first argument at byte 8, and returns the allocated pointer. The
  allocation result is not checked before `bzero` runs on it. Established.
- `crm_mapcliptodraw` (`crime.a(crime.o)`, address `0xba0`, 92 bytes): starts from the word at byte 6592 of
  `crmFrameBuffer` and walks a list along the word at byte 0 of each node while the key at byte 8 is below `a0`. It
  returns the node whose key equals `a0`, or 0 when the list ends or the first key at or above `a0` is not equal to it.
  Established.
- `crmunpinscratch` (`crime.a(crime.o)`, address `0x1010`, 44 bytes): calls `fast_undma` with the words at bytes 0, 4 and
  8 of `a0` as arguments 1 to 3 and 0 as argument 4, and returns its result. Established.
- `crimeInvalTLB` (`crime.a(crime.o)`, address `0x29a0`, 40 bytes): calls `ddv_invaltlb` with the word at byte 28 of
  `a0`, 0 and -1, and returns 0. Established.
- `crimeSuspend` (`crime.a(crime.o)`, address `0x36d8`, 36 bytes): when `a0` is nonzero and the word at byte 60 of `a0` is
  zero, it clears the word at byte 72 of `a0`. It returns 0 on every path. Established.
- `crimeResume` (`crime.a(crime.o)`, address `0x36fc`, 48 bytes): when `a0` is nonzero and the word at byte 72 of `a0` is
  nonzero, it clears that word and calls `force_resched`. It returns 0 on every path. Established.
- `crimeLoadTimingTable` (`crime.a(crime.o)`, address `0x372c`, 36 bytes): calls `crime_setvideotiming` with its first
  argument unchanged, the word at byte 124 of `a0` as the second and its own second argument as the third. It returns
  the callee's result. Established.
- `crimeInterrupt` (`crime.a(crime.o)`, address `0x4af8`, 68 bytes):
  for `a1` equal to 18 or 19 it calls `crime_hli_handler` with the word at byte 24 of `crimeBoards` as the first argument, `a1` minus 16 as the second,
  19 as the third and the original `a1` as the fourth. For any other `a1` it returns with `v0` unchanged. Established.
- `crime_present` (`crime.a(crime.o)`, address `0x58f4`, 40 bytes): returns -1 when `a0` is nonzero. Otherwise it returns
  0 when the word at byte 16 of `crimeBoards` is zero and 1 when it is nonzero. Established.
- `crime_resync_sched` (`crime.a(crime.o)`, address `0x59c0`, 32 bytes): stores `a2` at byte 28 and `a1` at byte 24 of the
  64-byte entry of `crimeBoards` indexed by `a0` (`crimeBoards` plus `a0` times 64), and returns 0. Established.
- `crimeFifoWaitTimeout` (`crime.a(crime.o)`, address `0x2b34`, 96 bytes): reports through `cmn_err` at level 4, calls
  `crime_intr_disable` with 25, and writes 1 to the word at byte 548 of `a0` before it raises the level with `splhi`. It
  then calls `sv_signal` on the address of byte 556 of `a0` and restores the level with `splx`, returning the `splx`
  result. Established.
- `crm_makecurrentpbuf` (`crime.a(crime.o)`, address `0x38fc`, 76 bytes): calls `crmAllocPbufTiles` with the word at byte
  24 of `a1` as the first argument and the word at byte 36 ANDed with 8 as the second. A nonzero result makes it return 12.
  Otherwise it sets bit 2 of the word at byte 36 of `a1` and returns 0. Established.
- `crime_regmatch` (`crime.a(crime.o)`, address `0x5848`, 84 bytes): when `a0` is nonzero it calls `crimeUnMapGfx`
  and clears the word at byte 40 of `a0`. If the word at byte 28 of `a0` is nonzero it destroys that handle with
  `ddv_destroy_handle` and clears byte 28. It then stores `a1` at byte 28 of `a2` in the return delay slot and returns
  `a2`. The store happens on every path. Established.
- `crimeClosePbuf` (`crime.a(crime.o)`, address `0x385c`, 160 bytes): calls `mutex_lock` on `crm_drawlock` with 25 as the
  second argument, finds the record for the word at byte 0 of `a1` with `crm_mapcliptodraw`, and unlocks. A null record
  returns 22. When the word at byte 40 of the record is zero it calls `crm_destroydrawable` on the record, unlocks and
  returns 0. Otherwise it sets bit 5 of the word at byte 36 of the record, unlocks, calls `RRM_CheckValidFault` on the
  word at byte 0 of `a0`, and returns 4 on a nonzero result or 0 on zero. Established.
- `crmIdleWait` (`crime.a(crime.o)`, address `0x2dbc`, 152 bytes): polls the word at offset 16384 of `a0` for up to `a1`
  passes. A pass ends the loop when bit 28 is set and the seven bits 24 to 18 are zero. Otherwise it calls `us_delay` with
  1 and counts down. It returns 0 when a pass saw the condition. When the count runs out it reports through `cmn_err`
  at level 4 with the original `a1` as the third argument, and returns 1. Established.

### Interrupt and bus routines (`kernel.o`)

- `crime_intr_enable` (`kernel.o`, address `0xa248`, 64 bytes): sets bit `a0` of the 64-bit word at address
  `-23880(zero)` under `spl7`, then restores the level with `splx`. The word is written before the `splx` call.
  Established. The routine touches only that one doubleword and no other level's entry.
- `crime_intr_disable` (`kernel.o`, address `0xa288`, 68 bytes): clears bit `a0` of the same word under `spl7`, with the
  same write before `splx`. Established.
- `__sysad_wbflush` (`kernel.o`, address `0x13e0`, 16 bytes): executes `sync`, then loads the 64-bit word at
  `0xb4000000`, the CRIME identification register, and returns it in v0. Established for the instructions. Inferred:
  the load is the read that completes outstanding uncached writes.
- `ecc_disable` (`kernel.o`, address `0x9260`, 12 bytes): stores a 64-bit zero to address 0xb4000200, which is the
  CRIME register at offset 0x200. Established.

### Serial and EDID routines (`crime_i2c.o`, `crime_init.o`)

- `i2_start_addr` (`crime.a(crime_i2c.o)`, address `0x1bec`, 76 bytes): calls `i2_start` and then `i2_sendbyte`, each
  with the caller's `a0`, `a1` and `a2`. Its return values are 0 and 1: it returns 1 when `i2_sendbyte` returns any
  nonzero value, and 0 when it returns 0. Established.
- `i2cfp_SetBit` (`crime.a(crime_i2c.o)`, address `0x410c`, 76 bytes): calls `i2cfp_PortWrite` with the caller's `a0`,
  port `0x70` and the value `0xef` when `a1` is nonzero or `0xe7` when it is zero. The two values differ only in bit 3,
  so bit 3 is set or cleared. It stores 1 or 0 to the small-data word at gp offset -30708 before the call, and returns
  what `i2cfp_PortWrite` returns. Established.
- `crime_EdidCksum` (`crime.a(crime_i2c.o)`, address `0x70c`, 76 bytes): sums the 128 bytes at `a0` with 8-bit
  wraparound and returns the low byte of the sum. Established.
- `sgiEdid` (`crime.a(crime_i2c.o)`, address `0x7e8`, 56 bytes): returns 1 when byte 8 of the block at `a0` is `0x4c` and
  byte 9 is `0xf8` or `0xe9`, otherwise 0. Established for the tests. Inferred: bytes 8 and 9 are the manufacturer
  identifier of the public EDID layout.
- `crimeProbe` (`crime.a(crime_init.o)`, address `0x44`, 68 bytes): reads the 64-bit word at address 0xb4000000 and
  keeps its low byte. It returns 0 for `0xa0` and for any byte whose high nibble is not `0xa`, and 1 for the other bytes whose high
  nibble is `0xa`, which are `0xa1` to `0xaf`. Established.

### Tile bookkeeping (`crime.a(crime_db.o)`)

Both routines take a tile record in `a0`. The word at +8 of the record points to a table of 16-bit entries, one per
tile index, and the word at +4 counts the tiles the record holds.

- `crmAddBackTiles` (`crime.a(crime_db.o)`, address `0x0`, 252 bytes): with a count of zero it skips the allocation and
  only does the counter update. Otherwise it fills a stack buffer of 16-bit values through `crmAllocTiles`, with the
  count, the word at +12 of the record and 3 as its arguments, and returns 1 when that call is nonzero. On success it
  adds the count to the two 16-bit counters at `crm_tileusage`+2 and +6. For each of the count bytes at `a2`, it
  stores the next buffer value at the table entry the byte indexes. It then adds the count to the word at +4 of the
  record, stores the return of `crmNextIncarnation` at +16, and returns 0. Established for the sequence. Inferred: the
  table holds the per-tile state and the byte array holds the tile indices being returned.
- `crmSubtractBackTiles` (`crime.a(crime_db.o)`, address `0xfc`, 220 bytes): allocates a buffer of two bytes per
  requested tile with `kern_malloc`. For each byte at `a2` it reads the table entry that byte indexes; a nonzero entry
  is copied into the buffer, cleared in the table, and counted. When that number is nonzero it subtracts it from
  the word at +4 of the record, calls `crmNextIncarnation`, and calls `crmFreeTiles` with the buffer, the number, the
  word at +12 and the byte at +21 of the record. The return of `crmFreeTiles` goes to +16. It frees the buffer with
  `kern_free` and returns whatever `kern_free` leaves in v0. Established for the sequence. Inferred: the routine gives
  back the tiles that a previous add took, the inverse of `crmAddBackTiles`.

## Open

See [questions/README.md](../../questions/README.md): the identification upper word, the status register location on
CRIME 1.5, the write-error questions above, the unreached registers (refresh counter, replacement select, JUICE field,
watchdog), the PROM's indexed sizing loops (the census records only the bases) and the diagnostic's stripped CRIME
routines (the census names them by address only).

## Behaviour checklist

The deep behaviour of the registers, the rendering engine and the memory controller is in the [crime repository](https://github.com/jamesbraid/crime), which owns the register map; this page holds the IRIX 6.5.30 evidence and what the specification says of the controller.

| Section | Answer |
|---|---|
| register map | [Register inventory](#register-inventory) |
| reset values | [Reset expectations](#reset-expectations) |
| bring-up sequence | [Access sequences](#access-sequences) |
| interrupts | [Interrupt registers](#interrupt-registers-0x10-to-0x28) |
| DMA and descriptor formats | [DMA, banks and descriptors](#dma-banks-and-descriptors) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error registers](#error-registers) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Against the public drivers](#against-the-public-drivers-reported-after-the-reading-above) |
| pixel formats and arithmetic | [Rendering engine registers](#rendering-engine-registers-pixel-pipeline-first-group) |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | None documented: the specification has no errata list and no revision notes beyond the 1.1 differences ([Revision differences](#revision-differences)); the conflicts with shipped code are in [Against the published specification](#against-the-published-specification), and the driver-side variants (control bits chosen by processor, status layout chosen by revision) are in [CPU interface control](#cpu-interface-control-0x8) and [CPU error status](#cpu-error-status-0x48-and-address-0x40) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 5fc579d8fb4f on 2026-12-25: 4 gaps fixed, 13 hardware-only, 12 model approximations listed below.

- The software interrupt register accepts only bits 29:28 (30:28 in the legacy profile); the specification makes bits 31:30, 29:28 and 24:0 writable.
- The legacy profile latches hardware interrupt bit 31 where the specification latches bit 30.
- The legacy profile, which the `o2` machine fits, ORs every enabled cause into processor line IP2, where the specification groups them onto IP2 to IP6.
- No CPU access sets hardware interrupt bits 20 or 21 or the CPU error registers, so IRIX's bad-address probes (which test bits 21, 20 and 7 of `0x28`) never see a failure from CRIME.
- The memory error status sets only bits 25 and 26, none of the client, multiple-error or ECC bits; a write of zero is refused, ignored or honoured depending on profile.
- The control register reads `0x120` (1.5 profile) or `0x100` (legacy), so the coherent-read limit reads 001 or 000 where the reset is 001, and a write that sets bit 11 with any other bit is refused.
- The watchdog is not modelled and reads zero.
- Eight-bank profile: a bank with no backing reads zero and drops writes (a real empty bank's answer is unknown), and a 128 MiB bank set to 16 Mbit geometry (bit 8 clear) faults.
- ECC is not modelled: `0x200` keeps only the enable bit under the transfer engine and otherwise reads zero, `0x260` and `0x268` read zero or are unsupported, and `0x270` holds only the stored replacement byte.
- The timer counts virtual time, or the first vCPU thread's CPU time with `x-timer-clock=cpu-time`.
- The default drawing engine raises none of the rendering engine's interrupts (bits 27:22); `x-engine=iris` raises only the idle and empty edges.
- The rendering and memory transfer engines execute only a subset of the drawing and transfer modes and fail the access for the rest; without the functional transfer engine their pages are not decoded.
