# PIC1: the R3000 Indigo's processor interface controller

Also known as: the R3000 Indigo PIC, IP12 processor interface controller, HP-1 board U76, Personal IRIS 4D/30 and 4D/35 PIC.

PIC1 is the one chip that sits between the R3000, the main-memory banks and the GIO32 bus on the first-generation Indigo CPU board and on the Personal IRIS 4D/30 and 4D/35
board that shares its design (the IP12 family). It takes the place of the MC of the R4000 Indigo: it decodes memory, sizes banks, generates the DRAM addresses, checks and reports
parity, arbitrates the GIO bus, runs the graphics DMA and raises the bus-error interrupt. This is not the Altix PCI bridge (`devices/pic`). The register list, with grades and what a
register-contract test can check, is [`registers.toml`](registers.toml); the generated reference is `registers.md`. The board it lives on is [platforms/ip12](../../platforms/ip12/README.md).

Provenance tags: **[binary]** a shipped binary read here (the PROM, the IRIX 5.3 R3000-board objects, its field diagnostic) or the shipped IRIX 5.3 header for the board;
**[public]** a published document or a public driver (the HP-1 schematic, the GIO specification, NetBSD); **[source]** public IRIX source: none for this chip (the public 6.5.7 tree has
no directory for this board; the only names in it that mention the board are an NVRAM file and two network option files, none read). Grades follow [AGENTS.md](../../AGENTS.md). The shipped header
(below) names every register and most bits, so most of the map is **established**: a name from the header plus agreeing code. Nothing was measured on a board.

## Sources

| Source | What it gives | Identity |
|---|---|---|
| IRIX 5.3 install media, subsystem `eoe1.sw.unix`, files `usr/include/sys/IP12.h` (revision 1.53) and `IP12addrs.h` (revision 1.5) | the board's register and bit names for PIC1, INT2 and HPC1, the VME windows, board id decode, and the physical memory layout. Shipped with the OS. [binary] | disc image sha256 `a194caea...a8cad`; `IP12.h` sha256 `beb33e52...23078` |
| the same media, files `usr/cpu/sysgen/IP12boot/*` | `kernel.o`, `gr1.a`, `gr2.a`, `lg1.a` (with their DMA objects), `hpcplp.o`, `wd93.o`: the only shipped IRIX code for this board. ECOFF with symbols. [binary] | `kernel.o` sha256 `ca2ef95b...d19b9` |
| the same media, `stand/ide` built from `IP12diags` | stripped ECOFF programs; the Indigo one is `hw_field.ide` (package entry `ide.CPUBOARD=IP12+GFXBOARD=LIGHT+GFXBOARD=EXPRESS`), the Personal IRIS one `mg_field.ide`. They test PIC1 directly: register patterns, parity, DMA, memory banks. [binary] | `hw_field.ide` sha256 `5979f153...3ff4c`, `mg_field.ide` sha256 `f75b7ca5...36843` |
| PROM 4.0.1 Rev C, part 070-8088-xxx, 256 KiB | the start-up code. [binary] | `.bin` sha256 `00b95651...54c01`; its `.u56` twin is the same data with every byte pair swapped |
| PROM 4.0.1 Rev D, part 070-8088-002, 256 KiB | the same constants and probe loop at shifted addresses; the access counts differ (`sysid` 8 in Rev C, 7 in Rev D), so the rest is not compared instruction by instruction (below). [binary] | only a `.u56` dump is held; swapped, sha256 `3d1abc6a...da294` |
| PROM 070-8086-002, "Rev C GR1/GR2/LG1, Feb 14 1992" | a 512 KiB file whose first 256 KiB is a PROM of the same family (the rest is mostly erased); its PIC1 accesses differ from Rev C's (see the bring-up sequence). [binary] | sha256 `5fdc6b65...f6659` |
| HP-1 CPU board schematic 032-8044-003, revision C, 31 Oct 1991 | sheet 8 is PIC1 (U76) pin by pin; sheets 3, 6, 7, 9 to 13, 16, 21, 22 for what it connects to. [public] | |
| GIO bus specification 1.1, chapter 2 (6 May 1992) | the two slot configuration registers (2.11.2), the PIC as the GIO arbiter (2.1, 2.12). [public] | |
| NetBSD sgimips `dev/picreg.h`, `dev/pic.c`, `sgimips/machdep.c`, `sgimips/arcemu.c` (checkout 07004b2a) | register and bit names, defaults, board-id decode, observed hardware quirks. [public] | |

**Status of the shipped headers.** `IP12.h` and `IP12addrs.h` are installed with the base operating system (subsystem `eoe1.sw.unix`, under `usr/include/sys`), so they are shipped, not unreleased. Both carry an SGI copyright notice that calls the text
unpublished proprietary information. Treat them like a shipped binary: register and bit names, values and the structure layout are citable as the software's own expectation (a QEMU page may name `CONFIG_*`-style
bits and offsets and cite "IRIX 5.3 `IP12.h` rev 1.53"); their comments and layout are not to be copied, and the one comment that the code contradicts (sysid bit 0) is recorded as such. A fact that rests on the
header alone, with no shipped code using it and a public driver disagreeing, is not settled by the header (sysid bit 5 below).

The 4.0.1C PROM addresses below are Rev C (`070-8088-xxx`). The kernel addresses are `.text` offsets in `kernel.o` as the object is linked (virtual address minus `0x10000000`). The
diagnostic addresses are virtual addresses in `hw_field.ide`.

## What the board wires to it (schematic sheet 8) [public]

PIC1 is one gate-array part, U76, with these groups of pins. This is the only source of its interface.

- CPU side: `CPU.D0..31` (data), `CPU.A0..11` and `CPU.TAG12..31`, `CPU.TAGV` (the cache-tag bus carries the upper address, so the R3000 presents a 32-bit physical address as A0 to A11
  plus the tag), the R3000 access type (`ACCTYP0..2`), memory read and write strobes, `CPU.IRD`, `CPU.SYSOUT`, `CPU.RDBUSY`, `CPU.WRBUSY`, `CPCOND0`, `/CPU.BUSERROR`, `CPU.FPPRES-`
  (from the R3010), `CPU.3WAY`, `CPU.PIC.INT` (the pin is named `CPU.INT5`), `CPU.INTG` and `CPU.LATCHEN`.
- Memory side: `DDM.A0..A8` (row and column address) and `DDM.A21..A25` (the high address bits the SIMMs take), `DDM.BANK0..BANK3` (only the first three reach a socket), `DDM.BYTE0..3`,
  parity bits `DATAP0..3`, `DDM.CPUGNT`. Sheet 9 buffers the address lines into two copies (`A` and `B`) for the two halves of the sockets; sheets 10 to 12 are four SIMM sockets per bank,
  each socket one byte lane plus its parity bit (a note says the parity bits are little-endian to match MIPS notation).
- GIO side: `GIO.AD0..31`, `GIO.AS`, `GIO.READ`, `GIO.MASDLY`, `GIO.SLVDLY`, `GIO.RESET`, the three bus-request lines (`GIO.BREQ0`, `BREQ1`, `HPC.BREQ`), the three grants (`SLOT0.BGNT`, `SLOT1.BGNT`,
  `HPC1.BGNT`), `GIO.BPRE`, `GIO.RESETOUT`, `GIO.CLK`, a fast GIO clock input, and the graphics-slot signals `GFX.GRXDLY`, `GFX.DMASYNC`, `GFX.GFX2PIC`, `GFX.PIC2GFX`, `GFX.RST` and `GFX.STB`.
  The pin list has no request line for the graphics board, so PIC1 arbitrates the two option slots and the HPC1, runs the graphics reset line, and has a dedicated two-wire handshake with
  the graphics board for its DMA.
