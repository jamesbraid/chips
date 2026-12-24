# R10000 family caches: Index Load and Store Data, the secondary doubleword order and the primary instruction cache word

This page records what the CACHE index operations store and return for the R10000 family's primary instruction cache and secondary cache, as far as the manual and the shipped IP35 PROM settle it. Bit-0 way selection and Hit versus Index operations are on [the CP0 page](../r10000_cp0/README.md#cache-instruction-bit-0-of-the-offset-and-address). The cache geometry per O2 module is on [the O2 cache page](../../platforms/ip32/cpu-cache.md). The IP35 PROM routine that uses these operations to stage its own code, with the simulation record, is [the IP35 cache staging question](../../questions/ip35-prom-cache-staging.md).

Also searched as: R10000 cache, R10000 L1 cache, R10000 L2 cache, cache-as-RAM, cache coherence, CCA 3, CCA 5, coherent exclusive on write, cacheable noncoherent, SysState, intervention, upgrade request, soft reset cache contents, instruction cache fetch, I-cache, R10000, R12000, R14000, R16000, CACHE instruction, Index Store Data, Index Load Data, Index Store Tag, TagLo, TagHi, ECC register, predecode, 36-bit instruction word, primary instruction cache, secondary cache staging, cache-as-RAM, way bit.

Sources and grades: MIPS, *R10000 Microprocessor User's Manual*, version 2.0, sections 10.17 to 10.22 and 14.21 to 14.23 (Figures 14-28 to 14-33). The shipped IP35 PROM 6.210 and IP27 PROM 6.156 (what they do with the operations; software expectations about the hardware). Linux and manual text are as named. The NEC VR10000 series user's manual, fourth edition (U10278EJ4V0UM, "NEC UM4"; the Library also holds it as the VR12000A manual) covers the R12000, and its appendix B differences are listed under Revision differences below; where appendix B is silent the R10000 text is inferred to apply to the R12000. No R14000 or R16000 manual is held.

## Short answers

