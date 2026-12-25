# R10000 family TLB: EntryHi, EntryLo, FrameMask, TLB writes and invalidation

This page covers the translation lookaside buffer of the MIPS R10000 family (R10000, R12000, R12000A, R14000, R16000, NEC VR10000 and VR12000): the width of the virtual page number in EntryHi, the physical frame number and uncached attribute in EntryLo, the FrameMask register (CP0 register 21), what a TLB write does to unused frame bits, what the chip does with conflicting entries, what a TLB read returns, and how IRIX programs all of it. It also answers the question of why IRIX can keep software flags in EntryLo bits 33:32 on an Origin 200 or Origin 2000 without turning them into node-number bits.

Nothing here was read from silicon or from a running machine.

Also searched as: JTLB, joint TLB, ITLB, instruction TLB, TLBWI, TLBWR, TLBR, TLBP, Index, Random, Wired, PageMask, EntryHi, EntryLo0, EntryLo1, Context, XContext, BadVAddr, FrameMask, VPN2, ASID, TLB refill, XTLB refill, TLB invalid, TLB modified, page size, uncached attribute UC, software PTE bits, PDAPAGE.

## Sources and grades

- MIPS, *R10000 Microprocessor User's Manual*, version 2.0 (October 10, 1996), cited by section and printed page ("the R10000 manual"). Established is for the R10000.
- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, U10278EJ4V0UM00 ("NEC UM4"). Chapter 11 repeats the R10000 manual's coprocessor 0 text with the same register layouts. Appendix B lists the R10000-to-R12000 differences and appendix C the R12000-to-R12000A differences. Neither lists a TLB, EntryHi, EntryLo or FrameMask change, so the R12000 and R12000A use the R10000 layout (inferred: absence from a differences list).
- NEC, *VR5000, VR10000 64-Bit Microprocessor Instruction User's Manual*, first edition, August 2000, U12754EJ1V0UMJ1 ("the NEC instruction manual"), TLBWI and TLBWR descriptions, printed pp. 198-200.
- IRIX source (6.5.7): the page-table-entry layout header, the per-board Frame Mask constants, the processor start-up code, the wired-entry routine for the per-processor data page and the IP27 PROM's TLB set-up routine. Established for what that source defines. Names used are the source's.
- Shipped binaries read for this page: IRIX 6.5.30 `unix.IP27` and `unix.IP35` start-up code; IP27 PROM 6.11 and 6.156 (CP0 writes only). Re-derived in this repository from the reference binaries on 2026-12-18: the linked IP27 kernel (`IP27/unix`, sha256 `567474674eaa83d3...`), the linked IP35 kernel (`IP35/unix`, sha256 `412a1aae553a3483...`), the 6.5.30 miniroot IP27 and IP35 kernels (`6.5.30/miniroot/unix.IP27`, sha256 `cbdb02ea5d334eca...`, and `6.5.30/miniroot/unix.IP35`, sha256 `8404e226a649c622...`), IP27 PROM 6.156 (`firmware/ip27prom.img`, sha256 `0dbd5d5f7027e380...`) and IP27 PROM 6.11 (`firmware/ip27prom-6.11.img`, sha256 `2247a76e51d9dff3...`).
- Linux (`db2ddb871435`): `arch/mips/mm/tlb-r4k.c`. Established.
- MIPS Technologies, *R10000 Errata, Processor Revision 2.3, 2.4 and 2.5*, 18 July 1996 ("R10000 errata"): errata 4 concerns the instruction TLB.
- The R10000 manual's printed pages are the PDF page minus 30 in the Library copy.

No manual for the R14000 or R16000 is held. Every R14000 and R16000 statement below is inferred from the family and from what the shipped IP35 software does.

## EntryHi