- VME: the Personal IRIS's VME interface (`VME.AS`, `DS0`, `DS1`, `WRITE`, `BG3IN`, ... and outputs such as `/VME.DTACKOUT`, `/VME.BERROUT`), pulled up or left open on the Indigo, which has no VME. The
  VME-only parts of the register map (the SYSRESET, arbiter and read-modify-write items, `parity_error.vme`) belong to the 4D/3x use.
- Which board pins feed the `mode` straps and the `sysid` revision and strap bits is unknown: the schematic's printed pin list for U76 (sheets 3 and 8, not held in this checkout) is the route, and a probe of the pins on a board would settle it.
- Not PIC1: sheet 6 ("DBC" in the table of contents, "Cache Parity Debugger" on the sheet) is two DBG2 parts marked "not stuffed". There is no separate data buffer controller on this board.
  Sheet 7 is a set of FCT373 latches, the "read buffer" between the GIO data bus and the CPU, enabled by `CPU.LATCHEN` from PIC1 and `CPU.XEN-` from the CPU.

## Register map

Physical `0x1fa00000` plus the offset; every register is a 32-bit word. Where the text below writes `+0x200`, `+0x204`, `+0x208` or `+0x210` (kernel, NetBSD and header style) the base is `0x1fa10000`, so these are table offsets `0x10200`, `0x10204`, `0x10208` and `0x10210`. The accesses found in shipped code are words, except a byte store of zero to the first lane of `parity_clear` (`+0x210`, in `dobuserre` at `0x3600` and `wd93dma_flush` at `0x45e0` of `kernel.o`), the PROM's byte read of `dabr` and the byte read of `vme_rmw`. Whether the chip decodes the lane (clearing only that byte) or any store to the word clears the three latched error registers is **unknown**; the kernel relies on the byte store clearing them (software expectation), and a model that merges the narrow store into the word or treats any width as a clear gives the same result for a store of zero. [registers.toml](registers.toml) carries the fields. Header column: the register is in the shipped header (`IP12.h`) with the name given.

| Offset | Name | Access | What | Grade |
|---|---|---|---|---|
| `0x00000` | `cpuctrl` | rw | board control: refresh, endianness, refill, graphics DMA interrupt and sync, VME bits, parity enable and write-bad-parity, watchdog, graphics reset | established (software expectation: all sixteen bits named by the header; PROM, kernel and diagnostic use most) |
| `0x00004` | `mode` | r | reset-configuration straps: block sizes, streaming, no-cache, store-partial, bus drive | established (software expectation, read-only) |
| `0x00008` | `sysid` | r | FPPRES- pin (set means no FPU), graphics DMA error and done, VME read-modify-write, chip revision | established (software expectation: bit 0 sense from kernel and diagnostic; bit 5 from the header alone) |
| `0x10000`, `0x10004` | `memcfg0`, `memcfg1` | rw | four 16-bit bank descriptors | established (software expectation) |
| `0x10100` | `refresh_timer` | w | write-only refresh timer | inferred (header: write-only; unused by held code) |
| `0x10200` | `parity_error` | r | who and which byte lane | established (software expectation) |
| `0x10204`, `0x10208` | `parity_addr_cpu`, `parity_addr_dma` | r | latched addresses | inferred (unit disputed) |
| `0x10210` | `parity_clear` | w | clears the three above | established (software expectation) |
| `0x20000`, `0x20004` | `gio_slot0`, `gio_slot1` | rw | slave-only (bit 0), long-burst (bit 1) | established (software expectation) |
| `0x20008`, `0x2000c` | `gio_burst`, `gio_delay` | rw | burst and bus-grant periods, 150 ns units | established (software expectation) |
| `0x70000`, `0x80000`-`0x8000c` | `tw_trig`, `tw_status`, `tw_start`, `tw_mask`, `tw_subs` | w, r, r, rw, rw | the header's "three-way transfer" | inferred (names from the header; behaviour unknown) |
| `0x90000` | `vme_rmw` | r (byte) | next read and write become one locked cycle | established (software expectation) |
| `0xa0000` | `dabr` | rw | physical address of the first DMA descriptor | established (software expectation) |
| `0xa0004`-`0xa0014` | `gdma_bufadr`, `gdma_buflen`, `gdma_dest`, `gdma_stride`, `gdma_nextdesc` | r | the descriptor as the chip holds it | inferred (read-only per header; no held code reads them) |
| `0xa0100` | `gdma_start` | w | start the DMA | established (software expectation) |

The Grade column is the `registers.toml` grade, followed by the evidence class in the six-rating scheme. "Established" here means a name from the shipped header agreeing with shipped code read in full, which in the six-rating scheme is a software expectation: nothing was measured on a board. Inferred rows are inferred in both places. Bit 5 of `sysid` (`vme_rmw`) rests on the header alone, and NetBSD puts it at bit 4, so `registers.toml` grades that bit inferred.

`cpuctrl` bits the table does not spell out, as software uses them (software expectation, read in the objects named): bit 4 (`gdma_intr`) is set, with bit 0, only by the field diagnostic's graphics DMA test; bit 5 (`gdma_sync`) is set or cleared by the PROM and cleared at the end of `lg1_init`; bit 6 (`fast_refresh`) is set by the PROM for `sysid.rev` 2 and by `lg1_init` for `rev` 2 or later when fewer than two LG1 boards are present (cleared when there are two or more); bit 13 (`wpr`) is set only by the diagnostic's parity test in the code read. The diagnostic readings are from the 2026-11-28 pass; its image is not re-read since.

NetBSD maps `0x20010` bytes at the base and the diagnostics touch `0xa0100`, so the chip decodes at least up to there. What an access to an unlisted offset does is **unknown**; a read of one on a board, or the chip's data sheet, would settle it.
The header lists `PCON_PARITY` ("cache parity error") as bit 0 of INT2's port configuration register, which is an INT2 bit and not PIC1's; the schematic's `CPU.PIC.INT` is the only PIC1 interrupt output other than `CPU.INTG`.

## Bring-up as the PROM does it [binary]

A model must give this sequence its expected answers. Rev C addresses:

1. `0xbfc00200`: Status is set to BEV only. The PROM writes `0xf` to `0x1faa0000` (`dabr`) and reads the first byte back; zero lets it continue, anything else sends it to a loop that stores `0x200`
   (SYSRESET) to `cpuctrl` at `0xbfc0023c`, then spins on a branch to itself at `0xbfc00244`, forever. Why it does this is **unknown**; a plain register that stores `0xf` and reads zero in the top byte passes.
2. `parity_clear` ← 0, dummy read of `cpuctrl`; `cpuctrl` ← `0x0c00` (parity read check and slave accesses on, graphics reset low); dummy read; `parity_clear` ← 0 again.
3. Read `cpuctrl` (`0xbfc00284`), OR in `0x0e` (bits 1, 2, 3); read `sysid` (`0xbfc002a4`, field `rev`) and the INT2 local 1 status (`0x1fb801cb`, bit 1); OR in `0x100` if that INT2 bit is clear and
   `0x01` if `rev` is non-zero; store. Wait about 50 loop rounds.
