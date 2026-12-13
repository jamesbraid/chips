# R10000 family TLB: EntryHi, EntryLo, FrameMask, TLB writes and invalidation

This page covers the translation lookaside buffer of the MIPS R10000 family (R10000, R12000, R12000A, R14000, R16000, NEC VR10000 and VR12000): the width of the virtual page number in EntryHi, the physical frame number and uncached attribute in EntryLo, the FrameMask register (CP0 register 21), what a TLB write does to unused frame bits, what the chip does with conflicting entries, what a TLB read returns, and how IRIX programs all of it. It also answers the question of why IRIX can keep software flags in EntryLo bits 33:32 on an Origin 200 or Origin 2000 without turning them into node-number bits.

Nothing here was read from silicon or from a running machine.

## Sources and grades

- MIPS, *R10000 Microprocessor User's Manual*, version 2.0 (October 10, 1996), cited by section and printed page ("the R10000 manual"). Established is for the R10000.
- NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, U10278EJ4V0UM00 ("NEC UM4"). Chapter 11 repeats the R10000 manual's coprocessor 0 text with the same register layouts. Appendix B lists the R10000-to-R12000 differences and appendix C the R12000-to-R12000A differences. Neither lists a TLB, EntryHi, EntryLo or FrameMask change, so the R12000 and R12000A use the R10000 layout (inferred: absence from a differences list).
- NEC, *VR5000, VR10000 64-Bit Microprocessor Instruction User's Manual*, first edition, August 2000, U12754EJ1V0UMJ1 ("the NEC instruction manual"), TLBWI and TLBWR descriptions, printed pp. 198-200.
- IRIX source (6.5.7): the page-table-entry layout header, the per-board Frame Mask constants, the processor start-up code, the wired-entry routine for the per-processor data page and the IP27 PROM's TLB set-up routine. Established for what that source defines. Names used are the source's.
- Shipped binaries read for this page: IRIX 6.5.30 `unix.IP27` and `unix.IP35` start-up code; IP27 PROM 6.11 and 6.156 (CP0 writes only).
- Linux (`db2ddb871435`): `arch/mips/mm/tlb-r4k.c`. A software expectation.

No manual for the R14000 or R16000 is held. Every R14000 and R16000 statement below is inferred from the family and from what the shipped IP35 software does.

## EntryHi