- 64-bit layout: region R in bits 63:62 (00 user, 01 supervisor, 11 kernel), a reserved fill field in bits 61:44 (read zero, ignored on write), VPN2 in bits 43:13, zeroes in bits 12:8, ASID in bits 7:0 (R10000 manual section 14.9 and Figure 14-10). Established for the R10000.
- So the translated virtual address is 44 bits wide (the manual's "only the low 44 address bits are translated", chapter 16), VPN2 is 31 bits wide (VA[43:13], one entry maps an even and an odd page), and the ASID is 8 bits. In 32-bit addressing mode only the low 32 bits of EntryHi are used. Established for the R10000; inferred for the R12000, R12000A, R14000 and R16000.

## EntryLo0 and EntryLo1

- Layout: uncached attribute UC in bits 63:62, reserved zero in bits 61:34, PFN in bits 33:6 (28 bits), cache algorithm C in bits 5:3, D in bit 2, V in bit 1, G in bit 0 (R10000 manual section 14.3, Figures 14-3 and 16-5). Bits 61:34 are stored as nothing and read as zero. Established for the R10000; inferred for the R12000 to R16000.
- PFN bits 33:6 are physical address bits 39:12 for a 4 KiB page, so the physical address is 40 bits wide. EntryLo[33:32] are physical address bits 39:38. These are inside the PFN field. They are driven to the system interface unless FrameMask removes them. Established for the R10000 (manual section 14.3: "the PFN fields span bits 33:6 of the 40-bit physical address").
- The UC field is driven on SysAD[59:58] for uncached doubleword, single-word, partial-word and accelerated block requests. In 32-bit user and supervisor mode only the low 32 bits of EntryLo are reachable, so UC cannot be loaded there (section 14.3). Established for the R10000.
- FrameMask cannot mask the UC bits 63:62 of EntryLo; its bits 15:0 cover EntryLo 33:18 only (R10000 manual printed pp. 239-240 and 260; NEC UM pp. 213-214, 234). The R10000 manual's field table labels the D bit "Valid", the same as V, a printing fault: the NEC manual describes D as the dirty bit, a write-protect (NEC UM p. 213), so D is dirty. Established.
- Bits 33:31 can only be written all zeroes or all ones from a 32-bit register load, because the register is sign-extended (section 14.3). Established.
- One G bit per entry: a TLB write stores EntryLo0[0] AND EntryLo1[0]. A TLB read puts that bit in both EntryLo registers (TLBR, TLBWI and TLBWR descriptions, printed pp. 298-300). Established.

## FrameMask (CP0 register 21)

- A new register with the R10000. It masks EntryLo bits before they are written into the TLB, for TLBWI and TLBWR only. A zero bit lets the matching EntryLo bit through; a one bit forces it to zero in the stored entry (R10000 manual section 14.18, printed p. 260). Established for the R10000.
- Bits 15:0 of FrameMask control EntryLo bits 33:18, which is physical address bits 39:24 for 4 KiB pages: FrameMask bit 15 masks EntryLo[33] (PA[39]) and bit 14 masks EntryLo[32] (PA[38]). Bits 31:16 are ignored on write and read as zero. Reset value zero after a cold reset (the cold-reset text lists "the FrameMask register is set to 0"). Established for the R10000; the NEC manual repeats the text for the R12000.
- So the writable bits are the low 16. The manual gives no further write mask. The NEC UM4 says the bits above 15 "are ignored on write and read as zeroes" (printed p. 234), so they read as zero on the VR12000A, which that manual covers (established); carrying that to the R12000A in SGI systems is inferred. Whether the R14000 and R16000 do the same is not stated: inferred only.
- The R14000 and R16000 have no manual. Linux writes FrameMask to zero for R10000, R12000, R14000 and R16000 in its TLB set-up (`r4k_tlb_configure`), and the IRIX 6.5.30 IP35 kernel writes it too (see below). Established that the register exists on all four parts; the writable width on the R14000 and R16000 is **unknown**, settled by an R14000 or R16000 manual or a write-then-read test of bits 31:16.

### What IRIX and the PROMs write

IRIX writes FrameMask once per processor in its start-up code, right after setting PageMask, the wired count and the extended context register. The value is a per-platform constant in the page-table header (IRIX source):

| Platform build | Value | Effect |
|---|---|---|
| IP27 (SN0), standard | `0x0000c000` | masks EntryLo[33:32], so software bits there never reach PA[39:38] |
| IP27 (SN0), extra-large memory build | `0x00000000` | "use the whole physical address space" (all of EntryLo[33:6] is PFN) |
| IP30 (Octane), 64-bit page-table entries | `0x0000c000` | same as IP27 |
| IP30, 32-bit page-table entries | `0x0000fc00` | masks EntryLo[33:28] |
| Other R10000 boards (IP28, IP32) | `0x0000fe00` | masks EntryLo[33:27] |
| IP25 | `0x0000f800` | masks EntryLo[33:29] |

Read in shipped binaries (IRIX 6.5.30): `unix.IP27` loads `0xc000` and writes CP0 register 21 at virtual `0xc000000000019000 + 0x1928` (boot processor) and `+0x2a7f8` (other processors); both sites were re-read in the `IP27/unix` kernel (sha256 `567474674eaa83d3...`) and in the miniroot kernel `6.5.30/miniroot/unix.IP27` (sha256 `cbdb02ea5d334eca...`), each a `li v0,0xc000` followed by `dmtc0 v0,$21` right after the PageMask write; `unix.IP35` loads zero and writes register 21 at `0xc000000000040000 + 0x1ce8` and `+0x25528`, re-read at the same addresses in the miniroot kernel `6.5.30/miniroot/unix.IP35` (sha256 `8404e226a649c622...`) and in the linked `IP35/unix` (sha256 `412a1aae553a3483...`), each a `li v0,0` then `dmtc0 v0,$21`, after a `dmtc0 v0,$20` as in the IP27 kernel; the linked `IP35/unix` has no other register 21 write in its text. Established (the code). So the IP35 kernel (Origin 300, Fuel, Tezro, Origin 350) uses the whole PFN field and runs with FrameMask zero, which fits the extra-large layout above (inferred: the IP35 kernel's page-table layout was not read).

The PROMs set FrameMask to zero themselves and do not mask anything while they run:

- IP27 PROM source: the routine that wires the PROM's own mapping sets PageMask to 16 MiB pages and writes zero to register 21 "for the life of the PROM" before it writes its first TLB entry (entry 62 maps virtual `0xc00000001fc00000` to the uncached PROM). The shipped images do the same: one `mtc0 $0,$21` in IP27 PROM 6.11 (payload offset `0x5b8c`, re-read in `firmware/ip27prom-6.11.img`) and in 6.156 (offset `0x594c`, re-read), each directly after `mtc0 $2,PageMask` with value `0x001fe000`. Established (disassembly). The only other register 21 write in 6.156 is the entry for register 21 in the table of single-register setters at `0xbfc04318`, which the PROM monitor's register-write command can reach with any value; the claim below that the PROM never sets a non-zero FrameMask is about its own start-up code, not that command.

So a PROM diagnostic such as the Bridge sanity check runs with FrameMask zero: the PROM never sets a non-zero FrameMask, and the kernel sets `0xc000` only after it takes over (IP27 builds). A model that implements the register and honours the value written is correct for both: zero in the PROM, `0xc000` (IP27) or zero (IP35) in the kernel.

### Why IRIX can keep software flags in EntryLo[33:32]

On IP27 and IP30 the 64-bit page-table entry keeps its software "valid" flag in bit 32 and its software "dirty" flag in bit 33 (the extra-large IP27 layout moves them to bits 34 and 35, above the PFN). The kernel's wired-entry routine and its TLB-drop-in code write the whole entry straight into EntryLo with no mask. The kernel writes FrameMask `0xc000` so the hardware zeroes EntryLo[33:32] on every TLB write. Without that mask, bits 33:32 would be driven as PA[39:38] and a physical frame in node 0 would read as a frame whose node number is `0xc0` (PA[39:32] = 0xc0). So the node number `0xc0` seen at the per-processor data page mapping is the two software flags, not a node number read from any register, KLCONFIG, the global data area or the Hub. Established, from the IRIX source and the shipped kernel's FrameMask write; the node-number reading of the symptom follows from the PFN width above.

The per-processor data page at virtual `0xffffffffffffc000` (`PDAPAGE`) is mapped by a wired entry whose entry carries both software bits, so a model that ignores FrameMask hands the wired entry the wrong physical address. Established (source).

The kernel wires this page with a fixed-index wired entry (`PDATLBINDEX`) at processor start, and later loads at fixed offsets (such as virtual `0xffffffffffffc020`) are inside it. Established (source).

### Where the PROM gets a NASID for TLB entries: it does not

IP27 PROM 6.156 (IRIX 6.5.30) contains exactly two TLB write instructions: a clear-all loop (entries 63 down to 0 invalidated, `0xbfc058e0`) and one generic entry writer (`0xbfc05818`, entered through a stub at `0xbfc057f0` that jumps to the uncached copy), called from four sites (`0xbfc05978`, `0xbfc059f4`, `0xbfc05a70`, `0xbfc05b08`). Every call passes constants: indexes 62, 61 and 60 at the first three sites and fixed small values at the fourth, with virtual base `0xc00000001fc00000`-region addresses and EntryLo words such as `0x007f0012` and `0x0006802e` that carry no node number. So the PROM reads no NASID, KLCONFIG, global-data or Hub field to build a TLB entry, and it builds no entry for the kernel's per-processor page. Established (whole payload searched for TLB writes; the four call sites' arguments read).

A physical frame of `0xc0065c` for the page at `0xffffffffffffc000` therefore cannot come from the PROM. The kernel builds that entry itself (see "Why IRIX can keep software flags" above): its page-table entry holds two software flags in EntryLo[33:32], which read as PFN bits `0xc0` unless FrameMask hides them. A model that applies FrameMask `0xc000` on the kernel's TLB writes removes the 0xc0.

## TLB writes: unused frame bits are cleared

In the R4400 a TLB write stored the whole PFN. In the R10000 "the lower bits not used for address translation are forced to zeroes during a TLB write", where the number of unused low PFN bits depends on PageMask. A later TLBR may therefore not return what was written (R10000 manual TLBWI and TLBWR descriptions, printed pp. 299-300). Established for the R10000.

The same sentence appears in the NEC instruction manual's TLBWI and TLBWR text with "the R5000 and the R10000", so the R5000 clears them too (**established** for the R5000 by that manual; the VR5000 user's manual's own TLBWI and TLBWR text, U11761EJ6V0UM, 6th edition, printed p. 79, does not repeat it). The R5000's own manual is silent; the NEC instruction manual is the only source. See [the R5000 page](../r5000/README.md#joint-tlb).

## Conflicting entries and TLBR

- A TLB write that presents an entry matching more than one existing entry sets Status.TS, and "any TLB entries that allow multiple matches, even in the Wired area, are invalidated before the new entry can be written", so there is no multiple-match exception or shutdown (R10000 manual, "Avoiding TLB Conflict", chapter 16, printed p. 330, and the Status diagnostic field text, printed p. 249). TS is "updated for each TLB write", can be read and written by software, and is cleared by writing a zero to it; Reset, Soft Reset and NMI also clear it (same printed p. 249; the R4400's TS was read-only). Established for the R10000.
- What counts as a match is not spelled out as a rule. Reading it from the lookup rules (see [Lookup and page sizes](#lookup-and-page-sizes)): two entries clash when the virtual page numbers are equal under the wider of the two page masks, and either the ASIDs are equal or at least one entry has G set. Inferred: the manual only says "matches more than one virtual page entry", and which mask applies when the sizes differ is not stated. Whether an entry that is already invalid (V clear in both halves) is dropped, and so still sets TS, is also not stated. Unknown, settled by a TLBWI of an overlapping entry over an invalid one on a part, then reading Status.TS.
- IRIX only names the TS bit and prints it in its Status register decode tables. Nothing in the kernel or stand-alone code clears it or branches on it. Established (IRIX source): software has no handling that depends on TS. Its routine that invalidates one entry writes the same EntryHi (the kseg0 base page, ASID 0) with both EntryLo registers zero at any index, so a kernel that invalidates several entries presents identical invalid entries one after another. Established (IRIX source); it works whether or not a V-clear entry counts as a match, so it does not settle the question below.
- The manual does not say how an entry is invalidated or what a TLBR of an invalidated entry returns. TLBR's pseudocode loads PageMask, EntryHi and both EntryLo registers from the stored entry, so the plain reading is that PageMask is whatever the entry held (inferred: nothing says invalidation rewrites it). What EntryHi and EntryLo read back is **unknown**, settled by a TLBR of an entry after a conflicting TLBWI on a part, or by an errata note. An emulator has to choose a value; reading back zero for EntryHi and both EntryLo registers while keeping the entry's PageMask is inferred with no hardware evidence behind it. The R10000 errata for revisions 2.3 to 2.5 and for manual versions 1.0 and 1.1 were read and do not mention it; errata for later revisions are not held.
- TLBR returns PageMask, EntryHi with the mask bits cleared (`EntryHi and not PageMask`), and both EntryLo registers with the G bit in each (R10000 manual section 14.35, printed p. 298). Established.

## Questions this page answers

Where a question asks about our own R10000 model, that part is not hardware and is not answered here; the hardware contract the model must meet is above.

- TLB widths: VPN2 is bits 43:13 of EntryHi (44-bit virtual addresses); FrameMask writable bits are 15:0 (covering EntryLo 33:18); EntryLo PFN bits 33:6 and UC bits 63:62. Established for the R10000, inferred for the R12000 and R12000A (no difference listed), inferred for the R14000 and R16000.
- Which physical bits the PFN drives and where software bits begin: PFN is EntryLo[33:6], PA[39:12]; EntryLo[33:32] are inside it and are removed only by FrameMask; bits 61:34 are not stored. The standard IP27 page-table entry's frame mask is `0xffffffc0` (26 bits, PA[37:12]) with the software flags above it.
- Does the PROM write FrameMask: yes, zero, at its TLB set-up, before any diagnostic.
- Is the FrameMask fix the same as the fix for the per-processor data page bus error: yes, see "Why IRIX can keep software flags".

## Register map

The TLB is programmed through these CP0 registers. Numbers are the CP0 register numbers (R10000 manual chapter 14). Layouts not shown here are on the cited page or section above.

| CP0 register | Name | Fields and access | Where |
|---:|---|---|---|
| 0 | Index | bit 31 P (set by a failed TLBP), bits 5:0 entry index, rest zero; read/write | R10000 manual section 14.1, printed p. 237. Established. |
| 1 | Random | bits 5:0, read only; counts down between Wired and 63 | [Reset values](#reset-values), [Timing and ordering](#timing-and-ordering) |
| 2, 3 | EntryLo0, EntryLo1 | 64-bit, PFN 33:6, UC 63:62 | [EntryLo0 and EntryLo1](#entrylo0-and-entrylo1) |
| 4 | Context | page-table pointer for the 32-bit refill handler, shares BadVPN2 with XContext | R10000 manual section 14.4. Established. |
| 5 | PageMask | bits 24:13 comparison mask; legal values below | [Lookup](#lookup-and-page-sizes) |
| 6 | Wired | boundary between wired and random entries; writing it also sets Random to its upper bound | R10000 manual section 14.6, printed p. 243. Established. |
| 8 | BadVAddr | address of the most recent address error or TLB exception | R10000 manual section 14.7, printed p. 244. Established. |
| 10 | EntryHi | VPN2 43:13, ASID 7:0, region 63:62 | [EntryHi](#entryhi) |
| 20 | XContext | 64-bit page-table pointer for the XTLB refill handler: PTEBase 63:37, R 36:35, BadVPN2 34:4 (the VA bits 43:13 of the missed address) | R10000 manual section 14.17, printed p. 259. Established. |
| 21 | FrameMask | bits 15:0 mask EntryLo bits 33:18 | [FrameMask](#framemask-cp0-register-21) |

Instructions: TLBR (read the entry at Index), TLBWI (write at Index), TLBWR (write at Random), TLBP (probe by EntryHi; sets Index and P). Established (printed pp. 297 to 300).

## Reset values

A cold reset leaves the contents of the TLB entries undefined. Of the TLB registers it defines: Random is set to its upper bound (63), Wired is 0, FrameMask is 0, and Status.TS is cleared. A Soft Reset sequence preserves the general-purpose, CP0 and CP1 registers and both caches (printed p. 163), except that the Soft Reset and NMI exceptions clear Status.TS (printed p. 249). The manual does not say whether the TLB entries survive; its Soft Reset text only says the handler reads "the registers, TLB, and cache contents" (printed p. 337), so they are expected to (inferred). Writing Wired also reloads Random with its upper bound. Established for the R10000 (R10000 manual printed p. 336, the Cold Reset exception list, and sections 14.2, 14.6 and 14.18; NEC UM4 repeats it, p. 306). Inferred for the R12000 to R16000 (the R12000 appendix lists no change). The cold-reset FrameMask reset is also given in the [FrameMask section](#framemask-cp0-register-21).

## Bring-up

- Cold reset vectors to an unmapped, uncached address, so firmware runs with no TLB entry at all and the entries start undefined. Established (printed p. 336).
- Before a TLB write, software sets PageMask to one of the seven legal values (below). Any other value makes the TLB operation undefined. Established (printed p. 242).
- Software then has to invalidate every entry itself, since none is defined: any write that leaves V clear or places the entry's EntryHi in an unmapped region does it (inferred from the lookup rules). The shipped IP27 PROM does it with a clear-all loop over entries 63 to 0 and then writes its own wired entries, the first with FrameMask zero. IRIX sets PageMask, the wired count and FrameMask once per processor at start-up, and on IP32 writes Wired as ten. Established, read from the shipped binaries and the IRIX source (see [What IRIX and the PROMs write](#what-irix-and-the-proms-write)).

## Lookup and page sizes

- Each of the 64 JTLB entries maps an even and an odd virtual page of one size. The virtual page number is compared with the entry's VPN2 under the entry's mask; the lowest page-number bit, which is not compared, selects EntryLo0 (even page) or EntryLo1 (odd page); a set G bit makes the entry match whatever the ASID. Established (R10000 manual chapter 16, printed pp. 328 to 330).
- Page sizes are chosen by PageMask: `0x00000000` 4 KB, `0x00006000` 16 KB, `0x0001e000` 64 KB, `0x0007e000` 256 KB, `0x001fe000` 1 MB, `0x007fe000` 4 MB, `0x01ffe000` 16 MB. Established (printed p. 242, Table 14-6; the mask pattern fills bits 24:13 two at a time from bit 13).
- The ASID compare happens only when a new value is loaded into EntryHi; the one-bit result is held in an enable latch per entry, set whenever a new entry is loaded. Established (printed p. 330). Software sees the same result as a compare on every lookup, because the latch is refreshed whenever EntryHi changes (inferred).
- An 8-entry instruction TLB sits in front of the JTLB, is filled from it on an instruction-fetch miss, and is invisible to software. Established (printed p. 330 for the buffer and its transparency; the entry count and the subset rule are in R10000 errata 4).
- Only the low 44 virtual-address bits are translated; bits 63:62 select the region (user, supervisor, kernel) and bits 61:44 must be all zeros or all ones for it. The TLB does not hold address bits 61:59, which only the unmapped xkphys region decodes. Established (printed p. 330). The entry format, with the 12-bit MASK, 31-bit VPN2, 8-bit ASID and 28-bit PFN fields, is Figure 16-5 on printed p. 329.

## Interrupts and exceptions

The TLB reports through exceptions, not interrupts: TLB refill and XTLB refill (no matching entry), TLB invalid (match but V clear) and TLB modified (store to a clean D=0 page). Established (R10000 manual chapter 17).

| Exception | Vector, BEV=0 | Vector, BEV=1 |
|---|---|---|
| TLB refill (EXL=0) | `0x80000000` (`0xffffffff80000000`) | `0xbfc00200` |
| XTLB refill (EXL=0) | `0x80000080` | `0xbfc00280` |
| TLB invalid, TLB modified | general vector `0x80000180` | `0xbfc00380` |

The R10000 picks refill or XTLB refill by the address region and the matching KX, SX or UX bit, not by the current operating mode: kernel and supervisor 32-bit-space addresses take the refill vector when KX=0, and the mapped 64-bit regions (xkseg, xsseg, xuseg) take the XTLB vector. Established (printed pp. 332 to 334, Tables 17-1 and 17-2; the R4400 chose by mode). A TLB write that creates a duplicate match sets Status.TS (see below).

## Timing and ordering

- Random decrements in each cycle in which any instruction graduates, within a range whose lower bound is Wired and whose upper bound is 63. Established (printed p. 238).
- A TLB write has no hazard against the unmapped code that executes it, or in mapped code, except that instructions already fetched and buffered may have been translated by the old entry. A jump register after the write drains that. Established (printed pp. 299 to 300).
- TLBR, TLBWI and TLBWR may run in unmapped or mapped space (unlike the R4400, which needed unmapped space). Established (printed pp. 298 to 300).
- The processor detects pipeline hazards between CP0 writes and later instructions in hardware, so no spacing instructions are required. Established (printed p. 285).

## Error behaviour

- A conflicting TLB write sets Status.TS and silently drops the clashing entries; there is no TLB shutdown. See [Conflicting entries and TLBR](#conflicting-entries-and-tlbr).
- TLBWI with Index above the number of entries is invalid and its result unspecified. Established (printed p. 299). The TLBR and TLBWI pseudocode take Index bits 5:0 only (printed pp. 298 to 299), and Index is a six-bit field, so on a 64-entry part every value the field can hold is in range; reading the entry as Index modulo 64 is the plain reading of the pseudocode (inferred). A part with an index above its entry count is not documented: unknown, and an emulator wrapping the value is making an approximation.
- PageMask outside the seven legal values leaves translation undefined. Established (printed p. 242).
- What a TLBR returns for an entry dropped for a conflict is unknown (see [Conflicting entries and TLBR](#conflicting-entries-and-tlbr)).

## Revision differences

| Part | EntryHi, EntryLo, FrameMask layout | Source |
|---|---|---|
| R10000 | as above | R10000 manual. Established. |
| R12000, R12000A, NEC VR10000/VR12000 | same | NEC UM4 chapter 11 repeats the registers; Appendix B lists 20 itemised differences and none touches the TLB, EntryHi, EntryLo or FrameMask, and Appendix C (R12000A) lists only mode bits and the syndrome register (printed pp. 345 to 358). Inferred: a differences list that ends in "other miscellaneous changes" cannot prove absence. |
| R14000, R16000 | not documented | No manual held (the Library has none under either name, searched by title on 2026-12-17). Linux gives both 64 entries, established. The NEC UM4 gives the VR12000A's FrameMask writable bits as 15:0 (printed p. 234) and its EntryLo PFN as 28 bits with UC in bits 63:62 (printed p. 213), the same as the R10000; applying those here is inferred. Unknown. |

Erratum 4 in the R10000 errata for revisions 2.3 to 2.5 is the one TLB item: a glitch in the compare logic that invalidates the instruction-TLB entry of the JTLB slot just written even when it should survive. It affects only performance (an extra refill from the JTLB) and the cycle-exact timing of lock-stepped processors, not results. Present in revision 2.4 and earlier, fixed in 2.5. Software that wants determinism can flush the ITLB before writing the JTLB. Established (R10000 errata 4).

The R10000 manual errata for version 1.1 also adds that on a virtual coherency exception the hardware invalidates the primary-cache lines in every other cache segment that would alias, at six cycles on top of the refill. Established (UM v1.1 errata, the note to the Virtual Coherency Exception section, page 321 of that edition; the exception is on printed p. 345 of version 2.0).

## Software expectations

See [What IRIX and the PROMs write](#what-irix-and-the-proms-write) for the FrameMask values by board, and [Why IRIX can keep software flags in EntryLo[33:32]](#why-irix-can-keep-software-flags-in-entrylo3332). In addition, for every implementation below `0x23` the IRIX 6.5.30 IP32 kernel assumes 64 entries with 54 random entries and writes Wired as ten at start-up, with no revision-dependent path (established, read from the shipped IP32 objects). Linux's R4000-family TLB code sets FrameMask zero and 64 entries for R10000 through R16000 (established).

## Errata and workarounds

See [Revision differences](#revision-differences) for the instruction-TLB erratum and its software work-around, and the manual's own warning about stale PFN bits after a TLB write ([TLB writes](#tlb-writes-unused-frame-bits-are-cleared)). Of the ten numbered items in the R10000 errata for revisions 2.3 to 2.5, erratum 4 above is the only one about the TLB.

## Unknown, and what would settle it

- FrameMask bits 31:16 and the reset value on the R14000 and R16000. A manual, or a write-then-read test after cold reset.
- The EntryHi and EntryLo read back from a conflict-invalidated entry, whether its PageMask survives, and whether an already-invalid entry that overlaps a new one is dropped and sets TS. A TLBR (and a Status read) after a conflicting write on a part. The R10000 errata through revision 2.5 and the manual were searched and are silent.
- The IP35 kernel's page-table entry layout (which bits its software flags use). The IRIX 6.5.7 source defines two layouts for the 64-bit entry on IP27-class boards: the standard one puts the software valid, dirty and reference-count flags at bits 32, 33 and 34, where the hardware reads bits 33:32 as frame bits, and pairs it with FrameMask `0xc000`; the extra-large build puts them at bits 34, 35 and 36, above the hardware frame field, and pairs it with FrameMask zero (established, source). The IP35 binary writes zero, which fits the extra-large layout, but its flag positions were not read; settled by reading the IP35 kernel's entry-building routines.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up](#bring-up) |
| interrupts | [Interrupts and exceptions](#interrupts-and-exceptions) |
| DMA and descriptor formats | Not applicable: the TLB translates processor addresses only; it is not a bus master and has no descriptors |
| byte order | Not applicable: TLB entries and CP0 registers are values, not memory images; only the page-table entries software builds sit in memory, in an operating-system layout |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: address translation handles no pixels |
| algorithms | [Lookup and page sizes](#lookup-and-page-sizes) |
| errata and driver workarounds | [Errata and workarounds](#errata-and-workarounds) |
| board wiring | Not applicable: the TLB is inside the processor and has no pins; the one board-level choice, the FrameMask value, is in [What IRIX and the PROMs write](#what-irix-and-the-proms-write) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 2 gaps fixed, 3 hardware-only, 3 model approximations listed below.

- FrameMask writes mask bits 15:0 on the R14000 and R16000 too (`cpu-defs.c.inc`); the page says their width is unknown.
- TLBR of a conflict-invalidated entry returns zero EntryHi and EntryLo and keeps the entry's PageMask (`r10k_helper.c`); the page rates that read-back unknown.
- A conflicting write over an already-invalid entry sets Status.TS (`r10k_helper.c`); the page says that is unknown.
