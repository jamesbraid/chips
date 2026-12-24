# SHub 2: the PROM's CPU lookup on cpuid[3] (FIT, the two tables, Madison 9M against Montecito)

Question. What does the SHub 2 PROM (`shub2snprom.bin`, snprom 10.54 build 70399, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`, mapped at `0xff400000`) do with `cpuid[3]`, what does it need from the processor to get past that step, and what changes when the value is a Madison 9M (`0x1f020204`) or a Montecito (family `0x20`)? The page also answers what the firmware interface table (FIT) holds and which of its entries the processor and the PROM rely on, and whether any of this counts the node's processors.

**Method.** A flat `ia64-linux-gnu-objdump -D -b binary -m ia64 --adjust-vma=0xff400000` listing of the whole image read through `retools/tools/re-run`; the FIT, both tables and every checksum were parsed and summed from the image bytes. Ghidra was not needed. Every address, constant and compare quoted was read in the listing. Nothing was run and no hardware was read. PAL numbers are Linux `arch/ia64/include/asm/pal.h` (established); the `pal_logical_to_physical_t` layout is the same file in the Linux SN2 tree (`references/code/linux-sn2` at `69571599c577`; checked: overview word `num_log` 15:0, `tpc` 23:16, `cpp` 39:32; second word `tid` 15:0, `cid` 47:32). The PAL procedures themselves are defined in the Intel Itanium Architecture Software Developer's Manual, Volume 2, PAL chapter (held in the Library as `cpu/itanium/itanium-sdm-rev2.3-vol2-245318.pdf`).

**Grades.** *established*: read in the listing or computed from the image bytes. *established* also marks what was seen on a run (none here). *established* also marks what the PROM needs the processor or PAL to return. *inferred*: reasoned, reason given. *inferred*: a stand-in choice. *unknown*: not settled, with the route in the last section.

## The answer in brief

1. **FIT.** 16 entries after the header, all checksums verify. The processor-side firmware reads the FIT through the pointer at `0xffffffe0` and the PAL_A and PAL_B entries; SAL_A reads it to find SAL_B (type `0x11`). Section 1.
2. **The lookup** reads only `cpuid[3]`. Table 1 (4 rows of 24 bytes) is keyed on `cpuid[3] & 0xffffff0000` and yields a PAL_A and a PAL_B version. Table 2 (16 records of `0x60` bytes) is keyed on the whole 64-bit `cpuid[3]` and carries a version window per record; a record counts only if table 1's pair lies inside its window. In SAL_A (reason 3) **a match and a miss give the same `r37`**: the only architected output is `r37 |= 0`; `r10` and `r11` carry table 1's pair or -1 on return (established). PAL_A 1.27 calls SAL_A reason 3 only on its FIT-error path, so this lookup does not run on a normal boot (section 6). The same search in SAL_B returns a record pointer whose fields are used later (feature settings, stepping name, test words); a miss returns an all-default terminator record. Section 2.
3. **Madison 9M `0x1f020204` misses.** Table 1 gives it PAL_A 1.27 and PAL_B 2.25; its own record demands PAL_A 2.10 or later, so the record is skipped and the search ends on the terminator. The consequences are a "stepping table entry ... not found" print instead of the stepping name `A2`, and nothing else: the terminator carries the same feature, bus and test values the record would. **Montecito (`0x2000_0r04`) matches** table 1 row `0x20000104` (PAL_A 7.46, PAL_B 9.68) and a record in every family `0x20` window; it adds feature sets 0x10 and 0x12 and, for the early steppings, a different test word. Section 3.
4. **No processor count is checked in the lookup** (confirmed). Processor counts come from PAL procedure 42 in other code and from the node's slice data. Section 4.
5. **What a model must present:** section 5.

### The SHub 1 image, for comparison (established)

Read in `shub1snprom.bin` (snprom 10.54 SHub 1 image): the first table at `0xffc51648` has three rows only (`0x1f000404` 7.31/7.79, `0x1f010504` 5.37/5.73, `0x1f020104` 1.27/2.25) and no family `0x20` row, so a Montecito gets both versions -1. The second table at `0xffc51000` has 15 records, including `0x1f020204` with window 2.10 to 9.99, so a Madison 9M (1.27/2.25) is rejected the same way as on SHub 2. The search routine (`0xffc4eb60` to `0xffc4ec90`) has no failure exit: a miss returns the terminator record. The SHub 1 FIT carries PAL_A 7.31, 5.37, 1.27 and PAL_B 7.79, 5.73, 2.25 only, so no PAL pair exists there for a family `0x20` part. See also [the image page](../../software/firmware/snprom/images.md).

**Which Itanium parts SGI documents for the Altix 4700.** The 4700 user guides (007-4823-001, -002, -003) name no processor model ("Intel 64-bit processor cores"). An SGI conference slide deck in the Library (`docs/library/cache/sn1sn2/stanford-ee380-woodacre-sgi-multi-paradigm.pdf`, pdf pages 25 and 26; the file's embedded title, "Altix 330 Self-paced Training", does not match its content) says the 4700 takes Madison 9M with Montecito and Montvale "as available", and lists the bandwidth blade as 667 MHz front-side bus with 1.66 GHz in 9 MB or 6 MB, and the density blade as 533 MHz with 1.6 GHz in 9 MB or 6 MB. A vendor statement, observed in that deck; no firmware or hardware evidence.

## 1. The FIT (established)

The pointer words at the top of flash are `0xffffffe0` = `0x80000000ff400000` (the FIT, at file offset 0) and `0xffffffe8` = `0x80000000ff674000` (SAL_A's entry, the same address as FIT entry 9). The top FIT entry for the generic PAL_A is at `0xffffffd0`: address `0xffff8000`, size `0x7fc0`, version 7.31, type `0x0f`, checksum `0x6e`. The generic PAL_A body (`0xffff8000` to `0xffffffbf`) is byte-identical to the one in `shub1snprom.bin` (compared), so the search described in [the boot-sequence page](../../software/firmware/snprom/boot-sequence.md#the-generic-pal_a-search-and-the-hand-off-established) applies unchanged; it was not re-read here (established).

Header at `0xff400000`: signature `_FIT_   `, 17 entries counting the header, header version `0x0260`, C_V set, checksum `0xe7`. The 272 header bytes sum to zero.

| # | Type | Version | Address | Length | C_V | Checksum | Component plus checksum byte is zero |
|---|---|---|---|---|---|---|---|
| 1 | `0x01` PAL_B | 5.73 | `0xff7e8000` | `0xaa140` | 0 | none | n/a |
| 2 | `0x01` PAL_B | 2.25 | `0xff898000` | `0x9afc0` | 0 | none | n/a |
| 3 | `0x01` PAL_B | 9.68 | `0xff938000` | `0xc5df0` | 0 | none | n/a |
| 4 | `0x01` PAL_B | 1.14 | `0xffa00000` | `0xca0a0` | 0 | none | n/a |
| 5 | `0x0e` PAL_A | 5.37 | `0xffaca0a0` | `0x67c0` | 1 | `0xc7` | yes |
| 6 | `0x0e` PAL_A | 1.27 | `0xffad0860` | `0x6ce0` | 1 | `0x47` | yes |
| 7 | `0x0e` PAL_A | 7.46 | `0xffad7540` | `0xb310` | 1 | `0x3b` | yes |
| 8 | `0x0e` PAL_A | 1.08 | `0xffae2850` | `0xc060` | 1 | `0x7e` | yes |
| 9 | `0x10` SAL_A | 1.54 | `0xff674000` | `0x3000` | 1 | `0x21` | yes |
| 10 | `0x11` SAL_B | 1.54 | `0xff401000` | `0x2724d0` | 1 | `0x4a` | yes |
| 11 | `0x12` SAL runtime | 1.54 | `0xff677000` | `0x3fc00` | 1 | `0xd8` | yes |
| 12 | `0x13` | 0.01 | `0xff6b6c00` | `0x16ac0` | 1 | `0x7d` | yes |
| 13 | `0x1f` EFI | 0.01 | `0xff6cd6c0` | `0xbf5c0` | 1 | `0x8d` | yes |
| 14 | `0x22` | 1.01 | `0xff78cc80` | `0x58450` | 1 | `0xeb` | yes |
| 15 | `0x23` | 1.54 | `0xff7e50d0` | `0x2a0` | 1 | `0xf6` | yes |
| 16 | `0x7f` unused | none | 0 | 0 | 0 | 0 | n/a |

The rule is the SAL specification's: the byte sum of the component plus its checksum byte is zero modulo 256 (rule as quoted on [the authentication page](../../software/firmware/snprom/pal-authentication.md)). Versions are BCD, major in the high byte. This image's FIT differs from the 1.40 image's (PAL_B 9.68 and 1.14 here, 9.20 and 1.08 there; SAL 1.54 against 1.40).

**Pairs the FIT makes** (established): each PAL_A image carries family, model and revision in the dword at image offset `0x14`, and each PAL_B image in the dword at `0x10114`:

| Part | PAL_A dword `+0x14` | PAL_B dword `+0x10114` |
|---|---|---|
| Madison, model 1 | `0x1f010537` (5.37) | `0x1f010573` (5.73) |
| Madison 9M, model 2 | `0x1f020127` (1.27) | `0x1f020225` (2.25) |
| Montecito, model 0 | `0x20000746` (7.46) | `0x20000968` (9.68) |
| family `0x20`, model 1 | `0x20010108` (1.08) | `0x20010114` (1.14) |

There is no PAL_A or PAL_B for family `0x1f` model 0.

**What relies on which entry** (established unless noted).
- The processor's reset path and the generic PAL_A: the pointer at `0xffffffe0` (listing `0xffff83a6`, `0xffff84d6`), the signature and, when C_V is set, the header sum; type `0x0e` entries matched on family and model, highest revision wins; type `0x01` entries for the machine-check and INIT hand-off ([the boot-sequence page](../../software/firmware/snprom/boot-sequence.md#the-generic-pal_a-search-and-the-hand-off-established); the bytes are the same code). A model that boots the shipped PAL_A needs no FIT entry beyond these and the checksums above.
- SAL_A (reasons 0, 1, 2; `0xff6742e0` to `0xff674450`, established; the walk also holds an arm for reason 3 that the lookup path of section 2.1 does not reach, unreconciled: [shub2.md, the dispatch](shub2.md#sal_b-reset-entry-0xff401000-to-0xff42fe30-reason-0)): reads `0xffffffe0` with bit 63 set, requires the signature `_FIT_   ` (`movl r8=0x2020205f5449465f`, compare at `0xff67431c`), a header type of 0 (`extr.u r3=r9,48,7` then compare at `0xff674346`) and an entry count other than 1 (the count is decremented and a result of 0 is the error, `0xff674340` to `0xff67437c`, so a count of 0 passes and a count of 1 does not), then walks 16-byte entries until type 17 (`0x11`, SAL_B; compare at `0xff674396`). A failure goes to `0xff6744d0`, the progress-178 stop. No byte sum is taken in that range. The type-`0x11` entry's address is where reason 0, 1 and 2 enter SAL_B at offsets `+0`, `+0x20` and `+0x10` (progress 48, 56, 59).
- Nothing in the lookup itself reads the FIT.
- SAL runtime, EFI and the two OEM entries are used after this step and were not re-read.

## 2. The lookup

### 2.1 Where it runs (established)

SAL_A is entered at `0xff674000` with the reason in the low byte of `r20`. For reason 3 (the only reason that reaches the lookup; the name "PAL-pair query" used by earlier pages is inferred, see section 6) the order is:

1. `0xff674a50`: set PSR bit 24, serialise.
2. `0xff674d10`: 64-bit read of `0x2_1003_8200`, bit 39 into `r8`. If set and bit 3 of `r33` is also set, spin forever (`0xff674ad0`). If set, argument `r29` gets bit 2.
3. One static PAL call, index 528 (`adds r28=528`), `r29` = 1 or 5, through `b1` = `r34` with bit 63 set; control returns to `0xff674b50` and nothing reads the result there.
4. `0xff6745b0`: writes `0xffffffff0003` to `0x2_1002_0000`; reads `0x2_2011_0000` as an index into a table of 8-byte entries at `0xff676280` (five entries: `0xff676000` to `0xff676200` in steps of `0x80`), and writes the low 32 bits with bit 63 set to `0x2_101d_0c00`.
5. If bit 2 of `r35` is set and its low two bits are not zero: progress 176 error path. Otherwise `r20` bits 15:8 must be 0 or 7 (`0xff6741d0` to `0xff6741fc`); any other value stops with progress 178.
6. Reason 3 calls the lookup, `0xff674850`; on return `r8 = [r8 + 0x40]`, `r8 >>= 16`, `r37 |= r8` (`0xff674220` to `0xff67423c`), and the code branches to `b6 = r36`.

### 2.2 The two tables (established)

The lookup reads only `cpuid[3]` (`mov r2=cpuid[r3]` with `r3 = 3`, at `0xff674856` and `0xff674916`). No other cpuid register is read in SAL_A.

**Table 1** at `0xff6768f0`, length from the word at `0xff675010` (`0x60`): four triples of 8-byte words, key, PAL_A version, PAL_B version. The loop (`0xff6748a0` to `0xff67490c`) stops at the end of the table; each key is ANDed with `0xffffff0000` and compared with the masked `cpuid[3]` (so architecture revision, family and model are compared; revision and the low number byte are not). No match leaves `r10 = r11 = -1`.

| Key (stored) | Masked | PAL_A | PAL_B |
|---|---|---|---|
| `0x1f010504` | `0x1f010000` | 5.37 | 5.73 |
| `0x1f020104` | `0x1f020000` | 1.27 | 2.25 |
| `0x20000104` | `0x20000000` | 7.46 | 9.68 |
| `0x20010004` | `0x20010000` | 1.08 | 1.14 |

**Table 2** starts with the key at `0xff6762a8`, 16 records of `0x60` bytes (15 keys and a zero terminator, key at `0xff676848`). The search (`0xff674940` to `0xff674a3c`) compares the whole 64-bit key with `cpuid[3]`; on a key match it loads the 8 bytes at key `+8` and splits them into four 16-bit values: PAL_A low (bits 15:0), PAL_A high (31:16), PAL_B low (47:32), PAL_B high (63:48). With `cmp4.lt` (32-bit signed) it rejects the record, and **goes on to the next record**, if PAL_A `<` low, high `<` PAL_A, PAL_B `<` its low or its high `<` PAL_B, where PAL_A and PAL_B are table 1's `r10` and `r11`. The search ends at a match or on the zero key; `r8` is the address of the key field of the record it stopped on. On return `r8` is that address and `r10`, `r11` still hold table 1's pair (or -1).

Records (key address is the record base; `+0x58` is a 2-character stepping name, 8 bytes with a NUL):

| Key | Name | PAL_A / PAL_B window | `+0x10` feature set ids | `+0x18` values | `+0x38` | `+0x40` | `+0x48` |
|---|---|---|---|---|---|---|---|
| `0x1f000404` | B0 | 4.05 to 9.99 | 0 | `0x0100000000000000` | `0x1680000000000000` | `0x51` | `0x51` |
| `0x1f000504` | B1 | 5.05 to 9.99 | 0 | same | same | `0x51` | `0x51` |
| `0x1f000604` | B2 | 6.28 to 9.99 | 0 | same | same | `0x51` | `0x51` |
| `0x1f000704` | B3 | 7.13 to 9.99 | 0 | same | same | `0x51` | `0x51` |
| `0x1f010504` | B1 | 5.37 to 9.99 | 0 | same | same | `0x51` | `0x51` |
| `0x1f020104` | A1 | 1.27 to 9.99 | 0 | same | same | `0x51` | `0x51` |
| **`0x1f020204`** | **A2** | **2.10 to 9.99** | 0 | same | same | `0x51` | `0x51` |
| `0x20000104` | A1 | 1.10 to 9.99 | 0 | same | same | `0x51` | `0x10000051` |
| `0x20000204` | B0 | 2.11 to 9.99 | 0, 0x12 | `0x0100...`, `0x1800000000000010` | same | `0x51` | `0x10000051` |
| `0x20000304` | B1 | 3.04 to 9.99 | 0, 0x12 | same | same | `0x51` | `0x10000051` |
| `0x20000404` | C0 | 3.04 to 9.99 | 0, 0x10, 0x12 | `0x0100...`, `0x80`, `0x30` | same | `0x51` | `0x10000051` |
| `0x20000504` | C1 | 7.10 to 9.99 | 0, 0x10, 0x12 | same | same | `0x51` | `0x51` |
| `0x20000704` | C2 | 7.10 to 9.99 | 0, 0x10, 0x12 | same | same | `0x51` | `0x51` |
| `0x20010004` | A0 | 0.00 to 99.99 | 0, 0x10, 0x12 | `0x0001000000000000`, `0x80`, `0x30` | same | `0x51` | `0x51` |
| `0x20010104` | A1 | 0.00 to 99.99 | 0, 0x10, 0x12 | same | same | `0x51` | `0x51` |
| `0` (terminator) | `??` | 0 | 0 | `0x0100000000000000` | same | `0x51` | `0x51` |

Both ends of each window are the same for PAL_A and PAL_B in every record. The terminator carries the Madison defaults. The SAL_B copy of the tables (table 1 at `0xff6516c0`, length word `0xff5c2100`; records from `0xff6018a8`) is byte-identical to SAL_A's (compared). The 4-byte-id and 4-value layout of `+0x10` to `+0x30` is read in section 2.4.

### 2.3 What follows from a match and from a miss in SAL_A (established)

`+0x40` is `0x51` in all 15 records and the terminator, so `r37 |= 0` for every `cpuid[3]`. A match and a miss give the same `r37`, the same return address, no progress write and no stop; `r10` and `r11` differ (table 1's pair against -1), and nothing in PAL_A reads them after the return (section 6). A `cpuid[3]` with no table 1 row (for example family `0x1f` model 0) sets `r10 = r11 = -1`; every window test then fails and the result is the same. Nothing in the 1.54 SAL_A (or its callers up to the return) tests the matched record. The pairing the pages describe as "SAL_A selects the pair" is therefore only a table-1 versus table-2 consistency check with no effect in SAL_A; the actual pair comes from the FIT dwords in section 1 (inferred: the processor-specific PAL_A and PAL_B images are chosen by the generic PAL_A and the PAL, not by SAL_A's answer).

### 2.4 The second user: the same search in SAL_B (established)

SAL_B has its own copy of the search at `0xff500150`, with the same masks, compares and window tests, and returns the key address in `r8`. Callers and what they read from the record:

| Caller | Reads | Use |
|---|---|---|
| `0xff4b4620` calls `0xff4b4180` (called from `0xff42b92c` and `0xff42bf3c`, after progress `0x12`) | `+0x10`..`+0x30` via `0xff4b61e0` | For feature set 0, 1, 2, ... up to 18 or until PAL answers -8: PAL procedure 17 (PROC_GET_FEATURES); if the record lists that set, PAL procedure 18 (PROC_SET_FEATURES) with `(table & controllable) | (current & ~controllable)`. Bytes 0 to 3 of `+0x10` are the listed sets (`0xff` unused), `+0x18 + 8i` the value for set i. Prints `"%C - DEBUG FEATURES (%s): 0x%lx"` with the stepping name |
| `0xff4b7850` (via `0xff4b7a50`), `0xff545830` | `+0x38` | Same pattern with PAL procedures 9 and 10 (BUS_GET and BUS_SET_FEATURES); the second prints "bus features" with a "sttbl entry" line |
| `0xff5452d0` (called at `0xff51633c`), `0xff4b62f0` | `+0x48` | Control word for PAL procedure 258 (TEST_PROC) in the CPU test the PROM runs on the way to RAM; the `cputest` command defaults to it (late pass) |
| `0xff4b62b0` | `+0x40` | The `cputest -p e` (early) control word |
| `0xff4b6330`, `0xff545490` | `+0x58`, key | The stepping name; "processor stepping:%s cpuid[3]:0x%016lx" for a record, **"stepping table entry for cpuid = 0x%016lx not found"** when the key field read is zero |

**What the words mean (established for the architected bits, SDM rev 2.3 volume 2, 245318).** Feature set 0 value `0x0100000000000000` is bit 56 of PAL_PROC_GET/SET_FEATURES (Table 11-112, p. 2:447): disable a BINIT on internal processor time-out. The Montecito A0 and A1 value `0x0001000000000000` is bit 48, which the table reserves (bits 51:48), so it is not an architected feature. The bus word `0x1680000000000000` sets bits 60, 58, 57 and 55 of PAL_BUS_GET/SET_FEATURES (Table 11-63, p. 2:368): disable bus initialization event signalling, disable bus requester BERR# signalling, disable bus requester internal error signalling and disable response error checking. The test words are self-test control words (Figure 11-10, p. 2:295): a one in an implemented bit skips that test, bit 0 is the longest-running test, so `0x51` skips the tests behind bits 0, 4 and 6 and `0x10000051` also bit 28; which tests those are is implementation-specific and not stated in the held manuals. Feature sets 16 and above (`0x10`, `0x12`) are implementation-specific by the same table and are not defined in the held Itanium 2 reference manuals (251110-001 to -003) or the hardware developer's manual 251109-001: unknown.

## 3. Madison 9M against Montecito

Intel's Itanium 2 specification update 251141-063, identification table, lists the 9 MB A2 part (S-spec SL8CU, 1600/400) with CPUID register 3 bits 39:0 = `001F020204h` and the 9 MB A1 part (SL87H) with `001F020104h`, so a Madison 9M reports the key `0x1f020204` that the PROM table carries (established as Intel's published identification; no captured dump is held).

| | Madison 9M `0x1f020204` | Montecito `0x2000_0r04`, r = 1, 2, 3, 4, 5, 7 |
|---|---|---|
| Table 1 row | `0x1f020104` (masked `0x1f020000`): PAL_A 1.27, PAL_B 2.25 | `0x20000104`: PAL_A 7.46, PAL_B 9.68. (family `0x20` model 1: row `0x20010004`, 1.08 and 1.14) |
| Table 2 record | the `0x1f020204` record "A2", window 2.10 to 9.99: **rejected** (1.27 < 2.10 at `0xff6749c0`), search ends on the terminator | the record with that key (A1, B0, B1, C0, C1, C2); every window contains 7.46 and 9.68, so **accepted** |
| FIT pair | PAL_A 1.27 (`0xffad0860`), PAL_B 2.25 (`0xff898000`) | PAL_A 7.46 (`0xffad7540`), PAL_B 9.68 (`0xff938000`) |
| SAL_A effect | none either way | none |
| SAL_B effect | "stepping table entry ... not found", name `??`; feature set 0 gets `0x0100000000000000`, bus word and test words equal to what `A2` holds | name from the record; sets 0 (and 0x12, and for C0 and later 0x10) get their values; late test word `0x10000051` for A1 to C0 |
| Per-core and thread code | PAL procedure 42 (LOGICAL_TO_PHYSICAL) is tried; a status of -1 is handled as one logical processor, core 0, thread 0, identity from procedure 12 (`0xff4b3680`, `0xff4b3890`, `0xff4b3830`) | the answer of PAL procedure 42 is used: logical count from bits 15:0 of the overview word, cores per processor from bits 39:32 (`0xff4b3680`, `0xff4b3700`); per-thread code reads thread id from bits 15:0 and core id from bits 47:32 of the second word |
| Family `0x20` only code in SAL_B | not taken | cpuid[3] bits 31:24 compared with `0x20` at `0xff4d4460` (the switch-to-RAM function `0xff4d4420`: a block of SHub 2 register reads and read-modify-writes sized from `0x2_1006_0f00` and `0x2_2011_0000`, not decoded), `0xff500a40` and `0xff500b60` (reads the NVRAM variable `CacheSize`; with PAL procedure 2 prints "cache size of %d Mb not resized to %d Mb"; a variable that is absent returns 0), and `0xff5354f0` (a hook on static PAL calls 28, 29 and 522 for model 0 only; call site and meaning not read) |

Why the 9M record can never match with this FIT (inferred): table 1 offers model 2 only the pair 1.27/2.25, and the 9M record's low limit is 2.10. A `0x1f020204` processor therefore always misses in both SAL_A and SAL_B. The table has no row for family `0x1f` model 0 (McKinley): those keys always miss as well.

## 4. Does anything check how many processors the node has?

**Confirmed for the lookup: no.** The search takes `cpuid[3]` of the processor that runs it and nothing else; no table field is a count; a miss is not an error. A one-processor node 0 runs the same code with the same answer as a larger node.

What other code does with counts, for orientation (established that it exists, not read for effect):
- Per processor logical count: `0xff4b3680` returns `num_log` from PAL procedure 42, or 1 when PAL answers -1 (the Madison fallback). `0xff4b3700` returns cores per processor. They feed thread enumeration (`0xff424100`, `0xff424a00`, `0xff4e08d0`) and the `cpu_info` print (`0xff545f7c`).
- Node level: `number_cpus_and_nodes` at `0xff5045b0` prints "%d CPUs on %d nodes found." from the node list; "init_klcfg_cpu" and "update_klcfg_cpuinfo" fail with a message when no CPU structure exists. Whether any of them stops a node 0 with one processor was not read (unknown).
- SAL_A election and slice rules for a lone processor are in [the SHub 2 to shell page](shub2-to-shell.md) and the SAL_A sections of [the firmware page](../../software/firmware/snprom/README.md).

## 5. What a model must present to get past this step

Items 4 to 6 are the SAL_A reason-3 call, which PAL_A 1.27 makes only on its FIT-error path (section 6); on a normal boot the lookup that runs is SAL_B's copy, which needs only items 1 to 3 and the PAL procedures of item 8.

1. Flash mapped at `0xff400000` to `0xffffffff` as shipped, so `0xffffffe0` reads `0x80000000ff400000` and `0xffffffe8` reads `0x80000000ff674000`; bit 63 handling as the existing pages.
2. `cpuid[3]` readable, constant, with the whole 64-bit value equal to a table key if a record match is wanted: `0x1f020204` for the 9M (it will miss), `0x1f010504` or `0x1f020104` for a Madison that matches. Montecito table 2 keys exist only for revisions 1, 2, 3, 4, 5 and 7 (`0x2000_0104`, `0204`, `0304`, `0404`, `0504`, `0704`); revision 6 and revisions 8 and later still match table 1 (mask `0x2000`) but miss table 2, like the 9M. `cpuid[3]` bits 63:40 must be zero for an exact match.
3. The generic PAL_A and the type `0x0e` image chosen by family and model (1.27 for the 9M), then PAL_B 2.25, as on the existing pages. Not read here beyond the FIT dwords.
4. PAL_A calling SAL_A at `0xff674000` with `r20` low byte 3 and bits 15:8 equal to 0 or 7 (PAL_A 1.27 sets bits 15:8 from predicates at `0xffad2720` to `0xffad2754`: p16 gives 1, p17 2, p18 6, p19 3, p20 7, p21 8, p22 5, default 6; only p20 gives a value SAL_A accepts and the rest stop with progress 178; this is the error path only, see section 6), `r33` bit 3 clear (or `0x2_1003_8200` bit 39 clear), `r34` a callable PAL entry, `r35` bit 2 clear (or its low two bits zero), `r36` a return address.
5. SHub 2 before the lookup: `0x2_1003_8200` readable (bit 39 clear is enough); `0x2_1002_0000` and `0x2_101d_0c00` accept 64-bit writes; `0x2_2011_0000` reads 0 to 4 (the table has five entries).
6. Static PAL procedure 528 with argument 1 (5 if bit 39 was set) must return; its status and results are not tested by SAL_A.
7. The lookup itself needs nothing else: no PAL call, no memory, no other cpuid register. The return is `b6 = r36` with `r37` unchanged.
8. Needed later and not for this step: PAL procedures 17 and 18 (feature sets 0 upward; an answer of -8 ends the walk, any other status is printed and skipped), 9 and 10, 20, 12 and 42 (a status of -1 from 42 is handled), 37 and 258 (the CPU test; control word `0x51` for Madison), and, for family `0x20` with `CacheSize` set, procedure 2.

## 6. What the PAL version strings and the reason 3 path show

- The strings "Minimum PAL A: %x PAL B: %x" and "Current PAL A: %x PAL B: %x" are printed by `0xff545cb0` after PAL procedure 20 (VERSION, `mov r36=20` at `0xff545ccc`); they do not show that the table's windows are checked, and the table has no "minimum" field apart from the window lows.
- "SAL_A selects the pair": in this image SAL_A's lookup has no output other than a zero OR into `r37` (section 2.3). "PAL-pair query" as a name for reason 3 is inferred: the lookup is what reason 3 runs, but PAL does not use its answer (below).

### When PAL_A 1.27 calls SAL_A reason 3 (established for the control flow)

Read in the PAL_A 1.27 image (`0xffad0860`, the 9M's PAL_A). It calls SAL_A reason 3 only on its FIT-error path: the block `0xffad2390` to `0xffad27dc`, entered from `0xffad0c9c` (FIT signature mismatch), `0xffad0ccc` (FIT header checksum) and `0xffad0e9c` (PAL_B search exhausted). The normal hand-off to PAL_B at `0xffad27f0` jumps to `r97 + 0x10060` and never calls SAL_A.

On the error path it sets `r20` bits 15:8 from predicates (checklist item 4), sets `r20` bits 7:0 to 3 (`0xffad27c6`), loads SAL_A's entry from `0xffffffe8`, and sets the return address `r36` to `0xffad27e0`. The return lands there, sets `r30` to 7 and branches to `0xffad0880`. That code loads the pointer at `0xffffffe0`, adds 24 (FIT offset `+0x18`, the second quadword of the first entry after the 8-byte signature) and tests bit 25 (`tbit` at `0xffad08ec`), a reserved bit that is 0 in every entry of this FIT. With the bit clear it falls into a nop run and spins at `0xffad096c`. With it set it branches to `0xffad0970` to `0xffad0afc`, which also loops forever. PAL_A never reads `r10` or `r11` after the return.

So for a 9M model with a valid FIT, SAL_A's lookup does not affect normal boot: the lookup that matters is SAL_B's copy (section 2.4). Scope: this is PAL_A 1.27 only; the other PAL_A images and PAL_B were not read for reason 3 callers.
- For SHub 1, [the images page](../../software/firmware/snprom/images.md) read a window low of 2.10 for `0x1f020204` and called a rejection possible. The SHub 2 1.54 image has the same low and the same table 1 pair, and the rejection is real here and harmless in SAL_A; the SHub 1 image was not re-read.

## Still unknown, and what would settle it

- **The instruction at `0xffad0a50` does not decode** (the bundle shows a `data8`; it sits in the set-bit loop of section 6, which loops either way). Route: decode the bundle by hand against the IA-64 encoding tables.
- **What feature sets `0x10` and `0x12` and the test-control bits behind `0x51` and `0x10000051` do.** Implementation-specific and not defined in the held manuals (section 2 decodes the architected words). Route: Madison or Montecito PAL or processor-specific documentation, not held.
- **The family `0x20` block in the switch-to-RAM function (`0xff4d4420`) and the hook at `0xff5354d0`.** Route: read them; relevant only when a Montecito is modelled.
- **Whether a one-processor node 0 passes `number_cpus_and_nodes` and the klconfig CPU steps** (section 4). Route: read `0xff5045b0` and its callers; the SHub 2 slice data it walks.
- **Whether the Madison PAL 1.27 or 2.25 answers procedure 42 with -1** (the PROM handles both). Route: PAL_B 2.25 dispatch table.
- **The real hardware's behaviour for any of the above.** Nothing here was run.
