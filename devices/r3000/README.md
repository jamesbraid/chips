# R3000A processor and R3010 floating point unit (the Indigo IP12's CPU and FPU): CP0, TLB, caches, FCSR

Source: the IDT *R30xx Family Software Reference Manual*, revision 1.0 (1994), cited by printed chapter and page (`3-4`). Its
R30xx text covers the R3000A and the R3051, R3052, R3071 and R3081, which share its control registers; Chapter 8 describes the
R3081's floating point unit and says it is the R3000's R3010 core, so FPU facts taken from it are established for the R3081's unit and
inferred for the R3010. The R3041 and R3081-only registers do not apply here. No R3000A or R3010 data sheet is held. How the Indigo board uses the
processor is on [the IP12 page](../../platforms/ip12/README.md). Everything below is from that manual unless it says otherwise, and none of it is a hardware
read.

## Identity

- **PRId (CP0 register 15)**: read-only; bits 15:8 are the implementation (Imp), 7:0 the revision, 31:16 reserved (3-4). Established. The
  manual gives Imp **3** for the R3000A family in the encoding table (3-4) and Imp **2** in the probing text (7-4), so the manual contradicts itself;
  which a real R3000A returns is **unknown**. It also says software should print PRId as decimal `Imp.Rev` (3-4), so a published
  "revision 3.0" line is Imp 3, Rev 0 on that reading and does not by itself give the revision byte; no raw PRId read is held.
- **FPIR (CP1 control register 0)**: bits 15:8 are the implementation, 7:0 the revision. Imp is **3** for the R3000's FPU and **0** when no FPU is
  present; the revision "contains no relevant software data" (7-4, 8-8). Established. The published Indigo `hinv` lines read "R2010A/R3010 ... Revision: 4.0",
  which on the decimal reading is revision 4 (**inferred**; `hinv` line observed, see the IP12 page).
- **Config, Count and Compare do not exist** on the R3000A: only the R3081 and R3041 have Config, and only the R3041 has Count and Compare (3-3). Established.
  So there is no timer interrupt.

## Status and Cause

Status is the MIPS I layout (3-4 to 3-6). Established.

| Bits | Field | Meaning |
|---|---|---|
| 31:28 | CU3..CU0 | coprocessor usable; with CU1 clear every FPU instruction is unusable even in kernel mode; CU0 lets user mode run CP0 instructions, which kernel mode always may |
| 25 | RE | reverse the byte order of user-mode loads and stores |
| 22 | BEV | 1 selects the uncached ROM vectors |
| 21 | TS | TLB shutdown: set when an address matches two TLB entries, cleared only by reset; set by reset on a part with no TLB |
| 20 | PE | cache parity error occurred (only the R3071 and R3081 implement on-chip parity) |
| 19 | CM | result of the last isolated data-cache load |
| 18 | PZ | parity bits written as zero and not checked |
| 17, 16 | SwC, IsC | swap the caches; isolate the data cache; IsC is not initialised by reset |
| 15:8 | IM | interrupt mask: six pin inputs (one may be the FPU) and two software bits |
| 5:0 | KUo, IEo, KUp, IEp, KUc, IEc | three-deep stack of kernel/user and interrupt-enable bits; KUc 1 is kernel, IEc 1 enables interrupts |

An exception pushes the stack (KUc, IEc become 0: kernel mode, interrupts off) and `rfe` pops it (3-6). CM's meaning is contradictory: 3-6 says CM is
set when the isolated load "would have hit", while 5-5 and 5-8 and the size-probe example there test it as a miss; which a chip does is **unknown**.
Cause: BD bit 31, coprocessor number (CE) bits 29:28, pending interrupts (IP) bits 15:8, exception code bits 6:2 (3-7). Bits 9:8 are read/write and hold the value last
written, 15:10 follow the six inputs, and the hardware applies no priority among the eight (3-6, 3-7). Established. Exception codes: 0 interrupt, 1 TLB modification,
2 TLB load or fetch, 3 TLB store, 4 and 5 address error (load or fetch, store), 6 and 7 bus error (fetch, data load; no bus error on a store), 8 syscall, 9 break,
10 reserved instruction, 11 coprocessor unusable, 12 overflow (3-7, 3-8). Established. A word for a coprocessor whose CU bit is clear takes coprocessor unusable with
its number in CE (3-5, 3-7).

## CP0 registers and vectors

Index 0 (TLB entry in 13:8, P in bit 31), Random 1 (see below), EntryLo 2 (PFN 31:12; N, D, V, G in 11:8), Context 4 (PTEBase 31:21 writable, bad VPN 20:2 set by a
refill), BadVAddr 8, EntryHi 10 (VPN 31:12, 6-bit ASID 11:6), Status 12, Cause 13, EPC 14, PRId 15 (3-3, 3-4, 6-3, 6-4). Established. Which other register numbers read zero or
fault on the chip is **unknown**.

| Exception | BEV 0 | BEV 1 |
|---|---|---|
| TLB miss on a kuseg address | `0x80000000` | `0xbfc00100` |
| every other exception | `0x80000080` | `0xbfc00180` |
| reset | `0xbfc00000` | |