- Secondary-cache Index Store Data and Index Load Data move one doubleword per operation through the TagLo, TagHi and ECC registers. The manual's order is TagHi = doubleword bits 63:32, TagLo = bits 31:0 (Figure 14-33, section 14.23). The IP35 PROM's staging routine behaves the opposite way (it loads a flash doubleword with the first big-endian word in the high half and writes the high half to TagLo and the low half to TagHi), and in a simulation of that routine only that order reproduces the flash image ([Refill order evidence](#register-widths-predecode-evidence-and-what-each-guest-stages)). If the PROM works on silicon, the hardware is probably not the manual's order for the path from the secondary data array to a primary-cache refill: the word held in TagLo reaches the lower address. This is a reading that fits the PROM, not manual text, and it rests on a simulation, not a measurement. Rating: **inferred**, contradicting the manual's register figure. A test that stages one word in TagHi and another in TagLo of one doubleword and reads the lower address with a cached word load on a real R10000 would settle it.
- Address order of the doubleword. The manual fixes only bit positions: TagLo carries doubleword bits 31:0 and TagHi bits 63:32 (NEC UM4 U10278EJ4V0UM, Figure 11-34, printed p. 272; ISUM U12754EJ1V0UMJ1, sections 1.4.24 and 1.4.27, printed p. 30). It does not say which word sits at the lower byte address, how a fetch picks its 32 bits, or how endianness applies to Index Load or Store Data. Config.BE (MemEnd, NEC UM4 Table 8-1, printed p. 181) sets only the memory system's byte order. Rating: established for the bit mapping; unknown for the address order. Section 6.12 (printed p. 110) orders bus doublewords against the data array in bit terms only.
- Operand translation. Every CACHE operation's virtual address (base plus signed 16-bit offset) is translated to a physical address through the TLB, and a mapped operand can take a TLB refill or invalid exception on load (never a TLBS or Mod); an unmapped address avoids the TLB exceptions. For a primary Index operation the set comes from untranslated virtual address bits and the way from VA[0]; for a secondary Index operation the set is PA[cachesize-2:blocksize] of the translated address and the way is PA[0]. Established (R10000 manual, CACHE instruction description, section 14.27, and section 10.1). Every secondary Index operand in the IP35 staging routine is an unmapped xkphys alias, so there translation is the identity on the low 32 bits and the staging routine does not exercise the mapped case.
- What range the IP35 staging routine covers at each of its eight call sites, and the one hand-built word (`jr $10` at physical `0x1fc04f10`), are tabulated in the staging question. Established, from the code and its simulation.
- Index Store Data (I) writes a 36-bit word (TagHi[3:0] are bits 35:32, TagLo bits 31:0) and Index Load Data (I) returns 36 bits per instruction, four more than the instruction (manual sections 10.17 and 10.20). The words the PROM stores from its table are the predecoded form of an instruction, not the instruction: layout and class table below. Established for the manual's 36 bits; inferred that the table words are the hardware's own predecode.
- Is predecode a function of the instruction alone: the 49 distinct table words follow one layout against the flash instructions at the same addresses (established for those words), so a model may predecode on refill from the instruction word. The inverse, how a fetch hit turns the stored word back into the executed instruction, is **unknown**: no source describes it. A model must either decode the seen classes or keep the architectural word beside the 36-bit value. What would settle the inverse: an Index Store Data (I) of a chosen 36-bit word followed by a fetch from that line on a real R10000, comparing the executed instruction with the word stored (varying the class bits), or an R10000 document that describes the predecode.
- The PROM does not transform instruction words in software: every Index Store Data (I) in the three PROMs stores a direct table word, a readback from Index Load Data (I), a test pattern, or zero (table in the next section). Established.
- Zero fill: the IP35 and IP27 PROMs clear the primary instruction cache with Index Store Data (I) of all-zero TagHi, TagLo and ECC. All-zero is the nop word. Whether zeroed lines are the final state before the first refill is **unknown** from these PROMs: they show the clear, not what the hardware fetches afterwards. What would settle it: after a clear on a real R10000, an Index Load Data (I) of the cleared lines and a fetch from a zero-tagged address, to see whether the line stays invalid and refills from the secondary cache or memory.
- Refill victim: the staging routine marks way 1 Invalid and way 0 Valid with a non-matching tag and then reads back from way 1, which works only if a refill picks an Invalid way before a Valid one. Rating: inferred (the manual gives least-recently-used replacement and a one-bit LRU field in each primary tag, in TagLo bit 3 for the instruction cache, which Index Invalidate and the hit operations leave unchanged; the manual says the field marks the least recently used way but not which value means which way or when it is updated, and its footnote says the exact LRU behaviour is affected by speculative execution, so the update rule cannot be stated from the manual: unknown).
- ECC and parity: the secondary data check matrix is in the manual (Table 9-5, printed p. 178; established, listed on [the secondary-cache ECC page](../r10000_secondary_cache_ecc/README.md#check-bits-for-the-secondary-data-array)). Index Store Data (S) stores ECC[9:0] as software gives it, so the IP35 staging routine computes its own check word from a mask table at `0x1fc04f80`: the upper 64 bits of each of the nine masks at `0x1fc04f88` to `0x1fc04fc8` equal the manual's ECC[8] to ECC[0] masks byte for byte (established, compared for this page); the lower halves are not stored in that form and were not matched. The primary parity bit travels through ECC[0]. Index Store Data (I) stores ECC[0] as given (the pattern test stores bits that do not follow parity), so the cell is writable, not computed.

## Primary-I word format

Question. The 36-bit words some PROM code stores with Index Store Data (I) are not a plain instruction in TagLo with
four extra bits in TagHi. What do they look like, and where do they come from?

Short answer. Established from the code: the PROM does not transform instruction words in software. The only
36-bit words that are not raw flash words come from a table in the PROM (0x1fc89a20 to 0x1fc8a0a0), loaded verbatim by a
separate routine at 0x1fc028cc. The routine of this page stores the words it reads back with Index Load Data (I)
unchanged. Established by exact comparison with the flash instructions at the same addresses: the table words follow
one layout (the 26 non-opcode instruction bits rearranged, the 6-bit opcode replaced by 10 bits, the parity bit the
even parity of all 36). Inferred: that the table is the hardware's own predecode output (a capture of what the cache
holds after a refill) rather than something generated another way. [`retools/tools/chips/predecode_table.py`](../../retools/tools/chips/predecode_table.py) reproduces the
numbers below from the unpacked IP35 PROM (`promkit unpack --label`, the `ip35prom` segment).

**1. Every Index Store Data (I) in the three PROMs, and the source of what it stores** (code areas only, found by
scanning for the encoding and reading the surrounding instructions):

| PROM | Site | TagHi, TagLo, ECC come from | Label |
| --- | --- | --- | --- |
| IP35 6.210 | 0x1fc02934 (routine 0x1fc028cc, called from 0x1fc00de8) | `lwu` of a 12-byte triple in the table at 0x1fc89a20 per word, sixteen per line, eight lines; before each line `cache 8` with the table's tag; direct flash data, no transform | established |
| IP35 6.210 | 0x1fc04d44, 0x1fc04d4c (this page's routine) | Index Load Data (I) at 0x1fc04d40 and 0x1fc04d48, nothing in between; hardware readback of a line refilled from the secondary cache | established |
| IP35 6.210 | 0x1fc02c90, 0x1fc02c94 (test at 0x1fc02c2c) | pattern table at 0x1fc8a130 (all ones, 0xaaaaaaaa, 0x55555555, 0; TagHi 0xf, 0xa, 0x5, 0; ECC bit 1, 0, 1, 0); stored then read back with Index Load Data (I) and compared on both ways | established |
| IP35 6.210 | 0x1fc02f60, 0x1fc02f64 | TagHi, TagLo, ECC all zero (0x1fc02f18 to 0x1fc02f20): clears the cache | established |
| IP27 6.156 | 0x1fc03210, 0x1fc03214 | pattern test, same shape as the IP35 test (table at 0x1fc74b30) | established |
| IP27 6.156 | 0x1fc034cc, 0x1fc034d0 | zero (the same clear) | established |
| IP30 4.17 | 0x1fc01908 and 0x1fc31cd8 (32 operations each) | zero | established |
| IP30 4.17 | 0x1fc174d4, 0x1fc4b3e4 | a library routine storing the TagHi/TagLo/ECC its caller passes in memory | caller-supplied, not decoded |

No instruction between a load of a flash word and an Index Store Data (I) shifts, masks or inserts bits: the table words
are used as they are, and the copy routine's words are the hardware's. So the PROM does not transform. The table words
sit beside the flash instruction at the same address and follow one regular layout (established); that they are
the hardware's predecode of that instruction is inferred from the regularity and from the PROM storing them without
change, not shown by anything in the PROM or the manual.

**2. Table words beside flash instructions.** The table's eight lines are tagged at 0x1fc027c0 to 0x1fc029ff through
0xa80000001fc0xxxx (way 0). Lines 0 to 4 (0x1fc027c0 to 0x1fc028ff) carry TagLo 0x01fc024c (tag PA[35:12] = 0x1fc02,
state Valid) and the predecoded words of the code at those addresses. Lines 5 to 7 carry TagLo 0 (Invalid) and zero words. 49
distinct nonzero instruction words are in the five valid lines; samples (TagHi:TagLo is the stored 36-bit value, ECC the parity bit):

| Address | Flash instruction | Stored TagHi:TagLo | ECC |
| --- | --- | --- | --- |
| 0x1fc0280c | 0x24040002 `addiu $4,$0,2` | 0x3:44200004 | 0 |
| 0x1fc02818 | 0x24040022 `addiu $4,$0,0x22` | 0x3:46200004 | 1 |
| 0x1fc027c0 | 0x240400f7 `addiu $4,$0,0xf7` | 0x3:47718004 | 0 |
| 0x1fc028b4 | 0x00021438 `dsll $2,$2,16` | 0x1:03880042 | 1 |
| 0x1fc027cc | 0x03e0c825 `or $25,$31,$0` | 0x3:02507c19 | 1 |
| 0x1fc028c4 | 0x03e00008 `jr $31` | 0x8:20807c00 | 0 |
| 0x1fc027c4 | 0x0bf007d9 `j 0x1fc01f64` | 0x8:299ffe00 | 1 |
| 0x1fc027e8 | 0x0ff01260 `jal 0x1fc04980` | 0x8:0e04fe02 | 1 |
| 0x1fc027f4 | 0x4080c806 `mtc0 $0,$25,6` | 0x7:e0601019 | 0 |
| 0x1fc028ac | 0x3c02c000 `lui $2,0xc000` | 0x3:5c000302 | 1 |
| 0x1fc028fc | 0xdc4c0000 `ld $12,0($2)` | 0x6:dc00080c | 0 |
| 0x1fc02840 | 0xbc8b0000 `cache 0xb,0($4)` | 0x6:bc001160 | 1 |

Layout, with `f` the flash word and `p` the 36-bit stored word (TagHi[3:0] is bits 35:32). Established for all 49 words
except four (below), by exact comparison of bits 25:0:

- `p[25:20] = f[5:0]` (funct, or immediate bits 5:0), `p[19:15] = f[10:6]` (shift amount, or immediate bits 10:6),
  `p[14:10] = f[25:21]` (rs), and the two remaining five-bit groups f[20:16] and f[15:11] fill `p[9:5]` and `p[4:0]`.
- `p[4:0]` holds the destination register. For the operations that write rt (`addi`, `addiu`, `ori`, `lui`, `daddiu`, `ld`
  in the sample) `p[4:0] = f[20:16]` and `p[9:5] = f[15:11]`. For the others (SPECIAL, `jr`, `j`, `jal`, `mtc0`, `cache`, the
  conditional branch, all in the sample) `p[4:0] = f[15:11]` and `p[9:5] = f[20:16]`.
- The 6-bit opcode is not stored. `p[28:26] = f[28:26]` (opcode bits 2:0) in every sample; `p[35:29]` is a 7-bit class that
  depends on the opcode and, for SPECIAL, on the function. Established (`p[35:26]`): `jr` 1000001000, `or` 0011000000, `dsll` and
  `dsll32` 0001000000, nop 0000000000, op 1 (branch on rs) 1110001001, `j` 1000001010, `jal` 1000000011, `addi` 0011010000,
  `addiu` 0011010001, `ori` 0011010101, `lui` 0011010111, `daddiu` 0011110001, `mtc0` 0111111000, `cache` 0110101111, `ld`
  0110110111. Only these opcodes were sampled, so the class encoding is known for them and not beyond: it is an expansion of
  the opcode into 10 bits (the four extra bits and the six that replace the opcode), and it groups by kind (ALU
  immediate, memory, branch or jump, coprocessor 0) but this sample does not give the individual bits a name.
- ECC[0] equals the even parity of the 36 stored bits in all 49 words (the bit is 1 when the data has an odd number of ones).
  The pattern test stores ECC bits that do not follow this rule (all ones with ECC 1, 0xaaaaaaaa with 0), so the cell is
  directly writable and not computed on Index Store Data (I).
- Four words do not equal the flash instruction at their address (established). All four are `daddiu` (opcode 0x19, class 0x1e): the ones at 0x1fc028d8 and
  0x1fc028f0 decode, through the layout, to immediate 0x1fc8 (flash has 0x1fc9), and those at 0x1fc028e0 and 0x1fc028f8
  to 0x7620 and 0x7ca0 (flash has 0x9a20 and 0xa0a0, which as signed immediates are the low parts of the table address 0x1fc89a20 and its end 0x1fc8a0a0). Every other field of those four follows the layout. The staged
  line is therefore not byte-equivalent to flash there. Inferred, not shown: that the table was produced from a build
  whose address constants differed (the first constant pair decodes to 0x1fc87620, an address that is not this image's table);
  the observation is only that these four immediates differ from flash.

For the sample words the extra bits are not a bit inserted inside the instruction: the instruction fields are permuted and
the opcode is expanded. Example: `addiu $4,$0,2` is 0x3:44200004; opcode 001001 becomes class 0011010001 at bits 35:26, immediate
2 sits at bits 25:20 and register 4 at bits 4:0. `lui $2,0xc000` (0x3c02c000) is 0x3:5c000302: rt = 2 at bits 4:0, immediate bits 15:11 (11000 = 0x18) at bits 9:5.

**Class table, p[35:29] (inferred, from the 80 slots of the five Valid lines).** Each row pairs a class value with the
instructions the flash holds at the addresses whose table word carries it (the pairing is observed; that the class means
this opcode for any other occurrence is inferred). p[28:26] is f[28:26]. "Bits 4:0" says which instruction field sits in
p[4:0]: rt (`f[20:16]`, the operations that write rt) or the rd position (`f[15:11]`: SPECIAL rd, a branch offset's top bits,
`mtc0` rd, `cache`/`jal` bits). [`predecode_table.py`](../../retools/tools/chips/predecode_table.py) prints these rows.

    class  opcode / funct                         f[31:29]  bits 4:0  p[28:26]            words  source
    0x00   SPECIAL funct 00 (sll; the nop)        000       -         000                 14     table lines 0-4
    0x08   SPECIAL funct 38 (dsll), 3c (dsll32)   000       rd        000                 10     table lines 0-4
    0x18   SPECIAL funct 25 (or)                  000       rd        000                 2      table lines 0-4
    0x1a   op 08 addi, 09 addiu, 0d ori, 0f lui   001       rt        000,001,101,111     13     table lines 0-4
    0x1e   op 19 daddiu                           011       rt        001                 12     table lines 0-4
    0x35   op 2f cache                            101       rd        111                 12     table lines 0-4
    0x36   op 37 ld                               110       rt        111                 1      table line 4
    0x3f   op 10 mtc0                             010       rd        000                 12     table lines 0-4
    0x40   op 03 jal                              000       rd        011                 1      table line 0
    0x41   SPECIAL funct 08 (jr), op 02 (j)       000       rd        000 (jr), 010 (j)   2      table lines 0, 4
    0x71   op 01 (REGIMM, branch on rs)           000       rd        001                 1      table line 4
    0x7f   (pattern data, TagHi:TagLo 0xf:ffffffff, ECC 1)       pattern self-test table 0x1fc8a130
    0x55   (pattern data, 0xa:aaaaaaaa, ECC 0)                   pattern self-test table
    0x2a   (pattern data, 0x5:55555555, ECC 1)                   pattern self-test table
    0x00   (pattern data, all zero, ECC 0)                       pattern self-test table

**The classes the staged loop at 0x1fc027f4 to 0x1fc028c8 executes (0x00, 0x08, 0x1a, 0x1e, 0x35, 0x3f, 0x41, 0x71): a model that executes the 36-bit word, not TagLo, must decode these eight. All are in the table above.** Class 0x1a is covered in the second bullet below.
- 0x00 is the nop (`sll $0,$0,0`, 14 of the 80 slots in the Valid lines) and also every word of the three Invalid lines
  (all 48 table triples there are zero, TagLo 0 so the lines are Invalid and never fetched) and the zero entry of the pattern
  table. An all-zero 36-bit word is the nop; no other word carries class 0x00 except `sll` with nonzero fields, none in the table.
- 0x08 `dsll`/`dsll32`, 0x1e `daddiu`, 0x35 `cache`, 0x3f `mtc0`, 0x41 `jr`/`j`, 0x71 branch on rs (op 1): these are the
  opcodes of the code the PROM runs from the staged lines (by reading the code, not simulated): after the table is loaded, 0x1fc0295c jumps (`jr`) to
  0x980000001fc027f4, which executes table lines 0 to 4 (the `mtc0` sequence at 0x1fc027f4 to 0x1fc02824, the `dsll`
  and `cache` words through 0x1fc02884, the `daddiu`/`dsll` address building, the `jr $31` at 0x1fc028c4).
  Class 0x1a does run (established, from the instructions in that loop: `ori` at 0x1fc027fc, 0x1fc02804 and
  0x1fc02830, `addiu` at 0x1fc0280c, 0x1fc02818 and 0x1fc02824, `lui` at 0x1fc0282c and 0x1fc028ac, `addi` at
  0x1fc02898; that the staged words carry class 0x1a is the pairing in the class table, inferred). The loop holds
  no `or`, `ld` or `jal`, so classes 0x18, 0x36 and 0x40 are carried by the table but not run by the loop at
  0x1fc027f4 to 0x1fc028c8 (established, from the instructions; the loop was read, not simulated).
  Inferred: no guest executes classes 0x18, 0x36, 0x40 or the `j` form of 0x41 from a table word; those lines are tagged Valid but not reached by that loop. A second route enters earlier, at 0x1fc027cc (`or $25,$31,$0`, the `jal` at 0x1fc027e8 and `or $31,$25,$0` at 0x1fc027f0, then the same loop from 0x1fc027f4; instructions re-read in the 6.210 image for this page). One reading describes it as running the loop from copies of refilled words, with the `or` at 0x1fc027f0 covered by the raw form. Which caller enters at 0x1fc027cc was not traced, so whether that route executes any of those table words is unknown.
- Not instructions: 0x7f, 0x55, 0x2a, and the zero entry. They come from the pattern test (0x1fc02c90), which stores them,
  reads them back and compares, through the 0xa800000000000000 alias on both ways; the self-test is the only reader.
  Inferred: never fetched as code.

**Other sources on the paths a Fuel takes.** The table loader at 0x1fc00de8 is reached by straight-line code from the
cache clear at 0x1fc00de0 after the pattern test, and I found no branch between 0x1fc00c88 and 0x1fc00de8 that depends on
a board-type value (the conditionals there test the pattern-test result, and the low bit of the 8-byte read at
0x9200000001000020 only picks which of two LED slots is written). Earlier branches in the reset code (0x1fc00604 to
0x1fc0064c, 0x1fc00c4c) test Status and Config values and a call result and can bypass it; I did not trace a board-type
read to them, so that a Fuel runs the loader is not shown here. The other Index Store Data (I) source on the staging
paths is this page's routine (0x1fc04d44, 0x1fc04d4c), whose words are hardware readbacks of whatever it staged: a model that predecodes
needs a class for every opcode in the staged range, and the table does not give them all. Opcode/funct values in the
ranges the eight call sites stage that have no class in the table (data words in a range included): routine itself
(0x1fc04980 to 0x1fc04f3f) funct 09 16 24 26 2b 2f 3a 3e and ops 04 05 07 0b 0c 11; 0x1fc027e8 none; 0x1fc03490
funct 24 26 27 2d 3a 3e and ops 04 05 0c 0e 3f; 0x1fc036dc funct 26 27 2d 3a 3e and ops 04 05 0c 0e 3f; 0x1fc0394c funct 24 2d
3a and op 05; copy: funct 24 and ops 04 05 3f; verify: funct 2d and ops 04 05 3f (`beq` 04 and `bne` 05 are among them).
The opcodes listed here have no class in this PROM's table, so a model cannot decode them from it; it does not need them if it keeps the architectural word.

**3. The simulator's hit path.** The simulator returned `TagLo` as the instruction word on every primary hit
(`e['w'][wi] & 0xffffffff`) and kept TagHi's four bits unused. That is correct only for the routine it ran: it models
the refill as copying the secondary data words unchanged, so Index Load Data (I) returns the raw flash word in TagLo
and Index Store Data (I) stores it back, which is why every fetch equalled flash. It did not run the table routine at
0x1fc028cc (reached from the reset path at 0x1fc00de8, not from the eight call sites this page covers), and it had no
predecode, so the table words (TagLo 0x44200004 for an `addiu` that flash holds as 0x24040002) were never presented to it.
Executing TagLo as the instruction would be wrong for every one of those table words. Inferred: on silicon the refill
predecodes and the routine copies the predecoded words, so the staged lines hold predecoded words for the copy path too and the
instruction executed is the decode of those words, not TagLo. Nothing read shows the value Index Load Data (I) returns for a
word that came from an ordinary refill; the manual's text on it is **unknown** (see [the O2 cache page](../../platforms/ip32/cpu-cache.md#primary-instruction-cache)). An Index Load Data (I) of a line just refilled by an ordinary fetch, on a part, would settle it.

**Consequence for a model.** Either keep the primary instruction cache data opaque and self-consistent (store what Index
Store Data (I) gives, return it from Index Load Data (I), and execute by decoding it with the layout above, which needs
the class bits for the opcodes it meets), or hold the architectural word beside the 36-bit value and execute that. In
the second case the table's words need the architectural word from the table, not from TagLo, and the four
mismatched immediates above must be reproduced if the code that uses them runs from the cache. The layout above is exact for the
sampled opcodes and a model cannot derive it from the manual, which says only that the word is 36 bits.

## Bring-up and reset state

- **Cold reset.** A power-on or cold reset initialises all internal state, but the Cold Reset exception text says the caches and the TLB may be in an undefined state when the handler starts. The manual gives no post-reset tag, state or parity image. Established (R10000 manual pp. 161 and 336). So a cold-reset value for any cache array is **unknown**; software must initialise the tags before relying on residency.
- **Soft reset.** The caches, the general, CP0 and CP1 registers are kept, and only the external interface is initialised. A soft reset exception handler runs uncached and uses CACHE operations to dump the caches; normal operation resumes only after a cold reset. An interrupted multi-cycle operation can leave the cache state inconsistent. Established (pp. 163 and 337).
- **What the PROMs do first.** The IP35 6.210 and IP27 6.156 PROMs clear the primary instruction cache with Index Store Data (I) of zero and the IP30 4.17 PROM does the same (table above), then stage their own code into the caches with Index Store Tag and Data before main memory is usable. The IP35 routine is [the staging question](../../questions/ip35-prom-cache-staging.md); the IP27 side is [the IP27 boot status and cache-as-RAM page](../../software/firmware/ip27/prom-boot-status-and-cache-as-ram.md). Established, from shipped PROM code.
- **Fetch hazard after changing code.** A CACHE operation completes before later loads and stores, but instruction fetch is not serialised with it. After changing executable code the manual advises running a CP0 instruction and then a jump register before relying on the new instruction. Established (R10000 manual pp. 189 and 289).
- **Unknown, and what would settle it:** whether zeroed primary lines are the state a first refill sees (a read of the cleared lines on a part, as the zero-fill item above says); the cold-reset array contents (a tag read at reset before any software write, a last-resort physical test).

## Instruction fetch and the primary instruction cache

Established for the R10000 (R10000 manual pp. 17, 46-48, 53-54, 67, 71, 113, 188-202, 287-289 and 345), unless marked.

- **Geometry.** A separate 32 KiB, two-way instruction cache with 64-byte lines, indexed by VA[13:6] and way VA[0]. It uses physical tags and holds a subset of the unified secondary cache. Replacement is least-recently-used, but speculative fetch affects the victim, so two refills do not give a predictable victim.
- **Fetch and refill.** An instruction fetch checks the instruction cache and never the data cache. A miss reads a 16-word line from the secondary cache, and a secondary miss fetches a block from the system interface. Executable content therefore lives in the instruction cache's own line: fetching straight from memory, or from the data cache after an instruction-cache hit, is not what the hardware does.
- **Instruction and data separation.** A cached store updates the data cache path and can leave the instruction cache holding the old instruction. Primary data writeback goes to the secondary cache and an instruction refill reads the secondary cache. Hit Invalidate (I) changes only the matching instruction-cache entry; invalidating a secondary block invalidates its primary instruction and data subsets. Whether invalidating a data entry leaves the instruction entry valid is the open item on the O2 cache page.
- **Cache algorithm and fetch.** The algorithm comes from the TLB entry, Config K0 or xkphys VA[61:59] by segment. Algorithm 2 bypasses both cache levels for loads and stores. An uncached instruction fetch, like an uncached load, issues a processor double/single/partial-word read request on the system interface (printed p. 115; NEC UM4 p. 131). The manual does not say whether such a fetch first looks in the primary instruction cache: **unknown**. A CACHE operation on an uncached operand is undefined.
- **Index maintenance.** Index Invalidate (I) (`0x00`) clears the way chosen by VA[0] at the index without changing LRU. Index Load Tag (I) (`0x04`) and Index Store Tag (I) (`0x08`) move the tag fields in TagLo and TagHi. TagLo[31:8] is PTag0 (physical address bits 35:12), TagLo[6] is the Valid state, TagLo[3] is LRU, TagLo[2] is the even parity of the state field, TagLo[0] is the even parity of the tag, and TagLo[7], [5:4] and [1] are reserved and read zero; TagHi[3:0] is PTag1 (physical bits 39:36) (R10000 manual Figure 14-28, printed p. 279). LRU is defined as which way of the set is least recently used, so it is one bit per set that appears in the TagLo of either way's tag, not a per-way flag; its encoding (which value names which way) is not stated, and whether both ways of a set return the same bit is inferred from that wording. Established for the R10000 except as marked. Hit Invalidate (I) (`0x10`) compares both ways with the translated address and invalidates only a matching valid entry. Index Load Data (I) (`0x18`) and Index Store Data (I) (`0x1c`) address one 36-bit word by VA[13:2] and VA[0]; Index Store Data bypasses predecode. The primary data forms, Index Load Data (D) (`0x19`) and Index Store Data (D) (`0x1d`), move one 32-bit data word through TagLo, and the way is chosen by address bit 0 as for the other Index operations. Established (R10000 manual printed pp. 283, 287-288).
- **Exceptions.** A CACHE operation needs usable CP0, and can take a TLB refill, TLB invalid or privilege address error; it never takes a TLB modified or watch exception. The manual's page 189 both assigns address error to some low address bits and says CACHE operations are not checked for alignment, so the low-bit fault rule is **unknown** (see the O2 cache page).
- **Aliases.** The secondary tag records VA[13:12]. A cached access through a different virtual index to the same physical block makes the hardware invalidate the primary lines at the old index and record the new one. The R10000 raises no virtual coherency exception.
- **O2 note.** The exact `BadVAddr` value after a CACHE-raised TLB exception is **unknown** (same open item as on the O2 cache page).

## Coherent cache contract (CCA 3 and CCA 5)

What the R10000 does for cacheable data accesses and the coherence traffic around them, from the R10000 manual (version 2.0; printed pages in brackets). Established for the R10000; the R12000 is not checked and the R14000 and R16000 are inferred only. The processor-side rules the IP32 page already carries (response states, the external request table and the pending-request conflicts) are on [the O2 cache page](../../platforms/ip32/cpu-cache.md#coherent-block-reads-and-external-coherence).

- **Which algorithm.** A mapped access takes the algorithm from EntryLo C, kseg0 from Config K0 and xkphys from VA[61:59]. 3 is cacheable noncoherent, 5 is cacheable coherent exclusive on write. The selected algorithm reaches the cache unchanged; 5 is not rewritten to 3. [p. 53]
- **Resident states.** Both data-cache levels use Invalid, Shared, CleanExclusive and DirtyExclusive. A primary block's state matches its secondary block, but its data can be newer (the manual's Inconsistent). A primary writeback updates the secondary cache before a secondary writeback reaches memory, and any intervention that returns dirty data includes those newer primary bytes. [pp. 48-52, 58, 141-142]
- **External requests and the primary instruction cache.** An exclusive intervention or an invalidate that hits a block also
  invalidates a resident primary instruction block. The manual's list of events that change an instruction-cache block's state
  includes "external intervention exclusive and invalidate requests" (R10000 User's Manual v2.0, printed p. 47; state responses in
  Table 6-27, p. 142; subset rules pp. 49 to 52). Established for the R10000. The rule applies to every resident primary subset:
  a shared intervention first collects the newer primary data bytes before the block gives up dirty ownership. The manual names no
  instruction-cache effect for a shared intervention.
- **Secondary-miss requests.** Load miss: noncoherent block read (CCA 3) or coherent block read shared (CCA 5). Store miss: noncoherent block read (CCA 3) or coherent block read exclusive (CCA 5). A store hit to Shared issues an upgrade; to CleanExclusive it becomes DirtyExclusive silently; to DirtyExclusive it stays. A primary miss satisfied by the secondary cache issues nothing externally. [Table 4-2 p. 57; pp. 50, 52, 54]
- **Completion.** A read needs data and an ACK. A DirtyExclusive fill transfers ownership only after the last doubleword and the ACK. An upgrade ACK can carry replacement data that must replace the stale copy before the store is applied. NACK makes the processor re-evaluate the instruction and installs nothing. ERR on a non-speculative load or store raises a bus error; the manual suppresses it for prefetch and speculative requests. [pp. 58, 127-130]
- **Before a block read.** The selected secondary entry becomes Invalid first and a DirtyExclusive victim is scheduled for writeback; NACK or ERR leaves the entry Invalid. A block read cannot issue while a conflicting outgoing entry or an outstanding external request exists. [p. 113]
- **Writes and eliminates.** Dirty replacement and secondary writeback-invalidate issue block writes. With PrcElmReq enabled the processor also issues eliminate notifications for Shared or CleanExclusive replacement and the specified secondary CACHE invalidations. Block writes and eliminates have no completion response. [pp. 117, 123, 144]
- **After an issued request.** Once a coherent read or upgrade is on the interface the external agent resolves conflicts. For an outstanding upgrade hit by an exclusive intervention or invalidate, the agent forwards it, the processor answers Shared, and the original upgrade must then complete with data or a different completion: an ACK without data would let the store use an invalidated copy. The agent can avoid conflicts by admitting one outstanding request per secondary block. [pp. 144-145, Table 6-29]
- **Request order.** External requests and their state responses are FIFO. A data response and its completion are separate events. [pp. 130, 141]
- **SYNC.** SYNC completes on the external agent's globally-performed indication; it is not a cache flush. A buffered ordinary uncached store blocks SYNC graduation, a buffered accelerated store does not, and an uncached load drains both. [pp. 56, 148]
- **Coherence with I/O.** The manual allows hardware or software I/O coherence, including with one processor, and optional external duplicate tags. [pp. 34, 152] The Octane technical report names HEART's processor interface as the external agent that monitors I/O-to-memory operations; it does not give the intervention, invalidation or duplicate-tag rules. The O2's CRIME is not coherent for I/O (see the O2 cache page).
- **What the Octane Technical Report does not settle.** *OCTANE Technical Report* (public, SHA-256 `248e73ee94f53c7e49e548503180b4f361d3ed19c4183cfcaa42edddc812aff0`), printed pp. 2-16 to 2-17, says HEART's Processor Interface Unit monitors I/O-to-memory operations to maintain coherence between the processor caches and memory; that establishes a board coherence responsibility and nothing about the mechanism. Its general cache-subset wording on p. 2-17 does not establish that dirty data is always current in main memory, so the processor manual's writeback rules still apply. Figure 2.10 on p. 2-18 concerns ECC, CRC and parity and gives no cache transaction sequence. Established as a reading of those pages.
- **Mode inputs that matter here.** Kseg0CA (SysAD[2:0]), CohPrcReqTar (bit 5), PrcElmReq (bit 6) and PrcReqMax (bits 8:7) are loaded at cold reset into Config; see [the Config page](../r10000_config/README.md#reset-and-the-mode-bits). [pp. 162, 164]
- **Unknown:** the result of a cached and an uncached access to one physical address at the same time, and the reset array contents (above).

### Coherence lookup, request records and external-agent races (MIPS R10000 manual v2.0, printed pages as cited)

- A coherence lookup uses the physical secondary-block address and covers resident primary subsets and outgoing writeback data; checking only the selected virtual index or only main memory loses valid data (pp. 49, 152). Established.
- Noncoherent block reads need no external coherence check; coherent reads need one. A store hit to Shared is an upgrade under CCA 5, and under CCA 3 too, although Shared is an abnormal state for CCA 3 (Table 4-2, p. 57; pp. 50, 52, 54). Established.
- Before a block read issues the selected secondary entry becomes Invalid; the request keeps its physical address, cause, former state, way and request identity independently of the replacement entry, and a read cannot issue while a conflicting outgoing entry or outstanding external coherence request exists (p. 113). NACK makes the processor re-evaluate the instruction and must not install a fill or grant write permission. ERR on a nonspeculative load or store raises Bus Error; it is suppressed for prefetch and speculative requests, so the request cause has to be preserved (p. 130). Established.
- External requests and their state responses are FIFO; data response and completion are distinct events, and returning the state does not by itself free the request or complete dirty-data delivery (pp. 130, 141). Established.
- Once a coherent read or upgrade has issued, the external agent owns conflict resolution: it finishes any conflicting external request before answering the processor. For an outstanding read it can answer the other requester Invalid; for an outstanding upgrade and a shared intervention it can answer Shared; it may forward either request to the processor, which returns that same state (pp. 144-145). Established.
- SYNC completion depends on the external agent's globally-performed indication and is not a cache flush. Buffered ordinary uncached stores prevent SYNC graduation, buffered accelerated stores do not, an uncached load drains both, and an uncached load followed by SYNC covers cached, uncached and accelerated accesses. Cached accesses proceed while uncached operations are buffered (pp. 56, 148). Established.

## Revision differences and errata

- **R12000** (NEC UM4 appendix B, established for the R12000). Index Writeback Invalidate (D) also clears the primary tag to zero as well as setting the state bits invalid (B.20, p. 353). Delay Speculative Dirty (Config bit 24, also Status bit 24): when set, the secondary dirty bit is not set until the store is the oldest in the active list; a store miss that is not the oldest refills as CleanExclusive and a hit to a Shared line upgrades to CleanExclusive at once (B.2, p. 347). Independent of DSD, a cached noncoherent load waits until it is the oldest instruction, because a speculative one to an unmapped xkphys address could bring data in without a coherency check (p. 347); other speculative refills into Shared or clean state are not prevented. The way-prediction (MRU) table grows to 16K single-bit entries (B.14), a secondary refill pauses at two points so other secondary accesses can slip in (B.13), a cache error inhibits graduation on the next cycle (B.18), and system-interface transactions cost one more clock (B.15): timing and ordering effects only. The appendix lists no other change to the CACHE operations, tags or data formats, so the R10000 text on this page is inferred to hold. Other R12000 differences (the Diagnostic register, the FPU denormal rules) are on [the Config page](../r10000_config/README.md), [the Diagnostic page](../r10000_diagnostic/README.md) and [the FPU page](../r10000_fpu/README.md).
- **R14000 and R16000.** No manual is held for these operations (no R14000 or R16000 manual or errata is in the Library, searched by title and part number on 2026-12-17); the shipped IP35 software runs the same cache sequences on every part, which is established, not a statement of the hardware. [The R14000 page](../r14000/README.md).
- **Manual conflicts a model must not paper over** (all unknown, with routes on the O2 cache page): the secondary index width (`PA(23:6)` against `PA[N-2:B]`), the primary instruction tag width (27 or 28 bits), the low-bit address-error rule for CACHE operands, and the secondary doubleword order against what the IP35 PROM needs ([short answers](#short-answers)).
- **Driver workaround.** IRIX's Hub POQ workaround flushes with a Hit Writeback-Invalidate at offset 0 and again at offset 1 on the same address. The hardware accepts the odd Hit offset without an error (established); see [the CP0 page](../r10000_cp0/README.md#cache-instruction-bit-0-of-the-offset-and-address).

## Secondary cache size and block size by board

The secondary cache size and clock fields are Config bits 18:16 (SS) and 21:19 (SC) and the block size is bit 13 (SB), loaded from the mode word at reset ([the Config page](../r10000_config/README.md)). The size is 2^(19+SS) bytes, as the IRIX Config header names it, and the manual's range is 512 KiB to 16 MiB.

| Board | Source | SS | Size | Rating |
| --- | --- | --- | --- | --- |
| Origin 2000 node, 180 MHz | flash mode word `0x1211a785` in PROM 6.11 and 6.156 | 1 | 1 MiB | established (the shipped images carry the word; manual Table 8-1 gives SS = 1 as 1 MiB, established) |
| Origin 2000 node, 195 MHz | mode word `0x1213a785`, from IRIX 6.5.7 configuration data and the SGI diagnostic roadmap | 3 | 4 MiB | established (the word is not in a held image) |
| Origin 300 and Fuel, IP35 PROM 6.210 speed table | words in [the R14000 page](../r14000/README.md#config-words-at-500-and-600-mhz-in-the-ip35-prom) | 2, 3 and 4 | 2, 4 and 8 MiB | established (firmware table, not read from a part) |
| O2 | block size strap | | | unknown: the O2's 64 or 128-byte strap needs a schematic or a strap read |

SGI's firmware update procedure normally keeps the node's stored configuration; its reconfigure option requests the CPU clock, Hub clock, machine type and cache capacity, and the Origin 2000 service procedure requires all node boards of a system to match in speed. A direct node-to-node PROM copy needs equal clocks and equal secondary-cache capacities. (SGI diagnostic roadmap 108-0164-002, printed E-2 and E-4; IP27 PROM reference 108-0170-001, p. 4-34.)

## Register widths, predecode evidence and what each guest stages

Further facts about Index Load and Store Data, from the same manuals and the shipped PROM and kernel images. Sources: NEC *VR10000 Series User's Manual* U10278EJ4V0UM00 (UM), NEC *VR5000, VR10000 Instruction User's Manual* U12754EJ1V0UMJ1 (ISUM), MIPS *R10000 Microprocessor User's Manual* 007-2490-001 (MIPS).

- **Secondary Index operations.** Index Load Data (S) returns one doubleword (high word to TagHi, low word to TagLo) and all ten check bits to ECC[9:0], with ECC correction and checking suppressed. Index Store Data (S) writes a quadword: the doubleword from TagHi and TagLo plus a doubleword of zeroes, so the quadword's check bits can be valid, with ECC[9:0] stored as software gives them; the quadword address is the physical address and the way is PA[0]. Both leave the tag array and MRU bit unchanged. Index Load Data (D) and Index Store Data (D) move one 32-bit word through TagLo and its four byte-parity bits through ECC[3:0], and leave the tag and LRU bit alone. Parity checking is suppressed for Index Load Data (I) and (D). Established (R10000 manual sections 10.17 to 10.22, printed pp. 201-202).
- **CH bit.** Hit Invalidate (S) and Hit Writeback Invalidate (S) set Status.CH when they hit in the secondary cache and clear it on a miss; it then stays until MTC0 clears it or the next operation that can change it. Established (R10000 manual, CH Bit, printed p. 190).
- **Register formats.** CP0 TagLo (register 28) and TagHi (29) are 32 bits (UM p. 278); the ECC register (26) is 10 bits (UM p. 273). Reserved fields read as zero after a load operation and are ignored by a store. MFC0 returns what MTC0 wrote unless an intervening CACHE instruction changed it (UM p. 278). Established.
- **Primary instruction word.** The 36-bit word is a predecoded form: "predecoded, fields rearranged, and a 4-bit unit select code appended" (UM p. 25, MIPS p. 9); predecode does not change fetch addresses (ISUM p. 71, MIPS p. 288); the cache reads four consecutive words per cycle into the four-word Instruction register where decode and rename operate (MIPS p. 17). Even parity covers the 36 bits (UM pp. 190-191). A fetch checks parity on each word, and an error posts a Cache Error with no correction unless Status.DE is set, which suppresses posting of uncorrectable errors (UM pp. 189, 191). Index Store Data (I) takes ECC[0] from software without checking, so a staged word needs correct even parity. Established.
- **Where the unit code comes from.** Yeager, IEEE Micro 16(2), 1996, Fig. 5 draws an extra 4-bit unit field above the instruction fields; Gwennap, Microprocessor Report, 24 October 1994, p. 1 says the cache holds four extra bits per instruction to speed choosing the queue. That the unit code is p[35:32] is **inferred**; the table words group by it (1 and 3 integer ALU, 6 load and cache, 7 coprocessor 0, 8 jump, `0xe` REGIMM branch). Yeager's figure draws the 6-bit opcode unchanged after the unit field, which the observed p[31:29] contradicts, so either the figure is schematic or the opcode is recoded.
- **Predecode determinism, evidence.** Equal instructions at different addresses carry equal table words in the PROM's table: `cache 0xb,0($4)` at six addresses and `dsll $2,$2,16` at four. The table is software, not a capture, so the grade stays inferred. Class `0x71` is the `bgez` form (REGIMM, rt = 1); class `0x41` holds both `jr` (p[28:26] = `000`, SPECIAL function 8) and `j` (p[28:26] = `010`), so p[28:26] separates them.
- **IP35 PROM reset path.** After the cache self-test the PROM clears the primary instruction cache with zero words, then a loader at `0x1fc028cc` copies the table at `0x1fc89a20` to `0x1fc8a0a0` into it, per line one Index Store Tag (I) then sixteen Index Store Data (I) from `lwu`-loaded TagHi, TagLo and ECC triples moved to CP0 unchanged. It then jumps through the cached xkphys alias to `0x1fc027f4` and runs `0x1fc027f4` to `0x1fc028c8`, a loop of 100,001 passes over secondary-cache index stores with the performance counters armed, returning with `jr $31` at `0x1fc028c4`. Every word in that range is a primary hit on a table word; the range holds 32 distinct words in eight classes (`0x00`, `0x08`, `0x1a`, `0x1e`, `0x35`, `0x3f`, `0x41`, `0x71`). The four table words whose immediates differ from the flash image (`0x1fc028d8`, `0x1fc028e0`, `0x1fc028f0`, `0x1fc028f8`) are the loader's own constants past the `jr`, and are not executed. The path is skipped only when local-block scratch register 2 (hub offset `0x608010`) reads bits 27:16 = `0xead` with bit 8 set; the code only tests those bits, and reading them as the operating system's reboot request with its "no diagnostics" option is inferred from the OpenBSD encoding of that request. Established.
- **IP35 PROM self-test and dump helpers.** A cache self-test stores TagHi:TagLo `0xf:ffffffff` and `0x5:55555555`, each with ECC 1 (odd total parity), beside `0xa:aaaaaaaa` with ECC 0 and zero, and reads all four back expecting the same values, which shows Index Load Data and Store Data (I) move the 36 bits and ECC[0] verbatim. Two line-dump helpers copy Index Load Data (I) results to memory for a diagnostic command; nothing compares a refilled word's predecoded bits with an expected value. Established.
- **IP30 PROM.** Index Store Data (I) appears only as zero fills and in a generic store helper present in both images; the helper's only direct callers (four, in the Rev 4.17 image) all select the secondary cache, and no caller of the Rev 4.9 copy was found by direct call or stored pointer. The IP30 PROM stages no instruction words. Established.
- **IRIX 6.5.30 kernels (IP30 linked, IP35 object).** Index Store Data (I) and Index Load Data (I) appear only in a generic cache-operation dispatcher whose op comes from the caller, and Index Load Data (I) also in a line reader that copies a line's tag, words and parity to memory without comparing. The only caller that selects Index Store Data passes all-zero TagLo, TagHi and ECC after an Index Store Tag of zero, to invalidate a line during cache-error recovery. The kernels stage no instruction words. Established.
- **Refill order evidence.** The swapped doubleword order rests on a simulation of the IP35 staging routine, not a measurement on hardware. Under the manual-literal order (TagHi at the lower address), 184 of 368 refilled fetches per wrapper differ from the flash image; under the swapped order none do. The ECC check word `0x395` is the same either way, so ECC does not decide it. The short answer above reads stronger than that; its grade is inferred.
- **Hit operand low bits.** ISUM p. 15 item 7 says hit operations need the low two bits of the operand zero or raise Address Error, while the same manual says CacheOps are never checked for alignment (see the conflict on the O2 cache page). Item 7 alone does not establish the rule, so the behaviour for a hit operand with bit 0 or bit 1 set is unknown.

## Unknown, and what would settle it

Each is listed with its route; the evidence is on [the O2 cache page](../../platforms/ip32/cpu-cache.md).

- **Cached and uncached access to one physical address at once.** The manual says uncached accesses bypass both caches and is silent on a dirty cached copy. Settled by a store-then-uncached-load measurement on a part.
- **Secondary index width.** `PA[N-2:B]` for every allowed size, or the 18-bit `PA(23:6)` of the manual's read and write text. The manual's data-array table (Table 5-1, printed p. 62) gives the data index as PA(17:4) for 512 KiB up to PA(22:4) for 16 MiB plus the way bit, which agrees with `PA[N-2:B]` for the data array (established); the tag-side conflict with the read and write text remains. Settled by an errata entry or a corrected manual page.
- **BadVAddr, Context and EntryHi after a CACHE operation raises a TLB exception.** Settled by another manual section or errata statement, or a trap on a part under a stated plan.
- **Primary instruction refill way.** Which way a refill takes when one way is Invalid (the IP35 staging routine needs the Invalid way, inferred above) or both are valid, and the LRU update rule. The R10000 manual (chapter 4 and the TagLo description) was read for this and does not give the encoding or the update rule, and no R14000 or R16000 manual is held. Settled by reading TagLo bit 3 with Index Load Tag after a known sequence of refills and hits on a part.
- **Hit after a virtual-index mismatch.** Whether the access continues or raises an exception after the primary purge the manual establishes. Settled by a measurement on a part under a stated plan.
- **Secondary doubleword order.** The inferred swap in the short answers; settled by staging a different word in each half of one doubleword and reading the lower address with a cached load on a part.
- **Staged TagLo[8:7] on a refill.** Whether hardware leaves a staged TagLo[8:7] alone when a primary line refills, which decides the index a refilled line is purged at on secondary invalidation. If hardware records the fetch's index, Index Load Tag (S) reads that index back; if it keeps the staged bits, a refilled line at another index survives a secondary invalidate. Settled by Index Load Tag (S) of a refilled line on a part.
- **Primary instruction tag width.** 27 bits (Table 9-2) or 28 (the tag register format). Settled by an errata entry or a corrected manual page.
- **A never-written secondary quadword.** What a read returns and whether its check bits are valid. Settled by reading a fresh cache on a part.
- **Primary instruction and data independence.** Whether invalidating a data entry leaves the instruction entry for the same line valid. Settled by a primary-only operation or a measurement.
- **O2 secondary block size.** The reset strap that selects a 64 or 128-byte block on the O2's R10000 module. Settled by the module schematic, or a read of the strap on a running machine under a stated plan.
- **Predecode inverse.** How a fetch hit turns a stored 36-bit word back into the executed instruction (see [short answers](#short-answers)). Settled by an Index Store Data (I) of a chosen word, then a fetch from that line on a part, comparing the executed instruction with the word stored (varying the class bits).
- **Uncached fetch and a resident instruction line.** Whether an uncached instruction fetch can hit a valid primary instruction line for the same physical address (see [instruction fetch](#instruction-fetch-and-the-primary-instruction-cache)). Settled by an uncached fetch of an address whose resident line differs from memory, on a part.
- **Hit operand low bits.** Whether a hit operation whose operand has bit 0 or bit 1 set raises Address Error (see the hit operand item in [the register widths section](#register-widths-predecode-evidence-and-what-each-guest-stages), and the conflict on the O2 cache page). Settled by an errata entry, or by a hit operation with a low bit set on a part under a stated plan.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Tag and data register formats](../../platforms/ip32/cpu-cache.md#tag-and-data-formats), [CACHE encoding](../../platforms/ip32/cpu-cache.md#encoding-established) |
| reset values | [Bring-up and reset state](#bring-up-and-reset-state) |
| bring-up sequence | [Bring-up and reset state](#bring-up-and-reset-state) |
| interrupts | Not applicable: the caches have no interrupt output; errors raise the Cache Error exception, covered under error behaviour |
| DMA and descriptor formats | [Coherent cache contract](#coherent-cache-contract-cca-3-and-cca-5) |
| byte order | [Short answers](#short-answers) |
| error behaviour | [Check bits and error behaviour](../../platforms/ip32/cpu-cache.md#check-bits-and-error-behaviour) |
| timing and ordering | [Coherent cache contract](#coherent-cache-contract-cca-3-and-cca-5), [Exceptions and ordering](../../platforms/ip32/cpu-cache.md#exceptions-and-ordering-established) |
| revision differences | [Revision differences and errata](#revision-differences-and-errata) |
| software expectations | [Primary-I word format](#primary-i-word-format), [Bring-up and reset state](#bring-up-and-reset-state) |
| pixel formats and arithmetic | Not applicable: the caches hold bytes and instruction words; no pixel or texel data is interpreted |
| algorithms | [Check bits for the secondary data array](../r10000_secondary_cache_ecc/README.md#check-bits-for-the-secondary-data-array), [Primary-I word format](#primary-i-word-format) |
| errata and driver workarounds | [Revision differences and errata](#revision-differences-and-errata) |
| board wiring | [Secondary cache size and block size by board](#secondary-cache-size-and-block-size-by-board) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 3 gaps fixed, 11 hardware-only, 5 model approximations listed below.

- QEMU sgi-origami d21ddde88792 keeps the primary arrays diagnostic only: no refill, no LRU update, no predecode, and fetch runs from memory or the staged secondary bytes, so a word from Index Store Data (I) never executes. Partial: the predecode inverse and the refill way and LRU update rule.
- Secondary doubleword memory order: the model puts TagLo at the lower address, a labelled model choice in `r10k_helper.c`; the manual gives bit positions only, and the page's matching order is inferred from a PROM simulation. Partial: which order a part uses for a doubleword in memory.
- Cold reset: every model array starts cleared (Invalid), where the page says the cold state is unknown. Partial: the cold-reset tag and data contents on a part.
- R12000 Index Writeback Invalidate (D): beyond the ordinary invalidate, the model clears only the tag address, keeping the tag parity and LRU bits, where NEC UM4 appendix B.20 (p. 353) says the primary tag is set to zero without naming the bits.
- Coherence: the model implements none of the manual's coherence transactions, interventions, state responses or conflict rules, and does not emulate HEART's coherence behaviour.
