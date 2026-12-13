# R10000 family caches: Index Load and Store Data, the secondary doubleword order and the primary instruction cache word

This page records what the CACHE index operations store and return for the R10000 family's primary instruction cache and secondary cache, as far as the manual and the shipped IP35 PROM settle it. Bit-0 way selection and Hit versus Index operations are on [the CP0 page](../r10000_cp0/README.md#cache-instruction-bit-0-of-the-offset-and-address). The cache geometry per O2 module is on [the O2 cache page](../../platforms/ip32/cpu-cache.md). The IP35 PROM routine that uses these operations to stage its own code, with the simulation record, is [the IP35 cache staging question](../../questions/ip35-prom-cache-staging.md).

Also searched as: R10000, R12000, R14000, R16000, CACHE instruction, Index Store Data, Index Load Data, Index Store Tag, TagLo, TagHi, ECC register, predecode, 36-bit instruction word, primary instruction cache, secondary cache staging, cache-as-RAM, way bit.

Sources and grades: MIPS, *R10000 Microprocessor User's Manual*, version 2.0, sections 10.17 to 10.22 and 14.21 to 14.23 (Figures 14-28 to 14-33). The shipped IP35 PROM 6.210 and IP27 PROM 6.156 (what they do with the operations; software expectations about the hardware). Linux and manual text are as named. No R12000, R14000 or R16000 manual for these operations is held; the R12000 differences list (NEC UM4 appendix B) lists no change to them, so the R10000 text is inferred to apply.

## Short answers

- Secondary-cache Index Store Data and Index Load Data move one doubleword per operation through the TagLo, TagHi and ECC registers. The manual's order is TagHi = doubleword bits 63:32, TagLo = bits 31:0 (Figure 14-33, section 14.23). The IP35 PROM's staging routine behaves the opposite way (it loads a flash doubleword with the first big-endian word in the high half and writes the high half to TagLo and the low half to TagHi), and only that order reproduces a routine that works on silicon. So the hardware cannot be the manual's order for the path from the secondary data array to a primary-cache refill: the word held in TagLo reaches the lower address. This is a reading that fits a PROM that boots on silicon, not manual text. Rating: **inferred**, contradicting the manual's register figure. A test that stages one word in TagHi and another in TagLo of one doubleword and reads the lower address with a cached word load on a real R10000 would settle it.
- Operand translation. Every CACHE operation's virtual address (base plus signed 16-bit offset) is translated to a physical address through the TLB, and a mapped operand can take a TLB refill or invalid exception on load (never a TLBS or Mod); an unmapped address avoids the TLB exceptions. For a primary Index operation the set comes from untranslated virtual address bits and the way from VA[0]; for a secondary Index operation the set is PA[cachesize-2:blocksize] of the translated address and the way is PA[0]. Established (R10000 manual, CACHE instruction description, section 14.27, and section 10.1). Every secondary Index operand in the IP35 staging routine is an unmapped xkphys alias, so there translation is the identity on the low 32 bits and the staging routine does not exercise the mapped case.
- What range the IP35 staging routine covers at each of its eight call sites, and the one hand-built word (`jr $10` at physical `0x1fc04f10`), are tabulated in the staging question. Established from the code, by simulation.
- Index Store Data (I) writes a 36-bit word (TagHi[3:0] are bits 35:32, TagLo bits 31:0) and Index Load Data (I) returns 36 bits per instruction, four more than the instruction (manual sections 10.17 and 10.20). The words the PROM stores from its table are the predecoded form of an instruction, not the instruction: layout and class table below. Established for the manual's 36 bits; inferred that the table words are the hardware's own predecode.
- Is predecode a function of the instruction alone: the 49 distinct table words follow one layout against the flash instructions at the same addresses (established for those words), so a model may predecode on refill from the instruction word. The inverse, how a fetch hit turns the stored word back into the executed instruction, is **unknown**: no source describes it. A model must either decode the seen classes or keep the architectural word beside the 36-bit value. What would settle the inverse: an Index Store Data (I) of a chosen 36-bit word followed by a fetch from that line on a real R10000, comparing the executed instruction with the word stored (varying the class bits), or an R10000 document that describes the predecode.
- The PROM does not transform instruction words in software: every Index Store Data (I) in the three PROMs stores a direct table word, a readback from Index Load Data (I), a test pattern, or zero (table in the next section). Established.
- Zero fill: the IP35 and IP27 PROMs clear the primary instruction cache with Index Store Data (I) of all-zero TagHi, TagLo and ECC. All-zero is the nop word. Whether zeroed lines are the final state before the first refill is **unknown** from these PROMs: they show the clear, not what the hardware fetches afterwards. What would settle it: after a clear on a real R10000, an Index Load Data (I) of the cleared lines and a fetch from a zero-tagged address, to see whether the line stays invalid and refills from the secondary cache or memory.
- Refill victim: the staging routine marks way 1 Invalid and way 0 Valid with a non-matching tag and then reads back from way 1, which works only if a refill picks an Invalid way before a Valid one. Rating: inferred (the manual gives least-recently-used replacement and a one-bit LRU field in each primary tag, with the encoding unstated).
- ECC and parity: the secondary data ECC code is not in the manual; the PROM computes its own check word from a table and the primary parity bit travels through ECC[0]. Index Store Data (I) stores ECC[0] as given (the pattern test stores bits that do not follow parity), so the cell is writable, not computed.