(4-3). Established. EPC holds the faulting instruction's address, or that of the branch when it is in a delay slot, and then Cause.BD is set (3-7).

## TLB

Fully associative, 64 entries of one 4 KB page, 6-bit ASID, with N (uncached), D (writable), V and G bits (6-1, 6-2). Random is a free-running counter that resets to
63, decrements every clock and wraps from 8 to 63, so TLBWR never writes entries 0 to 7 (6-4, 6-6). TLBWI writes the entry named by Index, TLBWR the one named by
Random, TLBR reads Index's entry into EntryHi and EntryLo, TLBP sets Index (bit 31 alone when nothing matches). A match needs the VPN and G or the current ASID, whatever V
says (6-3, 6-5, C-3 to C-6). A duplicate match sets Status.TS (3-5, 6-5). The TLB is in an undefined state after reset (7-1). Established. Address segments: kuseg below `0x80000000`
mapped; kseg0 `0x80000000` cached, kseg1 `0xa0000000` uncached, both the low 512 MB unmapped; kseg2 `0xc0000000` mapped, kernel only (2-8, 2-9).

## Caches: isolation and swap

The on-chip-cache family has a write-through, direct-mapped, physically indexed and tagged data cache with one-word lines (5-1 to 5-3). The R3000A's own cache sizes and line sizes are
**unknown** from this manual, which tells software to measure them (7-4). With IsC set every data load and store goes to the data cache and never reaches memory or the bus, even
through kseg1 or an uncached TLB entry; a word store writes the line, a partial-word store invalidates it; instruction fetches still read memory (3-6, 5-3, 5-5). With SwC also set the data
side reaches the instruction cache (5-3). Software sizes and flushes the cache by storing and loading words in this mode and tests Status.CM (5-3 to 5-8). Uncached references (kseg1, an N page) neither consult nor
change the cache (5-2). The family does not snoop: a device that writes memory, DMA included, leaves a stale cached word until software invalidates it (5-1, 5-6; not so for the R3071 and R3081). Established.
The manual says it is "unlikely that it will ever be useful" to swap the caches without isolating (5-3).

## R3010 FPU

16 double registers as even and odd pairs, even registers only for double operands, no FR bit (2-1, 8-6; what an odd double operand does is **unknown**). FCSR (CP1 control register 31) layout (8-6, 8-7): condition bit 23, unimplemented-operation bit
17, cause 16:12, enables 11:7, flags 6:2 (each field bit 4 invalid, 3 divide by zero, 2 overflow, 1 underflow, 0 inexact), rounding mode 1:0; other bits read and must be written zero. Rounding modes: 0 nearest, 1 toward zero, 2 toward
plus infinity, 3 toward minus infinity. CFC1 and CTC1 reach FCR0 and FCR31 (7-4); CTC1 to FCSR changes the condition bit BC1T tests (13-2). Established. **The manual contradicts itself on ties**: round to nearest goes toward zero on a
tie (8-1, 8-7), yet results are said to follow IEEE 754 (8-6), which breaks ties to even; the chip's rule is **unknown**. An enabled FP exception, and the unimplemented-operation case, reach the CPU as an interrupt, not a trap (4-1, 8-6); on the R3000
the FPU is a separate chip and the pin it drives is wiring (3-9), commonly interrupt 3, Cause bit 13 (4-13). For the R3081's on-chip unit the exception is immediate and precise, the destination is left unchanged with the interrupt disabled,
and denormals, NaNs, underflow and an out-of-range CVT.W go to software through the unimplemented-operation bit (8-4, 8-6 to 8-8); whether the R3010 behaves the same is **unknown**. Instructions the manual lists: add, sub, mul, div, abs, mov, neg, the cvt forms between single, double and word,
the sixteen compares, BC1T, BC1F, LWC1, SWC1, MTC1, MFC1, CFC1, CTC1 (8-9 to 8-11, B-27 to B-29); round, trunc, ceil and floor to word are assembler macros built from CFC1, CTC1 and CVT.W with another rounding mode (Chapter 9 macro table; page not re-read).

## Reserved instructions and hazards

Every R30xx implements MIPS I and an instruction that does not exist is an exception (1-4, 4-1). Coprocessor 0 accepts MFC0, MTC0, TLBR, TLBWI, TLBWR, TLBP and RFE; RFE and the TLB instructions are coprocessor unusable in user mode unless CU0 is set
(A-6, A-22, C-1 to C-6). That the MIPS II and later opcodes (branch-likely forms, LL, SC, traps, conditional moves, SYNC, CACHE, PREF, the 64-bit operations, ERET) take the reserved instruction exception is **inferred**: the manual lists none of them. The hardware
does not detect hazards (1-7, 13-1 to 13-3, A-4): the instruction after a load may not use the loaded register (LWL and LWR excepted), the results of MFC0, MTC0, MFC1, MTC1, CFC1 and CTC1 are not available to the next instruction, BC1T and BC1F need one
instruction after the compare (two after CTC1 to FCSR), a change to interrupt enable by MTC0 takes effect between the second and third following instructions, and a TLB write takes two instructions to reach instruction translation. A branch in a delay slot is undefined.
Established as the manual's rules; what the chip does when software breaks one is **unknown**.