- 64-bit layout: region R in bits 63:62 (00 user, 01 supervisor, 11 kernel), a reserved fill field in bits 61:44 (read zero, ignored on write), VPN2 in bits 43:13, zeroes in bits 12:8, ASID in bits 7:0 (R10000 manual section 14.9 and Figure 14-10). Established for the R10000.
- So the translated virtual address is 44 bits wide (the manual's "only the low 44 address bits are translated", chapter 16), VPN2 is 31 bits wide (VA[43:13], one entry maps an even and an odd page), and the ASID is 8 bits. In 32-bit addressing mode only the low 32 bits of EntryHi are used. Established for the R10000; inferred for the R12000, R12000A, R14000 and R16000.
- 
## EntryLo0 and EntryLo1

- Layout: uncached attribute UC in bits 63:62, reserved zero in bits 61:34, PFN in bits 33:6 (28 bits), cache algorithm C in bits 5:3, D in bit 2, V in bit 1, G in bit 0 (R10000 manual section 14.3, Figures 14-3 and 16-5). Bits 61:34 are stored as nothing and read as zero. Established for the R10000; inferred for the R12000 to R16000.
- PFN bits 33:6 are physical address bits 39:12 for a 4 KiB page, so the physical address is 40 bits wide. EntryLo[33:32] are physical address bits 39:38. These are inside the PFN field. They are driven to the system interface unless FrameMask removes them. Established for the R10000 (manual section 14.3: "the PFN fields span bits 33:6 of the 40-bit physical address").
- The UC field is driven on SysAD[59:58] for uncached doubleword, single-word, partial-word and accelerated block requests. In 32-bit user and supervisor mode only the low 32 bits of EntryLo are reachable, so UC cannot be loaded there (section 14.3). Established for the R10000.
- Bits 33:31 can only be written all zeroes or all ones from a 32-bit register load, because the register is sign-extended (section 14.3). Established.
- One G bit per entry: a TLB write stores EntryLo0[0] AND EntryLo1[0]. A TLB read puts that bit in both EntryLo registers (TLBR, TLBWI and TLBWR descriptions, printed pp. 298-300). Established.

## FrameMask (CP0 register 21)

- A new register with the R10000. It masks EntryLo bits before they are written into the TLB, for TLBWI and TLBWR only. A zero bit lets the matching EntryLo bit through; a one bit forces it to zero in the stored entry (R10000 manual section 14.18, printed p. 260). Established for the R10000.
- Bits 15:0 of FrameMask control EntryLo bits 33:18, which is physical address bits 39:24 for 4 KiB pages: FrameMask bit 15 masks EntryLo[33] (PA[39]) and bit 14 masks EntryLo[32] (PA[38]). Bits 31:16 are ignored on write and read as zero. Reset value zero after a cold reset (the cold-reset text lists "the FrameMask register is set to 0"). Established for the R10000; the NEC manual repeats the text for the R12000.
- So the writable bits are the low 16. The manual gives no further write mask. Whether bits 31:16 read as zero on the R12000A, R14000 and R16000 is not stated: inferred only.
- The R14000 and R16000 have no manual. Linux writes FrameMask to zero for R10000, R12000, R14000 and R16000 in its TLB set-up (`r4k_tlb_configure`), and the IRIX 6.5.30 IP35 kernel writes it too (see below). Software expectation that the register exists on all four parts; the writable width on the R14000 and R16000 is **unknown**, settled by an R14000 or R16000 manual or a write-then-read test of bits 31:16.

### What IRIX and the PROMs write

IRIX writes FrameMask once per processor in its start-up code, right after setting PageMask, the wired count and the extended context register. The value is a per-platform constant in the page-table header (IRIX source):

| Platform build | Value | Effect |
|---|---|---|
| IP27 (SN0), standard | `0x0000c000` | masks EntryLo[33:32], so software bits there never reach PA[39:38] |
| IP27 (SN0), extra-large memory build | `0x00000000` | "use the whole physical address space" (all of EntryLo[33:6] is PFN) |
| IP30 (Octane), 64-bit page-table entries | `0x0000c000` | same as IP27 |
| IP30, 32-bit page-table entries | `0x0000fc00` | masks EntryLo[33:28] |
| Other R10000 boards (IP28, IP32) | `0x0000fe00` | masks EntryLo[33:27] |

Read in shipped binaries (IRIX 6.5.30): `unix.IP27` (sha256 `cbdb02ea5d334eca...`) loads `0xc000` and writes CP0 register 21 at virtual `0xc000000000019000 + 0x1928` (boot processor) and `+0x2a7f8` (other processors); `unix.IP35` (sha256 `8404e226a649c622...`) loads zero and writes register 21 at `0xc000000000040000 + 0x1ce8` and `+0x25528`. Established for the code. So the IP35 kernel (Origin 300, Fuel, Tezro, Origin 350) uses the whole PFN field and runs with FrameMask zero, which fits the extra-large layout above (inferred: the IP35 kernel's page-table layout was not read).

The PROMs set FrameMask to zero themselves and do not mask anything while they run:

- IP27 PROM source: the routine that wires the PROM's own mapping sets PageMask to 16 MiB pages and writes zero to register 21 "for the life of the PROM" before it writes its first TLB entry (entry 62 maps virtual `0xc00000001fc00000` to the uncached PROM). The shipped images do the same: one `mtc0 $0,$21` in IP27 PROM 6.11 (payload offset `0x5b8c`) and in 6.156 (offset `0x594c`), each directly after `mtc0 $2,PageMask` with value `0x001fe000`. Established.

So a PROM diagnostic such as the Bridge sanity check runs with FrameMask zero: the PROM never sets a non-zero FrameMask, and the kernel sets `0xc000` only after it takes over (IP27 builds). A model that implements the register and honours the value written is correct for both: zero in the PROM, `0xc000` (IP27) or zero (IP35) in the kernel.

### Why IRIX can keep software flags in EntryLo[33:32]

On IP27 and IP30 the 64-bit page-table entry keeps its software "valid" flag in bit 32 and its software "dirty" flag in bit 33 (the extra-large IP27 layout moves them to bits 34 and 35, above the PFN). The kernel's wired-entry routine and its TLB-drop-in code write the whole entry straight into EntryLo with no mask. The kernel writes FrameMask `0xc000` so the hardware zeroes EntryLo[33:32] on every TLB write. Without that mask, bits 33:32 would be driven as PA[39:38] and a physical frame in node 0 would read as a frame whose node number is `0xc0` (PA[39:32] = 0xc0). So the node number `0xc0` seen at the per-processor data page mapping is the two software flags, not a node number read from any register, KLCONFIG, the global data area or the Hub. Established from the IRIX source and the shipped kernel's FrameMask write; the node-number reading of the symptom follows from the PFN width above.

The per-processor data page at virtual `0xffffffffffffc000` (`PDAPAGE`) is mapped by a wired entry whose entry carries both software bits, so a model that ignores FrameMask hands the wired entry the wrong physical address. Established (source).

The kernel wires this page with a fixed-index wired entry (`PDATLBINDEX`) at processor start, and later loads at fixed offsets (such as virtual `0xffffffffffffc020`) are inside it. Established (source).

### Where the PROM gets a NASID for TLB entries: it does not

IP27 PROM 6.156 (IRIX 6.5.30) contains exactly two TLB write instructions: a clear-all loop (entries 63 down to 0 invalidated, `0xbfc058e0`) and one generic entry writer (`0xbfc05818`), called from four sites (`0xbfc05978`, `0xbfc059f4`, `0xbfc05a70`, `0xbfc05b08`). Every call passes constants: indexes 62, 61 and 60 at the first three sites and fixed small values at the fourth, with virtual base `0xc00000001fc00000`-region addresses and EntryLo words such as `0x007f0012` and `0x0006802e` that carry no node number. So the PROM reads no NASID, KLCONFIG, global-data or Hub field to build a TLB entry, and it builds no entry for the kernel's per-processor page. Established (whole payload searched for TLB writes; the four call sites' arguments read).

A physical frame of `0xc0065c` for the page at `0xffffffffffffc000` therefore cannot come from the PROM. The kernel builds that entry itself (see "Why IRIX can keep software flags" above): its page-table entry holds two software flags in EntryLo[33:32], which read as PFN bits `0xc0` unless FrameMask hides them. A model that applies FrameMask `0xc000` on the kernel's TLB writes removes the 0xc0.

## TLB writes: unused frame bits are cleared

In the R4400 a TLB write stored the whole PFN. In the R10000 "the lower bits not used for address translation are forced to zeroes during a TLB write", where the number of unused low PFN bits depends on PageMask. A later TLBR may therefore not return what was written (R10000 manual TLBWI and TLBWR descriptions, printed pp. 299-300). Established for the R10000.

The same sentence appears in the NEC instruction manual's TLBWI and TLBWR text with "the R5000 and the R10000", so the R5000 clears them too (**established** for the R5000 by that manual; the VR5000 user's manual's own TLBWI and TLBWR text, U11761EJ6V0UM, 6th edition, printed p. 79, does not repeat it). The R5000's own manual is silent; the NEC instruction manual is the only source. See [the R5000 page](../r5000/README.md#joint-tlb).

## Conflicting entries and TLBR

- A TLB write that presents an entry matching more than one existing entry sets Status.TS, and "any TLB entries that allow multiple matches, even in the Wired area, are invalidated before the new entry can be written", so there is no multiple-match exception or shutdown (R10000 manual, "Avoiding TLB Conflict", chapter 16, printed p. 330). Established for the R10000.
- The manual does not say how an entry is invalidated or what a TLBR of an invalidated entry returns. In particular it does not say whether the stale PageMask of the dropped entry is kept. **Unknown**, settled by a TLBR of an entry after a conflicting TLBWI on a part, or by an R10000 errata note (the Library holds the errata lists as PostScript and they were not opened for this page).
- TLBR returns PageMask, EntryHi with the mask bits cleared (`EntryHi and not PageMask`), and both EntryLo registers with the G bit in each (R10000 manual section 14.35, printed p. 298). Established.

## Questions this page answers

Where a question asks about our own R10000 model, that part is not hardware and is not answered here; the hardware contract the model must meet is above.

- TLB widths: VPN2 is bits 43:13 of EntryHi (44-bit virtual addresses); FrameMask writable bits are 15:0 (covering EntryLo 33:18); EntryLo PFN bits 33:6 and UC bits 63:62. Established for the R10000, inferred for the R12000 and R12000A (no difference listed), inferred for the R14000 and R16000.
- Which physical bits the PFN drives and where software bits begin: PFN is EntryLo[33:6], PA[39:12]; EntryLo[33:32] are inside it and are removed only by FrameMask; bits 61:34 are not stored. The standard IP27 page-table entry's frame mask is `0xffffffc0` (26 bits, PA[37:12]) with the software flags above it.
- Does the PROM write FrameMask: yes, zero, at its TLB set-up, before any diagnostic.
- Is the FrameMask fix the same as the fix for the per-processor data page bus error: yes, see "Why IRIX can keep software flags".

## Unknown, and what would settle it

- FrameMask bits 31:16 and the reset value on the R12000A, R14000 and R16000. A manual, or a write-then-read test after cold reset.
- The contents of an invalidated entry on TLBR (PageMask and EntryHi). A TLBR after a conflicting write on a part.
- The IP35 kernel's page-table entry layout (which bits its software flags use). Reading the IP35 kernel's entry-building routines.