## Primary-I word format

Question. The 36-bit words some PROM code stores with Index Store Data (I) are not a plain instruction in TagLo with
four extra bits in TagHi. What do they look like, and where do they come from?

Short answer. Established from the code: the PROM does not transform instruction words in software. The only
36-bit words that are not raw flash words come from a table in the PROM (0x1fc89a20 to 0x1fc8a0a0), loaded verbatim by a
separate routine at 0x1fc028cc. The routine of this page stores the words it reads back with Index Load Data (I)
unchanged. Established by exact comparison with the flash instructions at the same addresses: the table words follow
one layout (the 26 non-opcode instruction bits rearranged, the 6-bit opcode replaced by 10 bits, the parity bit the
even parity of all 36). Inferred: that the table is the hardware's own predecode output (a capture of what the cache
holds after a refill) rather than something generated another way. `retools/tools/chips/predecode_table.py` reproduces the
numbers below.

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
  depends on the opcode and, for SPECIAL, on the function. Observed (`p[35:26]`): `jr` 1000001000, `or` 0011000000, `dsll` and
  `dsll32` 0001000000, nop 0000000000, op 1 (branch on rs) 1110001001, `j` 1000001010, `jal` 1000000011, `addi` 0011010000,
  `addiu` 0011010001, `ori` 0011010101, `lui` 0011010111, `daddiu` 0011110001, `mtc0` 0111111000, `cache` 0110101111, `ld`
  0110110111. Only these opcodes were sampled, so the class encoding is known for them and not beyond: it is an expansion of
  the opcode into 10 bits (the four extra bits and the six that replace the opcode), and it groups by kind (ALU
  immediate, memory, branch or jump, coprocessor 0) but this sample does not give the individual bits a name.
- ECC[0] equals the even parity of the 36 stored bits in all 49 words (the bit is 1 when the data has an odd number of ones).
  The pattern test stores ECC bits that do not follow this rule (all ones with ECC 1, 0xaaaaaaaa with 0), so the cell is
  directly writable and not computed on Index Store Data (I).
- Four words do not equal the flash instruction at their address (established): the `daddiu` at 0x1fc028d8 and
  0x1fc028f0 decode, through the layout, to immediate 0x1fc8 (flash has 0x1fc9), the ones at 0x1fc028e0 and 0x1fc028f8
  to 0x7620 and 0x7ca0 (flash has 0x9a20 and 0xa0a0). Every other field of those four follows the layout. The staged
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
`mtc0` rd, `cache`/`jal` bits). `retools/tools/chips/predecode_table.py` prints these rows.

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

**The seven classes reported undecodable (0x00, 0x08, 0x1e, 0x35, 0x3f, 0x41, 0x71): all are in the table above.**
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
These classes are undecodable from this PROM; they are not needed if an implementation keeps the architectural word.

**3. The simulator's hit path.** The simulator returned `TagLo` as the instruction word on every primary hit
(`e['w'][wi] & 0xffffffff`) and kept TagHi's four bits unused. That is correct only for the routine it ran: it models
the refill as copying the secondary data words unchanged, so Index Load Data (I) returns the raw flash word in TagLo
and Index Store Data (I) stores it back, which is why every fetch equalled flash. It did not run the table routine at
0x1fc028cc (reached from the reset path at 0x1fc00de8, not from the eight call sites this page covers), and it had no
predecode, so the table words (TagLo 0x44200004 for an `addiu` that flash holds as 0x24040002) were never presented to it.
Executing TagLo as the instruction would be wrong for every one of those table words. On silicon the refill predecodes
and the routine copies the predecoded words, so the staged lines hold predecoded words for the copy path too and the
instruction executed is the decode of those words, not TagLo.

**Consequence for a model.** Either keep the primary instruction cache data opaque and self-consistent (store what Index
Store Data (I) gives, return it from Index Load Data (I), and execute by decoding it with the layout above, which needs
the class bits for the opcodes it meets), or hold the architectural word beside the 36-bit value and execute that. In
the second case the table's words need the architectural word from the table, not from TagLo, and the four
mismatched immediates above must be reproduced if the code that uses them runs from the cache. The layout above is exact for the
sampled opcodes and a model cannot derive it from the manual, which says only that the word is 36 bits.