4. `0xbfc00730`: `memcfg0` ← `0x0f000f10`, `memcfg1` ← `0x0f200f30`, each followed by a dummy read of `cpuctrl`; clear `cpuctrl` bit 10.
5. For each of the four banks: probe at `0xa0000000 + bank * 64 MiB` (see "Memory sizing"); on a size, write that bank's half (`0xbfc00af4`); on an absent or bad bank write `0x3f` to its half.
6. `0xbfc00b30`: place the banks, largest first, from physical 0 (see below). Then a read of both configuration words finds the top of memory (`0xbfc00c7c`).
7. A memory data and address test over the whole size (`0xbfc02f40`); then `cpuctrl` bit 10 set again, dummy read. The first 64 bytes of RAM are cleared and a short routine is copied to RAM at `0xa0000000`
   that clears `0xa0380000` to `0xa0400000` (the PROM's work area) before returning.
8. Later, `gio_burst` ← 1 and `gio_delay` ← `0xf2` (`0xbfc00f1c`), then a refresh-speed bit chosen by `rev`: 1 sets bit 7, 2 sets bit 6 (`0xbfc00f5c`, `0xbfc00f78`). The VME arbiter bit is cleared on the Indigo
   (`0xbfc0a76c`) and `cpuctrl` bit 10 is set once more (`0xbfc0a7e0`).
9. Graphics: `cpuctrl` bit 15 low, a delay (5 µs at `0xbfc05f30`, 10 µs at `0xbfc1faa0`), bit 15 high.
10. Graphics DMA (`0xbfc06e64`): address & `0x1fffffff` to `dabr`, zero to `gdma_start`, poll `sysid` bit 3.

The Rev D image carries the same constants (`0x3c020f00`/`0x34420f10` for the first bank word, the `0x3366cc99` probe pattern, the `0xc00` store) at shifted addresses; its probe loop was read and is the same as Rev C's. The 070-8086-002 image carries the same constants, but its bring-up does not match Rev C's: it has no `dabr` access at `0xbfc00200`-`0xbfc002a0`, and it starts with a `parity_clear` store and then the `0xc00` store. The three images
do not make identical accesses: a scan of `0x1fa0xxxx` immediates finds a `sysid` access count of 8 (Rev C), 7 (Rev D) and 8 (070-8086-002), so the rest was not compared instruction by instruction.

## Memory banks and sizing

**Encoding [binary, software expectation].** Each bank has a 16-bit descriptor. Bank 0 is the high half of `memcfg0`, bank 1 its low half, bank 2 the high half of `memcfg1`, bank 3 its low half (kernel helper at
`0x240c`, PROM routines `0xbfc00c28` and `0xbfc00bd8`). Within a half: bits 5:0 are the base address in 4 MiB units (physical base = field << 22), bits 11:8 the size minus one in 4 MiB units (size =
(field + 1) << 22; the header lists 4, 8, 16, 32 and 64 MiB as codes 0, 1, 3, 7 and 0xf). A half equal to `0x003f` means no memory, the header's "bad module" word. The kernel (`addr_to_bank 0x24e8`,
`szmem 0x257c`, the helpers at `0x2444` and `0x2468`) also treats any bank except 0 whose base equals bank 0's as empty, and stops summing when the total reaches its limit. NetBSD's `PIC_MEMCFG_*`
macros give the same arithmetic [public].

**Probe [binary, software expectation].** The PROM first maps all four banks at 64 MiB each. Then for each bank it writes `0x3366cc99` at the bank base and zero at +4 and +8, and reads the base back; a mismatch means
no memory and returns zero (`0xbfc00a10`). Otherwise it writes `0xcc993366` at base + 4 MiB, + 8 MiB, + 16 MiB, + 32 MiB in turn and checks after each that the base still holds the first pattern and the new
address the second; the first failure (a wrap onto the base) returns that offset >> 22 as the size in 4 MiB units, and a bank that passes all four returns 8 (32 MiB). So the Rev C PROM cannot tell a 32 MiB bank from
a 64 MiB one and reports 32 MiB at most. A second routine (`0xbfc02e50`, `0xbfc00aa0`) checks each of the four byte lanes of the bank separately and names a failing SIMM `A1` to `D4` (bank letter, lane digit; see
`parity_error`); a bank with a failing lane is written as absent. The size field written back is (units - 1) << 8.

**Placement [binary, software expectation].** `0xbfc00b30` places banks from physical 0 in order of decreasing size: it walks sizes 64, 32, 16, 8, 4 MiB; for each size, every bank of that size gets the next base,
and the base advances by the size. Absent banks keep `0x3f`. So memory is contiguous from 0, largest bank first. `0xbfc00c7c` then reads both words and returns the highest base plus size as the memory top.
The PROM keeps its stack and data at physical `0x380000` to `0x3fffff` (the header's memory layout agrees). The IRIX 5.3 kernel only reads the registers (`szmem`); it never rewrites them.

**Boards.** Three sockets of banks are wired (sheets 10 to 12): up to 96 MiB with 32 MiB banks [public: schematic sheets; the 32 MiB limit is the PROM's]. Bank 3 exists in PIC1's registers, in the PROM's sizing
loop and in the diagnostic's four-bank pictures, but no socket answers its select.

## Parity and errors

- Parity is one bit per byte lane, generated and checked by PIC1 (`DATAP0..3`). `cpuctrl.mpr` enables checking of memory reads; the PROM turns it off while it writes memory that has never been written (RAM comes
  up with random parity), tests all of memory, then turns it on. `cpuctrl.wpr` makes the next write carry bad parity (diagnostic function `0x800bcd90`). [binary]
- An error latches `parity_error` (who: `gdma`, `dma`, `cpu`, `vme`; which byte lane: bits 7:4 are bytes 3 to 0 and give the SIMM digits 1 to 4), `parity_addr_cpu` and `parity_addr_dma`. The IRIX handler reads
  all three in the order `0x204`, `0x200`, `0x208`, then stores a **byte** zero to `parity_clear` (`dobuserre 0x35c4`), prints which SIMM failed from the lane bit and the bank that contains the address, and for a user process sends SIGBUS. [binary]
- Two paths reach the CPU. A synchronous bus error exception (the R3000's bus-error vector, driven by `/CPU.BUSERROR`) enters the kernel's trap handler through `VEC_dbe` and `VEC_ibe`; `dobuserr` and
  `idle_err` call `dobuserre`, but the call from the trap handler itself was not traced. An asynchronous report (a DMA or write error) is `CPU.PIC.INT`, which INT2 takes on its `CPUIR5` input (schematic sheet 21) and
  the kernel's interrupt dispatch table binds to Cause bit 15 and `buserror_intr` (table at `.data+0x70`, [binary]); that INT2 passes `CPUIR5` straight to the CPU's interrupt 5 is **inferred** from the names.
- The kernel's `badaddr`, `wbadaddr` and their `_val` forms clear `parity_clear`, flush with a dummy read of `cpuctrl`, run an access twice under a no-fault flag, each followed by a dummy read of `cpuctrl`, and then test Cause bit 15 (the INT5 line); a set bit sends the probe to its failure path (`badaddr` at `0x876c`, `badaddr_val` at `0x8838`, symbol table of the kernel object, both read in full). So a read of an absent GIO address must raise INT5 as well as, or instead of, a bus error exception. NetBSD says the board
  does not reliably report bad addresses: about 1.8 per cent of probes of an absent address returned good, never the other way, so it repeats each probe 100 times. [public, observed by NetBSD's author]
- NetBSD's `pic_bus_reset` stores zero to `+0x200` (`parity_error`, read-only in the header), although its own header defines the clear register at `+0x210` and nothing else uses that name; the header, the IRIX kernel, the PROM and the diagnostic all clear through `+0x210`, so the NetBSD store is most likely a slip (inferred; not tested on a board).
- A kernel routine waits for INT5: it writes zero to `parity_clear` and to an HPC1 register byte (`0x1fb800c3`, the endian byte), then polls Cause bit 15 for up to 100 rounds (`0x2794`, used by `set_endianness`). It
  is how the kernel finds out whether the HPC1 has an endian register: an HPC1 without one answers with a bus error. [binary; the conclusion is inferred]
- What an access to an address nothing decodes returns: see [the next section](#what-an-access-to-nothing-returns).

## What an access to nothing returns

Three cases, graded separately. None was measured on a board; the first two come from how shipped code probes, the third from the PROM surviving its memory probe. Offsets are `kernel.o` `.text` offsets and Rev C PROM addresses.

**A read of an absent GIO address (an empty option slot, an unused HPC1 offset) [binary, software expectation that INT5 is raised; inferred that a synchronous bus error usually accompanies it].** The IRIX probe `badaddr` (`0x876c`) and its `_val` form (`0x8838`) set Status to 0 first, so INT5 is polled and never taken as an interrupt. Each of two
rounds writes zero to `parity_clear`, does a dummy read of `cpuctrl`, sets the kernel's no-fault flag, performs the access, and does another dummy read. After the second round it tests Cause bit 15 (INT5): set means the address is bad, and the failure path writes zero to `parity_clear` again, reads `cpuctrl` and returns 1.
The IRIX probe does not look at a bus error exception. The public NetBSD kernel's generic probe (`badaddr` in `sys/arch/mips/mips/copy.S`) relies on the exception alone, and a comment in its sgimips `machdep.c` says about 1.8 per cent of probes of an absent address on an IP12 raised nothing, with no false positives, which is why it repeats each probe 100 times [public]. So
such reads raise INT5 every time and the synchronous bus error exception (the R3000's data bus error, Cause code 7) most of the time. A model that raises INT5 and the exception on every such read passes both kernels; INT5 alone passes IRIX only; the exception alone fails IRIX.

**A write to an absent address [binary, software expectation that INT5 is the report; unknown whether any exception comes].** `wbadaddr` (`0x890c`) and `wbadaddr_val` (`0x89e4`) do one round of the same sequence with a store, and drain the CPU's write buffer with a read of kseg1 address `0xa0000000` (physical 0) before they test INT5, so the error is reported late and asynchronously.
`set_endianness` (`0x282c`) uses the same signal to find out whether an HPC1 has the endian byte at `+0xc3`: it stores there, then polls Cause bit 15 up to 100 times. INT5 stays pending until a write to `parity_clear` (each probe clears it before and after; **inferred** from that pattern and from the poll loop spanning a delay, not from a read of the line's source).

**Re-checked 2026-11-27 and 2026-11-28 against the PROM images (the second pass read the Rev C routines named here from first to last instruction): the PROM does test INT5, in its interrupt diagnostic and its exception report, and still nothing settles the first two cases.** The Rev C interrupt controller diagnostic (`0xbfc03b50`) masks the CPU interrupts, clears the two software Cause bits and fails if `Cause & 0x9f00` is nonzero, which includes bit 15 (INT5); the exception dispatcher (`0xbfc1f764`) also tests it. Between the board probes and that diagnostic only the guarded GR2 read clears the PIC1 error, and only with `console` set to `g`; a pending INT5 from the last LG1 head read would still reach the diagnostic. The probes of an absent LG1 head read only a value, so a PIC1 that raised INT5 for them would fail the diagnostic on every one-head board: see [the IP12 page](../../platforms/ip12/README.md#graphics-probes-in-prom-rev-c-and-the-interrupt-diagnostic). The Rev C `parity_clear` stores are at `0xbfc00250`, `0xbfc00274`, `0xbfc00408`, `0xbfc01178`, `0xbfc0ea64` (exception entry), `0xbfc0f868`, `0xbfc1f85c`, `0xbfc21218` and `0xbfc21348` (the guarded access helpers), each followed by a dummy `cpuctrl` read or inside the exception path. The guarded helpers treat a data bus error or an INT5 within 10 microseconds of the access (Status.IM15 is on) as "absent", so for the GR2 slot the PROM expects either. So whether an absent read also raises the data bus error exception stays inferred from NetBSD, whether an absent write raises one stays unknown (a probe of an empty GIO slot on a board with a bus-error handler installed, recording Cause after one read and one write, would settle both), and INT5 stays software expectation for both only from the IRIX probes; for the graphics window alone the PROM constrains the answer (no INT5, no exception for the LG1 head probes, **inferred**). Reset values: still none read before written in any image (the first reads are the same dummy `cpuctrl` reads), so they stay **unknown** for every revision and a model may start every register at zero.

**A read or write to a memory bank window with no memory behind it [inferred].** During sizing the PROM maps all four banks as 64 MiB windows (see [Memory banks and sizing](#memory-banks-and-sizing)) and accesses unpopulated ones. It does so on the cold-start path with Status at BEV only and its early fault handler installed (`$fp` set at `0xbfc002fc`, handler
`0xbfc025e0`), which prints `Exception at:` with EPC, Cause, Status, BadVAddr, `parity_error` and the INT2 status bytes and then spins forever. Every board has an absent window (bank 3 has no socket) and boards with empty sockets boot, so an absent bank raises **no synchronous exception**: it reads back something other than the pattern. The probe writes the pattern, then zero at `+4` and zero at `+8`, and only then reads the base (`0xbfc00a10`),
the order that defeats a floating bus holding the last value written (the board has a latch between the GIO data bus and the CPU, schematic sheet 7). A model may return zero, or the last data written, for such a read; it must not return the pattern or raise a bus error.

**A graphics DMA whose target answers nothing [unknown].** Every shipped DMA aims at a board the driver has already probed, so no held code makes one, and the header names `sysid` bit 2 the graphics DMA error without saying which conditions set it. Whether the chain stops, whether `sysid` bit 2 or bit 3 or `parity_error` changes, and whether INT5 is raised are unknown. A model that stops the chain and sets bit 2 is making a choice (approximation, no hardware evidence). A DMA to an empty graphics slot on a board, with `sysid` and `parity_error` read afterwards, would settle it.

An access to an unlisted offset inside the register page (above `0x20010`, which NetBSD maps, up to `0xa0100`) is **unknown**.

## GIO arbitration and timing

- `gio_slot0` and `gio_slot1` are the registers the GIO specification names as the slots' configuration registers (physical `0x1fa20000` and `0x1fa20004`, 2.11.2). The diagnostic's pattern test proves bits 1:0
  are implemented and read back and the rest are not; the kernel's `setgioconfig` stores its argument unchanged. The header's flag values make bit 0 "slave only" and bit 1 "long burst device", which NetBSD and
  the specification's own `setgioconfig` description repeat; the specification's register figure 2-15 (chapter 2, section 2.11.2, page 2-14, 6 May 1992) gives bit 1 the reverse sense (1 is real-time, 0 long-burst), shows bit 0 as unused and has no slave-only bit, while its own `setgioconfig` text (the `GIO_CONFIG_LONG` and `GIO_CONFIG_SLAVE` flags) agrees with the header. So the figure is the odd one out and the header's sense is used (software expectation; the specification is a draft). [binary, public]
- `gio_burst` and `gio_delay` are single bytes in units of 150 ns: the header says the period is about the complement of the byte times 150 ns, 38.4 µs for the default burst of 1 and 2 µs for the default delay `0xf2`.
  The PROM writes those defaults. The kernel, on every interrupt entry, writes `i_dma_burst` and `i_dma_delay` and, when it returns to a normal context, `dma_burst` (initial `0x5f`) and `dma_delay` (initial
  `0xf0`); the diagnostic writes `0xfd` to both. On a VME-only board (board id bit 15 clear and revision 7 or more, the kernel's `is_vip12`) the interrupt-entry delay is `0xaf`. (`mlreset` copies `dma_delay`, not `dma_burst`, into `i_dma_burst`: the code is plain about it, whatever was
  intended.) The specification (2.6) says the delay register limits the CPU's time on the bus and the burst register that of every other long-burst master, and gives 2 microseconds and 38 microseconds as example values, which the two defaults match. What the arbiter does with the bytes beyond that, and the effect on a graphics DMA's speed, are **unknown**; a bus-timing measurement of a long transfer at two burst values would settle them. They must store and read back.
- The GIO specification says PIC timing needs about fifteen bus clocks for a single-word CPU read, and that a long burst read from memory takes seven clocks of RAS and CAS before the first word (2.12.1, 2.12.2). [public]
  GIO interrupts are not PIC1's: they go to INT2 ([platforms/ip12](../../platforms/ip12/README.md#interrupts)).
- `cpuctrl.fast_refresh` and `fast_refresh_old` are chosen by revision and, for the LG1 driver, by how many LG1 boards it found (see the register).

## Graphics DMA

PIC1 runs one DMA channel between memory and the graphics board; the HPC1 does the peripherals' DMA by itself. Software writes the **physical address of a descriptor array** to `dabr` and zero to `gdma_start`
([binary]: PROM `0xbfc06e64`, the GR2 `_Gr2DMAtrigger`, the LG1 `Lg1PixelDma`, the GR1 `Gr1PixelDma`, the diagnostic's "Pic1 DMA" and "Pic1 Stride DMA" tests). It then polls `sysid` bit 3, which sets when the chain ends (the PROM up to 100 times, `Lg1PixelDma` up to 50000 times and the GR2 trigger up to 500001 times, one microsecond apart; read in `light_dma.o` and `gr2_dma.o`),
and clears `parity_error` with `parity_clear`. The graphics board is told by `GFX.PIC2GFX` / `GFX.GFX2PIC` (schematic sheet 8); the driver also programs the board's own registers first. IRIX builds the descriptors in
kernel memory (`lg1mkudmada`, `lg1singlestride`, `lg1multistride`, `lg1stridemkudmada` and their GR1 and GR2 equivalents). A descriptor is five words, 20 bytes; the chip's read-only registers `gdma_bufadr` to
`gdma_nextdesc` (`0xa0004` to `0xa0014`) are named in the header in the same order, as the fields of the descriptor it is working on:

| Word | Content | Grade |
|---|---|---|
| 0 | physical address in memory, `(page frame << 12) | offset within page`; one descriptor per physical page, so a segment never crosses a page | software expectation (IRIX builder, header register order) |
| 1 | length and control: bits 11:0 byte count (IRIX), bits 13:12 mode (00 host to graphics, 10 graphics to host, 01 accumulate), bit 14 line increment, bit 15 last entry, bit 30 a whole 4096-byte page (used instead of a count), bit 31 stride increment | software expectation: positions and names of the modes and bits 14, 15, 30, 31 from the header (what bits 14 and 31 do is **inferred** from their names); the count in 11:0 and bit 30 in place of it from `lg1mkudmada` (read in full) |
| 2 | graphics-side address (a GIO address in the graphics slot, for example a bitplane or FIFO aperture) | software expectation |
| 3 | stride (upper half-word) and line count (lower half-word) | layout software expectation (the header's descriptor structure); `lg1multistride` stores the difference of its pitch and per-line count arguments and the line count minus one (at least zero); plain builders store zero in both; what the chip does with them: the host-side effect is software expectation as the diagnostic's expectation, see the paragraph below the table |
| 4 | physical address of the next descriptor, written into the previous descriptor as each is added | software expectation |

The IRIX builder keeps a descriptor from straddling a page boundary (`dmaerror`). The diagnostic's tests use a stride of `0x20` with count field 7 and two cases that set bits 31 and 14 (strides `0x80` and `0xf80`, line field 1). Which fields the chip reads
from memory and which it computes is **unknown**; no held code reads `gdma_bufadr` to `gdma_nextdesc`. The IRIX 6.5 MC has a different, older "virtual DMA" engine; this one is not that.

**Count, stride, line count, mode bits and the target path, read from the field diagnostic and the three graphics drivers (2026-11-28).** Sources, read from first to last instruction: in the IRIX 5.3 `hw_field.ide` named above the tests "pic1 dma W/R test" (`0x800ad230`) and "Stride DMA test" (`0x800ad990`); in the IP12 `lg1.a` all of `light_dma.o` (`lg1mkudmada` `0x24`, `lg1singlestride` `0x1c4`, `lg1multistride` `0x360`, `lg1stridemkudmada` `0x46c`, `Lg1PixelDma` `0x784`); in `gr2.a` `_Gr2multistride` (`0x10000334`), and, on 2026-11-29, in full `_Gr2mkudmada` (`gr2_dma.o` `0x10000024`), `_Gr2mkkdmada` (`gr2.o` `0x100009fc`), `_Gr2CXSaveRestore` (`gr2.o` `0x10000ba8`), `_Gr2DMAtrigger` (`gr2_dma.o` `0x10000a60`) and the PROM's builder at `0xbfc06d08`. The rest of `gr2.a`'s `_Gr2HtoLmkudmada` (`0x10000448`) was read only for its stride store, and the GR1 DMA objects were otherwise searched for flag constants. The diagnostic's "graphics dma channel registers data" and "LIGHT graphics DMA test" were not read. What follows is software expectation, not a chip measurement.

- **Zero count.** No shipped builder, and no default descriptor of the diagnostic, stores a zero count without bit 30. A full 4096-byte chunk is the only zero count: `lg1mkudmada` (`0x11c`) writes count 0 with bit 30 set when a chunk is exactly a page and a count otherwise (the GR2 kernel and user builders and the PROM's builder do the same, read in full; the GR1 builder carries the same bit-30 store, not read in full), so the chip must read bit 30 as "4096 bytes" regardless of bits 11:0 (**software expectation** as the drivers' expectation). A zero count without bit 30: **unknown**, never produced.
- **A transfer longer than a page is a chain, one descriptor per page.** The GR2 kernel-buffer builder (`_Gr2mkkdmada`), which the context save and restore use (`_Gr2CXSaveRestore`, whose save callers pass `GDMA_GTOH`, `0x2000`), the user-buffer builder (`_Gr2mkudmada`, which takes the physical pages from a page list) and the PROM's builder (`0xbfc06d08`) all cut the buffer at every 4096-byte physical page boundary, in 4 KiB steps. The first piece starts at the buffer's offset in its page and every later one at a page start. Word 0 is the physical address of the piece, word 1 its length ORed with the caller's mode bits (or, for exactly 4096 bytes, `GDMA_FULLPG` with a zero count), word 2 the board's DMA port (the physical address of `+0x6a068` in the board's window), word 3 zero (one line, no stride) and word 4 the physical address of the next descriptor. A 20-byte descriptor that would cross a page is skipped, so the next one starts one slot later (the PROM prints "Skipped one allocated descriptor array which crossed a page boundary"). After the loop `GDMA_LAST` (`0x8000`) is ORed into word 1 of the last descriptor; no other descriptor carries it. So a count field never exceeds 4095 and a buffer of n bytes at page offset o takes ceil((o + n) / 4096) descriptors: about 7 KB is two descriptors from a page-aligned buffer (one `GDMA_FULLPG`, one count with `GDMA_LAST`) and three from an unaligned one. The save buffers are sized at run time, not by a constant in the driver: the initial-state image takes four bytes times a word the board's microcode publishes at `+0xc08` (`kern_malloc`, any page offset), and the main context buffer is allocated page-aligned (`kvpalloc`). The 7 KB figure itself is not in any code read. The board's descriptor array is a 400-byte kernel allocation (`gr2_init`), 20 slots, and neither builder compares the chain length with it. **Software expectation** as the drivers' expectation.
- **Mode bits in use.** The drivers and the diagnostic use only host to graphics (`0`) and graphics to host (`0x2000`), the last-entry bit `0x8000` and bit 30. `Lg1PixelDma` picks the direction from bit 0 of the request flags (clear: `0x2000`) and calls the stride builder when bit 1 is set. Accumulate (`0x1000`), line increment (`0x4000`) and stride increment (`0x80000000`) are set by no driver; only the diagnostic's second and third stride tests set the last two (word 1 `0x8f80c080` out and `0x8f80e080` back, with bits 27:23 also set, which no header name covers). What those bits and fields do: **unknown**; the tests compare only the first `0x80` bytes of each line against the source and so do not discriminate them.
- **Stride and line count.** Word 3 is a signed 16-bit stride in the upper half and `lines - 1` in the lower (a plain descriptor stores zero in both, one line). The diagnostic's first stride test builds one descriptor with count `0x20`, stride `0x20`, line field 7 and target `0x1f06c600` (GR2 slot base plus `0x6c600`), reads back `0x100` contiguous bytes from the same target with a plain descriptor (`0xa100`), and expects the readback to equal the source with `0x20` bytes skipped after every eight words. So per line the chip takes `count` bytes from the host buffer, advances the host address by `count + stride`, and delivers the bytes to the graphics side contiguously. **Software expectation** as the test's expectation (the buffer it allocates is `0x200` bytes, enough for eight lines at a `0x40` pitch). The stride is signed: GR2's bottom-up builder stores `-2*count` or `-(count + pitch)` there, so the host address falls by one pitch per line. `lg1multistride` stores `pitch - count` and `lines - 1` (at least zero), the same meaning.
- **The graphics-side address and the target path.** Word 2 is used as a plain GIO address. In the "pic1 dma W/R test" it is any address the user types, masked with `0x1fffffff`: the test first requires `cpuctrl` bit 8, sets `cpuctrl` bits 4 and 0, builds N words (default 8, at most `0x40`) with each word's four bytes equal to its index, starts a descriptor of count `4N | 0x8000` (host to graphics), polls `sysid` bit 3 with no limit, writes `parity_clear`, and by default (the third argument turns it off) starts a second descriptor `4N | 0xa000` (graphics to host) from the same address into a second buffer, expecting the same words in order. The test only passes for a target that returns what was written at successive words, a RAM-like one (its stride test addresses `0x1f06c600` in the GR2 slot window; what the GR2 board has there was not identified). `Lg1PixelDma` aims word 2 at one board register: the address of the board base plus the low 12 bits of a caller-supplied offset, the board's `CONFIGMODE` (`+0x47f8`) set to `0x807fe000` for the transfer and restored with bit 31 inverted afterwards, `sysid` bit 3 polled up to 50000 times with a 1 microsecond delay, then `CONFIGMODE` bit 0 waited clear. A fixed register and a RAM target both pass, so the sequential word addresses are the target's doing: **inferred** that PIC1 issues the descriptor's graphics address once per transfer (a GIO transaction is an address cycle, a byte-count cycle, then the data words, as the [IP20 GIO page](../../platforms/ip20/gio.md#what-an-empty-slot-does) quotes the specification) and the target either steps through its storage (RAM) or takes every word at its port (a REX data register). A model should hand a target the address, the word count and the direction, not one single-word access per address.

**How the DMA reaches memory without an MC [binary and source, software expectation that every address is physical; the engine's internals are unknown].** PIC1 is itself the memory controller (it drives the DRAM address and bank-select pins, schematic sheet 8), so its graphics channel is a second master on the memory side and needs no translation unit.
Software gives it physical addresses only: `dabr` takes the descriptor array's physical address masked to 29 bits (PROM `0xbfc06e64`, the drivers, the diagnostic), word 0 of each descriptor is `(page frame << 12) | offset` built from a page-frame list, and word 4 is the next descriptor's physical address. The LG1 builder (`lg1mkudmada`, in `lg1.a`'s `light_dma.o`)
also checks that each 20-byte descriptor fits inside one page (offset in the page plus `0x14` at most `0x1000`), which is what a controller reading descriptors by physical address needs; a transfer never crosses a page, so a buffer longer than a page is one descriptor per page. The graphics-side address in word 2 and the board's own registers are the only things on the GIO side.
A model therefore needs a physical-memory reader for the descriptor chain, the `dabr`/`gdma_start` registers, `sysid` bit 3, and a hook that delivers each segment to the graphics board's GIO address; no page table is involved.

The public IRIX 6.5.7 tree (`sys/mc.h`, a comment above the `gdmada` structure; the kernel VDMA driver) carries the same five-word descriptor for the earliest R4000 Indigo MC (rev A) and says in its own comment that the PIC chip's placement of the last-entry and direction bits left only 12 bits for the length, which the MC variant moves up to get 4 KiB and 16 KiB pages.
That agrees with the length field above (bits 11:0 with the mode bits above it). The `vdma.c` walker that replays the layout through the MC treats the lower half of word 3 as the line count minus one and the upper half as the stride, and takes the graphics address from the first descriptor only [source; a sibling chip's reading of the layout, so **inferred** for PIC1's own use of word 3]. That walker steps by array position, skipping one slot when the next would straddle a page, and never reads word 4; the 5.3 builder's word 4 points at the slot after the same skip, so both agree on the chain.

The header defines a local interrupt for "graphics DMA done" (INT2 local 0 bit 4, vector 4), but no shipped driver registers it: all poll `sysid`. The schematic wires PIC1's `CPU.INTG` output to INT2's `FLOPPYINT` input
(sheet 21), and `cpuctrl.gdma_intr` is the header's "graphics DMA complete interrupt enable" bit, so that wire is the likely source of that line (**inferred**; the schematic does not print INT2's pin-to-bit order). The software side is settled: the IP12 kernel's `setlclvector` (`kernel.o 0x28d8`) sets bit `n` of the local 0 mask at `0x1fb801c7` for vectors 0 to 7, and the header's vector 4 is graphics DMA done, so a handler there would run when local 0 bit 4 is set and unmasked (software expectation; none is registered).

## What a register-contract test can check

- `cpuctrl`: write `0x0c00`, read `0x0c00`; set and clear bit 10; bit 15 low then high; the dummy-read pattern needs no side effect.
- `mode`: a word read returns without a bus error; a write leaves the value unchanged (header: read-only).
- `sysid`: a word read returns the same value twice, with `rev` (8:6) non-zero for a model that wants the PROM to set refresh; bit 0 clear if the model has an R3010 (set makes IRIX record no FPU); bit 3 clear at rest and set after `gdma_start`.
- `memcfg0`/`memcfg1`: store `0x0f000f10` and `0x0f200f30` and read them back unchanged; then smaller sizes with bases by the placement rule; a half of `0x3f` reads as no memory. What an access to an unmapped
  physical address returns is **unknown**, but the PROM's probe relies on a read-back mismatch and no bus error, so a bank window with no memory must return something other than the written pattern (inferred from that probe; the value itself would be settled by reading an empty bank window on a board, since the sheet 8 bank-select pins do not show what the data bus floats to).
- `parity_error`, addresses and `parity_clear`: after a write with `cpuctrl.wpr` and a read with `mpr`, the fields set; a write of zero to `parity_clear` clears them.
- `gio_slot0`/`gio_slot1` store only bits 1:0; `gio_burst` and `gio_delay` store a byte (`0xa5` reads back `0xa5`); the `tw_mask` and `tw_subs` words read back what was written.
- Absent GIO address (for example `0x1f400000` with no board): a word read raises INT5 (Cause bit 15, with Status zero so it is only polled) and a write raises it after a following read of kseg1 RAM; a store of zero to `parity_clear` clears it; a read of an unpopulated bank window returns something other than a pattern just written, with no exception.
- `dabr`/`gdma_start`: a one-descriptor chain with the last bit set completes with `sysid` bit 3; a chain with a bad physical address is outside shipped use: the header calls `sysid` bit 2 the graphics DMA error, and what `parity_error` and the address registers hold after a DMA error is unknown (the header's `gdma` bit is the only candidate, inferred from its name).

## Open

- **Reset values.** None software expectation, and none inferable. The PROM and the IRIX kernel never read a PIC1 register before writing it, apart from dummy reads whose value is discarded: the first reads are the byte read of `dabr` at `0xbfc00218` (after storing `0xf`), the dummy `cpuctrl` reads after `parity_clear` and after the first `cpuctrl` store (`0xbfc00258`, `0xbfc0026c`, `0xbfc0027c`), then the read-modify-write of `cpuctrl` at `0xbfc00284` after the whole word `0x0c00` was stored.
  `sysid` and `mode` report pins and straps, not state. The IRIX header, NetBSD (which reads `cpuctrl` and `gio_slot0/1` and ORs or masks bits, relying on the PROM's values) and the diagnostic (which saves and restores) are all post-firmware reads, which say nothing about reset values. A model may start every register at zero.
- **The address registers** (`parity_addr_cpu`, `parity_addr_dma`): the kernel treats them as a 4 MiB-granular address and the PROM prints them raw.
- **Burst and delay**: what the arbiter does with the two bytes, and why interrupt entry swaps them.
- **`sysid` bit 0** (hardware): the kernel and diagnostic agree that set means no FPU, against the header's comment; whether the pin really is active low on a board is from the schematic's pin name only.
- **The three-way transfer** registers and the descriptor's accumulate, line-increment and stride-increment bits (the plain and host-side stride semantics are settled above; no driver sets those three bits). The chip's data sheet, or a board test that runs one descriptor with each bit set and compares the target's contents, would settle them.
- **The first PROM probe** of `dabr` and the extent of the register window. The probe stores `0xf` to `dabr`, reads its top byte back and loops on `cpuctrl` ← `0x200` forever unless the byte is zero. Inferred reading: a sanity check that the chip answers (a plain register passes; a dead bus would read non-zero or fault), since the address register is at most 29 bits and the top byte of the value written reads zero. Not settled.
- **The watchdog**: the header names the enable bit and NetBSD toggles it to restart the timer; what it resets on expiry and the period are unknown. The chip's data sheet, or a board with the bit set and the timer left unserviced, would settle both.
- **Revision differences**: the header's "pre PIC1.5 (rev <= B)" for the refresh bit and the PROM's rev 1 and rev 2 cases do not map cleanly onto the revision field; which field value is which letter is unknown.

Questions are in [questions/ip12-pic1.md](../../questions/ip12-pic1.md).

## Review (2026-11-23)

Independent review of the PIC1 page and register map (commits `623b5ec8`, `f8d6ae80`, `59e969d3`). The reviewer re-extracted `IP12.h`, `IP12addrs.h`, `kernel.o`, the four driver archives and objects read here and both diagnostics from `eoe1.sw`/`eoe1.idb`
with a separate reader, and disassembled `kernel.o`, the LG1 and GR2 DMA objects, `hw_field.ide` and the three PROMs with a different decoder. Verdicts: CONFIRMED (read and agrees), WRONG (corrected above), GRADE (label changed), UNVERIFIED (not re-read).

- **Extraction and hashes: CONFIRMED.** Every sha256 in [references/ip12-binaries.md](../../references/ip12-binaries.md) and [prom-images.md](../../references/prom-images.md) reproduces, including the swapped Rev D hash. Two slips fixed: the abbreviated `gr1.a` hash
  ended `94d2` (it is `66d9`), and the archive is not in `.idb` order.
- **Header status: GRADE.** The page did not say what the headers may be cited for. They are base-system files that carry a proprietary notice; the page now says to cite names, values and layout and not comments.
- **`cpuctrl`: CONFIRMED.** All sixteen bits match `CONFIG_*` and NetBSD's `PIC_CPUCTRL_*`. PROM `0xbfc00200` to `0xbfc002d4` reads as described: Status to BEV, `0xf` to `dabr` and a byte read back (zero passes), `0x200` loop on failure, `parity_clear`, `0xc00`,
  `|= 0xe`, `0x100` when INT2 local 1 bit 1 is clear, `1` when `rev` is non-zero, about 50 loop rounds. Kernel `mlreset` sets bit 10. The LG1 uses of bits 5 and 6 were read later (Register map); the diagnostic uses of bits 4 and 13 rest on the 2026-11-28 reading. The effect of clearing bit 1 is unknown (no code does).
- **`mode`: CONFIRMED** names and masks against `MODE_*`, PROM `0xbfc15a20` and diagnostic `0x800a5278` (low byte kept). "Strap" is inferred from the header's name `RSTCONFIG`.
- **`sysid`.** Bit 3 (done), bits 8:6 (revision) and bit 2: CONFIRMED (PROM `0xbfc002ac`, `0xbfc06ea4`; GR2 trigger; NetBSD). Bit 5 as VME read-modify-write: CONFIRMED as the header's value; NetBSD says bit 4 and no held code reads the bit, so it rests on the header alone. Bit 0:
  the page was **WRONG to leave the sense inferred**: `fp_find` (`0x39c0`) and the diagnostic (`0x800abd20`, `0x800b3ee4`) both treat set as no FPU, so the header comment is the odd one out. Upgraded.
- **`memcfg0/1`: CONFIRMED.** Kernel helpers `0x240c` (even bank is the high half), `0x2444` (base `<< 22`), `0x2468` (`0x3f` is none, a bank other than 0 with bank 0's base is empty, size `(field+1) << 22` from bits 11:8), `addr_to_bank`, `szmem`; PROM `0xbfc00c28`, `0xbfc00bd8`; NetBSD
  `arcemu.c` and `picreg.h` agree. The probe at `0xbfc00a10` was read in full: pattern `0x3366cc99` at the base, then `0xcc993366` at +4, +8, +16 and +32 MiB with a wrap check, so a 32 MiB and a 64 MiB bank both return 8 units: the indistinguishability claim is **CONFIRMED**.
  Placement (`0xbfc00b30`, sizes 64 down to 4 MiB, each pass assigns bases in bank order, absent banks stay `0x3f`) is CONFIRMED. The Rev D probe loop is the same code; the 070-8086-002 image was matched only by constants. The earlier "equal access counts" sentence was **WRONG** (counts differ) and is corrected.
- **Parity: CONFIRMED.** `dobuserre` (`0x35c4`) reads `0x204`, `0x200`, `0x208` and stores a byte zero to `0x210`; `log_perr` maps bits 4 to 7 to the SIMM digits 1 to 4 (strings `"1 "`..`"4 "`); `wd93dma_flush` returns at once when `sysid.rev` is zero. Both kernel paths
  shift the address registers left by 22 (`log_perr`, `wd93dma_flush`). NetBSD's `pic_bus_reset` writes `0x10200`, the header's read-only error register, not `0x10210`: the header, the IRIX kernel, the PROM and the diagnostic all use `0x210`, so NetBSD's write is probably a slip (unverified on hardware).
- **GIO slots: CONFIRMED** against the header, `setgioconfig` (`0x2be8`, raw store), the diagnostic (mask 3) and NetBSD `pic_gio32_arb_config` (bit 1 long burst, bit 0 slave). The specification's figure 2-15 was read later (GIO arbitration and timing).
- **`gio_burst`/`gio_delay`: GRADE.** Eight bits read back (diagnostic mask `0xff`) is CONFIRMED. The 150 ns unit is a header comment whose own default (1) gives 38.1 microseconds, not the 38.4 it quotes, so the unit is approximate and now graded inferred. `mlreset` copying `dma_delay` into
  `i_dma_burst` is CONFIRMED; the interrupt-entry delay `0xaf` applies to `is_vip12` (not hp1, revision 7 or more), not to every Personal IRIS board as one sentence said (fixed).
- **`vme_rmw`: CONFIRMED** as a byte read (`lb` at `0xbfa90000`) taken with interrupts off before each locked update (`orw_rmw 0x98c0` and the others). The header's legend calls it a write strobe; the code reads it.
- **Graphics DMA: CONFIRMED.** PROM `0xbfc06e64`: mask `0x1fffffff`, `dabr`, zero to `gdma_start`, up to 100 polls of `sysid` bit 3 with a delay call; the GR2 trigger polls the same bit with a 1 microsecond delay. `lg1mkudmada` builds twenty-byte descriptors: word 0 `(pfn << 12) | offset`, word 1 count or bit 30 plus
  the caller's flags, last entry gets bit 15, word 2 the graphics address, word 3 two zero half-words, word 4 the next descriptor's physical address. Word 3 and the count field are upgraded as the tables say. The 500001 and 50000 poll limits were read later (Graphics DMA).
- **Interrupts: CONFIRMED.** The dispatch records start at `.data+0x70` (not `0x60`), one 16-byte record per Cause bit 8 to 15: `timein`, `netintr`, `fp_intr`, the local 0 dispatcher (reads INT2 `+0x1c3`, `+0x1c7`), the local 1 dispatcher (`+0x1cb`, `+0x1cf`), `clock`, `ackkgclock`, `buserror_intr`.
  The counter assignment follows the 8254 acknowledge bits (`ackrtclock_8254` bit 0, `ackkgclock_8254` bit 1 at `+0x1e3`). The kernel's `badaddr` and `badaddr_val` finish by testing Cause bit 15: INT5 is how a probe of an absent address fails, which the page now says.
- **No data buffer controller: CONFIRMED.** Schematic sheet 6 is titled "Cache Parity Debugger", carries the note "These parts are not stuffed", and holds two DBG2 parts on the CPU data and tag buses; the table of contents calls it "DBC".
- **HPC1 `+0x194` as the cycle counter: CONFIRMED** (`getcyclecounter 0x6178` loads that word; `query_cyclecntr 0x6104` returns 30030 or 40000; the header names it `HPC1COUNTER`, 24 bits, read-only). UNVERIFIED: that no IP20 code reads it.
- **Watchdog: GRADE.** "No software sets it" holds for shipped code, but NetBSD enables it at attach and restarts it by clearing and setting the bit; added.
- **Edits to the mc, int2 and ip20 pages were not pointers only.** They upgrade the IP12 interrupt numbering from inferred to established, replace the "PROM touches no `memcfg` offset" paragraph (that statement was wrong: the 070-8088 PROM writes `0x1fa10000` and `0x1fa10004` at `0xbfc00730`), and correct the
  "data buffer controller" reading. Each changed claim was re-checked here and stands; only the `.data` offset in the int2 page was wrong and is fixed.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](README.md#register-map) and [registers.md](registers.md#registers). |
| reset values | Unknown: every reset value; no register is read before it is written ([reset-values.md](reset-values.md#still-unknown-and-what-would-settle-it)). Library checked 2026-12-13 (text search plus a listing of `library/cache`): the only PIC1 holdings are the HP-1 schematic (pins, no register defaults) and a MAME board file that includes a `pic1.h` the Library does not hold, so no PIC1 data sheet exists there (NetBSD `picreg.h` is read from the repository's references, as a software expectation); would be settled by the chip's data sheet or a dump of the registers straight after reset on a real board. |
| bring-up sequence | [Bring-up as the PROM does it](README.md#bring-up-as-the-prom-does-it-binary) and [the power-on path](reset-values.md#the-proms-power-on-path). |
| interrupts | [Parity and errors](README.md#parity-and-errors) (the bus-error interrupt) and [what an access to nothing returns](README.md#what-an-access-to-nothing-returns). |
| DMA and descriptor formats | [Graphics DMA](README.md#graphics-dma) (the DMA the chip runs for the graphics board) and [memory banks and sizing](README.md#memory-banks-and-sizing). |
| byte order | [Register map](README.md#register-map) (the endianness bit in the board control register) and [the first writes](reset-values.md#what-the-first-writes-imply) (the PROM sets it before other accesses). |
| error behaviour | [Parity and errors](README.md#parity-and-errors) and [what an access to nothing returns](README.md#what-an-access-to-nothing-returns). |
| timing and ordering | [GIO arbitration and timing](README.md#gio-arbitration-and-timing). |
| revision differences | [Register map](README.md#register-map) (the chip revision field in the system id register) and [open items](README.md#open). |
| software expectations | [Bring-up as the PROM does it](README.md#bring-up-as-the-prom-does-it-binary), [what a register contract test can check](README.md#what-a-register-contract-test-can-check) and [register by register](reset-values.md#register-by-register-2026-12-09). |
| pixel formats and arithmetic | Not applicable: PIC1 is the memory and GIO controller of the R3000 Indigo; it moves graphics DMA words and does no pixel arithmetic ([graphics DMA](README.md#graphics-dma) is a transfer engine only). |
| algorithms | [Memory banks and sizing](README.md#memory-banks-and-sizing) (the bank-sizing probe) and [GIO arbitration and timing](README.md#gio-arbitration-and-timing). |
| errata and driver workarounds | [What an access to nothing returns](README.md#what-an-access-to-nothing-returns) (the observed quirks the software works around) and [open items](README.md#open). |
| board wiring | [What the board wires to it](README.md#what-the-board-wires-to-it-schematic-sheet-8-public) (schematic sheet 8). |

Checklist: complete
