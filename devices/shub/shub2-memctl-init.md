# SHub 2: the memory-controller set-up after "Initializing memory controller"

For someone modelling the SHub 2 registers the PROM touches between the DIMM probe and the end of the memory-controller set-up. It answers one stop (an 8-byte store of 1 to `0x3_1006_1400`), the board-type message printed just before it, and lists the accesses that follow, in order. Image: snprom 10.54 build 70399, SAL 1.54 (`shub2snprom.bin`, sha256 `3ea83318...2c793`), flat at `0xff40_0000`, `gp` `0xff7b_8000`. Read in the IA-64 listing of the whole image (objdump from the re-toolchain container, slot addresses are bundle +0, +6, +0xc), with names from the PROM's register-name table. Independent review is pending.

**Grades.** *established*: read in the listing (address, width, direction, value, branch). *inferred*: reasoned, reason given. *unknown*: not settled. A model run is behaviour of the model, not of a chip. No SHub 2 manual is held and no hardware read exists, so no reset value below is established.

**Names.** The register-name table has 1274 records of 16 bytes. Each record is a 32-bit offset into the name pool (base `0xff620cf8`), a 32-bit field word, and the 64-bit register offset at +8. The record starts 8 bytes below the address where its register offset sits, so the first offset is at `0xff61bd40` and the first record at `0xff61bd38`. The name word is a real pool offset: the entry it names is the register name followed by its field names. Checks against names fixed independently: `0x1006_0f00` gives `SH2_NODE_ID`, `0x1006_0c00` `SH2_IPI_ACCESS0`, `0x1006_0700` `SH2_GC_SRC_CTRL`, `0x101c_0000` `SH2_RTC` and `0x2000_0180` `SH2_CRB_TIMEOUT_SKID`, as the Linux v5.3 header and the earlier pages have them. This replaces the earlier statement that the 32-bit word is not a pointer and that the pairing rests on order alone. Record addresses quoted below are the record start. Every register name below is read from this table.

## 1. The store at `0x3_1006_1400`

**Register (established).** `0x1006_1400` is `SH2_NODE_PRESENT_TABLE` (record 431, `0xff61d828`), one field, `NODES`. The table holds a single record for it. The neighbours are `SH2_SOFT_RESET` (`0x1006_1100`) before and `SH2_THROTTLE_INTERVAL` (`0x1006_8000`) after. The address in the run, `0x3_1006_1400`, is the global even-node form with nasid 0 (`0x8000_0003_0000_0000 | nasid << (40 - V) | offset`, the form built at `0xff488d9c` to `0xff488dac`).

**An array of 128 registers (inferred).** The routine that stores to it, `0xff4886c0`, walks `r38` = 0, 4, ..., 124 (`0xff488de6`, bound at `0xff488df0`), and for each step stores four consecutive 8-byte registers starting at `0x1006_1400 + 8 * r38` (the address register `r35` starts at `0xff488ccc` and steps by 8 at `0xff488d60`). That is 128 registers, `0x1006_1400` to `0x1006_17f8`. The outer bound (`r38 > 127`, `0xff488df0`, four registers per step) gives 128, and the bitmap buffer the routine allocates is 128 words (1024 bytes, `0xff4886f6`; cleared by the loop with count 127 at `0xff48878c`). The name table does not give the count.

**Who writes it and what.** Chain (established, direct calls): `main` calls `0xff486a80` (call at `0xff42bfbc`; a second caller is `0xff473f8c`), which prints "Probing memory DIMMs", runs the DIMM probe `0xff486590`, prints "Initializing memory controller" (`0xff486bac`), then calls the set-up routine `0xff482c60` (call `0xff486bec`) and `0xff4856b0` (call `0xff486c0c`). `0xff482c60` calls `0xff4886c0` at `0xff483dcc`. The store that stopped the run is the call at `0xff488dcc` to the store helper `0xff420840` (its `st8` is at `0xff420850`), so the run's `ip` `0xff420850` is the helper and `b0` `0xff488dd0` is the return into `0xff4886c0`. The earlier guess "near 0xff4886c0" was right: `b0` is inside it.

What `0xff4886c0` does before the store (established):
1. Loads a PROM RAM pointer (`0x0100_0070`, then +376) and calls an allocator (`0xff4cf140`, 1024 bytes). These are RAM accesses, not chip registers.
2. Reads `SH2_ADDRESS_MODE` (`0x2011_0000`, "V") twice and reads `SH2_NODE_ID` (`0x1006_0f00`, `0xff48890c`), keeping bits 47:46 as the sharing mode.
3. Builds the present-node bitmap in the array from the node list (`0xff42e280`).
4. For each group of four, converts four bitmap words to four stack words with `0xff487fc0` (sharing-mode dependent) and stores them.

**The value (inferred).** For a one-node system the first word is 1: bit 0 for node 0, in the sharing-mode-0 layout. The other three words of the group and all 31 later groups are expected 0 (the bitmap array holds only node 0). The conversion by sharing mode was not read in full, so the layout is inferred; 1 is the observed first value.

**Group that holds the node, and the PRESVEC stores in front (established order).** A group index is `nasid / 512` times 4 (`0xff488800` to `0xff48880c`), compared with `r38` at `0xff488c80`. For nasid 0 that is group 0, the first group. In that group each of the four iterations first stores the same word to `SH2_MD_DQLP_MMR_DIR_PRESVEC0..3` (`0x3_0100 + 0x10 * i`, store call `0xff488fec`), then to `SH2_MD_DQRP_MMR_DIR_PRESVEC0..3` (`0x5_0100 + 0x10 * i`, call `0xff4890dc`), and only then to `NODE_PRESENT_TABLE[i]` (call `0xff488dcc`, reached from the branch at `0xff488cdc` and back by `0xff4890ec`). Every store is preceded by two reads of `ADDRESS_MODE`. So a model that accepts the PRESVEC stores sees `0x1006_1400` first, as the run did; a model that does not would stop at `0x3_0003_0100` first. Other groups skip the PRESVEC stores and only store to the table.

## 2. Reads back, polls, reset, read-modify-write

- **Read back and polls: none (established for this routine).** `0xff4886c0` never reads the table back, and no loop in it, in `0xff4891c0`, or in the rest of `0xff482c60` after the stop reads a register and loops on it: there is no deadline between the stop and the end of `0xff4856b0` (a branch scan of the listing, not a read of every value). The only conditional chip read is the test of bit 10 of `SH2_SCRATCH6` (`0x101d_0300`, read at `0xff421c6c` through `0xff421eb0(10)`): set means the routine first prints the installed-memory table (`0xff4829d0`), clear skips it; both continue.
- **Readers elsewhere.** `0xff48a480` reads all 128 registers back (read at `0xff48a69c`, base `0xff48a596`) and `0xff48a750` has a store loop of the same shape (`0xff48ab46`); both are called from `0xff53e74c` and `0xff53e79c`, a later region not traced here (unknown when).
- **Reset value: unknown.** No source gives one; the Linux v5.3 header has no SHub 2 name for it. The PROM does not read the table before it writes it, so no PROM code relies on a reset state; any value works. The UV chips' `NODE_PRESENT_TABLE` rows are a sibling and fill nothing.
- **Read-modify-write: none (established).** The word is built whole in a stack buffer and stored.

## 3. Board type and "UNABLE TO VERIFY DIMM CONFIGURATION: unknown board type"

**What prints it (established).** The string is at `0xff5d73a9`. It is printed at `0xff482770` to `0xff48278c` (address `gp - 1969240`, call to the printf routine `0xff429600`) in routine `0xff4824e0`, which is called once, from the DIMM probe at `0xff4868dc` (after the sixteen SPD requests and the per-DIMM decode loop of that routine).

**Where the tested value comes from (established).** The routine tests a 16-bit word on its stack (`sp + 16`; `ld2` at `0xff482730`), not register `0x5003_1240` (`SH2_XN_IILB_PI_CMP_EXP_DATA0`). That register is stored once with the same word at `0xff48271c` and is not read back by this check. The word is filled by the query routine `0xff48f620` (call at `0xff4825ac`):

1. a per-node cache (`0xff493920`); a hit returns the cached slot byte and 16-bit type;
2. on a miss, if `cpuid[2]` is not the simulator marker `0xaeeeeeee8badbeef`, the L1 query `0xff48ebb0`: request code `0x0013` (`mov r43=19`, `0xff48ec20`), no arguments, destination `0x0ffff006`. The reply is status 0 and two integers: slot (kept as a byte), then type (32 bits). A type of at most 255 that is `A` to `Z` is lowercased; a larger value is stored as it is, its low 16 bits are kept, and `0xff4c9580` sets a PROM flag. Status `-101` retries as request `0x0003` (`0xff48e9e0`) and takes the type from its second integer; other failures return slot 255;
3. if the slot byte comes back 255, `0xff4824e0` overwrites the word with `0xffff` (`0xff482600`). Otherwise the type from the L1 is the word.

**The accepted set (established).** The word is accepted when it equals one of `0x0200` (compare `0xff48273c`), `0x007b` (`0xff482766`), `0x0a00` (`0xff4829ac`) or `0x0e00` (`0xff4829c0`). `0x0200` and `0x007b` continue to the stacked-DIMM adjacency check (`0xff4827a0`, which reads the density and shift fields of the four DIMM records at +24, +28, +40, +44, +56, +60 and prints the "4GB or larger stacked DIMMs cannot be installed in adjacent slots" fatal message only when adjacent stacked parts are present). `0x0a00` and `0x0e00` return with no check.

**Anything else (established).** Every other value takes the branch at `0xff482750` or `0xff48276c` to `0xff482770`, prints the message and returns through the same label (`0xff482540`) as the two no-check boards. Examples that print it: any letter (`'c'` = `0x63`, the SHub 1 style answer), `0x0300`, `0x0400`, `0xffff` (the failure value). The message changes nothing else inside the routine: its only stores are to its own stack and to the board-type word, so it does not alter the DIMM records, the DIMM count or the bank flags and cannot by itself cause "No memory on node". Later readers of the stored word (`0xff481d20` returns 2 for `0x0e00` and `0x007b`, 3 for any other; `0xff43fe30` acts only for `0x0e00`; eight more sites in the memory test group) were not traced, so a downstream effect of a wrong type is unknown. The clock-polarity routine `0xff491a70` asks the L1 again and does not read the word.

**Expected on a real system? (inferred.)** No. A real compute blade must answer `0x0013` with one of the four accepted 16-bit codes. The platform pages show the PROM branching on replies above 255 and the controller firmware returning a halfword of the blade record on this path ([the Altix 4700 I/O chain](../../platforms/sn2/altix-4700-io-chain.md#e1-what-the-ia-blade-reports-to-the-prom), [the Altix 450 page](../../platforms/sn2/altix-450.md#the-per-node-board-type-established-unless-marked)). A model that answers a brick letter such as `c` gets the message. `0x0200` is Linux's `L1_BOARDTYPE_IP63` (a compute board; the blade pairing is inferred); `0x0a00` and `0x0e00` have no name in any source held; `0x7b` is the controller firmware's "IP71". `0x0300`, the base I/O blade (`IBblade`) in the I/O chain page, is a different reply for a different brick: it is not accepted here and would print the message too. That the compute-node request and the I/O-blade request are told apart by their destination word is inferred, not verified.

**Which value a model should return (software expectation).** To avoid the message and run the stacked-DIMM check as the platform's own boards do, answer `0x0013` with status 0, slot, then `0x0200`; `0x0a00` or `0x0e00` skip the check and are also accepted. Which of the four a given 4700 blade reports is unknown without a capture.

## 4. What the PROM needs for the DIMM configuration (16 GB-class node)

All DIMM data comes from the L1, not from SHub 2 registers (established; no SHub 2 register is read to find DIMMs, the DIMM registers are only written).

- **Requests.** Sixteen requests `0x0006` (`0xff48db80` called from `0xff4866bc`), device ids 8, 16, 9, 17, 10, 18, 11, 19, 12, 20, 13, 21, 14, 22, 15, 23, arguments (id, 4, 0, 48), as the trace of the run shows ([L1 requests, section 9](../../software/firmware/snprom/l1-requests.md)). A DIMM is present when status is 0 and the reply is an integer plus a raw block of 48 SPD bytes; any negative status is absent. The decode of the SPD bytes: byte 29 bits 7:2 at `0xff48d1e0` to `0xff48d1fc` (the timing field the page says is range-checked) and byte 42 at `0xff48d450` were seen; the other SPD bytes the three decode routines (`0xff48d490`, `0xff48d0c0`, `0xff48d370`) use were not read here (unknown), so which SPD content gives which size code is not settled.
- **Bank rule (established).** A bank's four positions are tested as a mask: the mask must be `0xf` (`cmp.eq 15` at `0xff486856`); otherwise the bank's density code is set to 7, meaning absent (`0xff486866`), as on SHub 1. So all four positions of a bank must answer, or none count.
- **Size (established for the print, inferred for the codes).** The installed-memory print (`0xff4829d0`) computes a DIMM's size as `0x2000_0000 << code << shift`, where `code` is the per-DIMM density word at +24 + 16 * i of the DIMM record (7 = skipped) and `shift` the word at +28 + 16 * i. A 16 GB-class node therefore needs enough present banks whose density codes give that total. The exact code for a given SPD is unknown.
- **Registers written from it.** `SH2_X_DIMM_CFG`, `SH2_Y_DIMM_CFG`, `SH2_JNR_DIMM_CFG` (all three the same value), the timing words and the refresh words in section 5, and the board-type word.

## 5. The accesses after the stop, in order (node 0, one node)

Every access to a node-addressed register is preceded by two 8-byte reads of `SH2_ADDRESS_MODE` (`0x2011_0000`), left out below. All are 8 bytes. "W" is a store, "R" a load. Names are from the PROM's table. Offsets are local-window offsets (add `0x2_0000_0000`; node 0 even: `0x3_0000_0000 | offset` for the global form). No polls and no deadlines occur in this stretch (section 2). Values marked "from the DIMM data" depend on the SPD decode; the others are read.

The full sequence of `0xff482c60`, from its start (the reads and writes before the stop are given so a model can check its batch; the run reached the stop, so these were accepted):

| # | Direction, register (offset) | Value, site | Grade |
|---|---|---|---|
| 1 | R `SH2_Y_DIMM_CFG` (`0x1_0008`), R `SH2_Y_DQCT_CFG` (`0x1_0058`), R `SH2_Y_CFG` (`0x1_0050`) | the PROM deposits into what it reads; `0xff482dcc`, `0xff482eec`, `0xff48300c` | established |
| 2 | only when just DIMM 0 is populated: R `SH2_Y_ODT_CFG` (`0x1_0048`), W `SH2_X_ODT_CFG` (`0x1_0018`), W `SH2_Y_ODT_CFG` (`0x1_0048`) | bits 23:20 set to `0xf`; `0xff4853cc`, `0xff4854fc`, `0xff48560c`; this runs before step 3, not after | established |
| 3 | W `SH2_X_DIMM_CFG` (`0x1_0000`), W `SH2_Y_DIMM_CFG` (`0x1_0008`), W `SH2_JNR_DIMM_CFG` (`0x1_0010`) | one value to all three, from the DIMM data; `0xff48347c`, `0xff48359c`, `0xff4836bc` | established (access) |
| 4 | W `SH2_X_DQCT_CFG` (`0x1_0028`), W `SH2_Y_DQCT_CFG` (`0x1_0058`) | `0x254215` in bits 24:0; `0xff4837dc`, `0xff4838fc` | established |
| 5 | W `SH2_X_CFG` (`0x1_0020`), W `SH2_Y_CFG` (`0x1_0050`) | `0x4856_5320_3324_110e`, bit 53 also set when the DIMM record word at +8 is 4; `0xff483a1c`, `0xff483b2c` | established |
| 6 | R `SH2_SCRATCH6` (`0x101d_0300`) | bit 10 only; set prints the memory table, clear skips; `0xff421c6c` | established |
| 7 | only for the local node: R `SH2_NODE_ID` (`0x1006_0f00`), W `SH2_NODE_ID` | the value read with bits 47:46 cleared; `0xff48513c`, `0xff48526c` | established |
| 8 | W `SH2_MD_DQLP_MMR_DIR_LOCVEC0..7` (`0x3_0200 + 0x10 * i`) then `SH2_MD_DQRP_MMR_DIR_LOCVEC0..7` (`0x5_0200 + 0x10 * i`), interleaved: left i, right i | all ones; loop at `0xff483bf0`, calls `0xff483ccc`, `0xff483dac` | established |
| **9** | **W `SH2_MD_DQLP_MMR_DIR_PRESVEC0` (`0x3_0100`), W `SH2_MD_DQRP_MMR_DIR_PRESVEC0` (`0x5_0100`), W `SH2_NODE_PRESENT_TABLE[0]` (`0x1006_1400`)** | word 0 = 1 (the stop) | established (order), inferred (value) |
| 10 | the same three for i = 1, 2, 3: PRESVEC `0x3_0110`, `0x5_0110`, table `0x1006_1408`; `0x3_0120`, `0x5_0120`, `0x1006_1410`; `0x3_0130`, `0x5_0130`, `0x1006_1418` | 0 each | established (order), inferred (values) |
| 11 | W `SH2_NODE_PRESENT_TABLE[4..127]` (`0x1006_1420` to `0x1006_17f8`), 124 stores | 0 each | established (access), inferred (values) |
| 12 | W `SH2_MD_DQLP_MMR_DIR_PRIVEC0..7` (`0x3_0300 + 0x10 * i`) and `SH2_MD_DQRP_MMR_DIR_PRIVEC0..7` (`0x5_0300 + 0x10 * i`), left i then right i | `0x4bfff`, `0xc96f25b`, `0xfffffff`, `0x96ffff`, 0, 0, `0x4803f`, `0x48000`; routine `0xff4891c0` | established |
| 13 | W `SH2_MISC_MEM_CFG` (`0x1_0080`) | `0x0fc4_0000_000c_4c4c`; `0xff483f0c` | established |
| 14 | W `SH2_MD_DQLP_MMR_DIR_TIMER` (`0x3_0400`), W `SH2_MD_DQRP_MMR_DIR_TIMER` (`0x5_0400`) | `0x1000`; `0xff48402c`, `0xff48414c` | established |
| 15 | W `SH2_MEM_RED_BLACK` (`0x1_0078`) | `0x4e20_0400`; `0xff48426c` | established |
| 16 | R `SH2_MD_DQLP_MMR_AMO_CFG` (`0x3_4800`), then W `0x3_4800`, W `SH2_MD_DQLS_MMR_AMO_CFG` (`0x4_b000`), W `SH2_MD_DQRP_MMR_AMO_CFG` (`0x5_4800`), W `SH2_MD_DQRS_MMR_AMO_CFG` (`0x6_b000`) | bits 3:2 deposited (or `0xc` when not read); `0xff48437c`, `0xff4844ac`, `0xff4845cc`, `0xff4846ec`, `0xff48480c` | established (access), values from the code |
| 17 | R `SH2_MD_DQLP_MMR_DIR_CONFIG` (`0x3_0000`), W `0x3_0000`, W `SH2_MD_DQRP_MMR_DIR_CONFIG` (`0x5_0000`) | the value read ORed with `0x8000`, to both; `0xff48491c`, `0xff484a4c`, `0xff484b6c`. Other bits are set elsewhere (system size, bit 3) | established |
| 18 | W `SH2_XN_MD_RP_CRD_CTL` (`0x1_00f8`) = 3, W `SH2_XN_MD_RQ_CRD_CTL` (`0x1_00f0`) = `0xb`, W `SH2_PI_MD_RP_CRD_CTL` (`0x1_00e8`) = 4, W `SH2_PI_MD_RQ_CRD_CTL` (`0x1_00e0`) = `0xc` | `0xff484c8c`, `0xff484dac`, `0xff484ecc`, `0xff484fdc` | established |
| | `0xff482c60` returns 0. | | |
| 19 | `0xff4856b0`: R `SH2_Y_DIMM_CFG` (`0x1_0008`); W `SH2_X_DIMM_CFG`, `SH2_Y_DIMM_CFG`, `SH2_JNR_DIMM_CFG` | the read value with bits 37:36 set (clock enables); `0xff48580c`, `0xff48594c`, `0xff485a6c`, `0xff485b8c` | established |
| 20 | R `SH2_Y_REFRESH_CONTROL` (`0x1_0060`); W `SH2_X_REFRESH_CONTROL` (`0x1_0030`); W `SH2_Y_REFRESH_CONTROL` (`0x1_0060`) | interval bits 16:8, hold 22:17, enable 7:0, from the DIMM data; `0xff485cac`, `0xff48643c`, `0xff48654c` | established (access) |

After step 20 the routine prints its closing text (`0xff486c2c`) and `0xff486ad0` compares the node id with its argument and calls `0xff4b2c90` for the local node; no register access there. The next chip accesses are the memory test registers (`SH2_MMRBIST_*`), already on [the shell page](shub2-to-shell.md) and [the model rows](shub2-model-rows.md).

**What a model needs (software expectation).** Plain read-write 64-bit storage for every row above, except that `SH2_ADDRESS_MODE` must keep reading 0 to 4, `SH2_NODE_ID` must read back what was written, and `SH2_SCRATCH6` bit 10 may be anything. The table of 128 `NODE_PRESENT_TABLE` registers is the new range: `0x1006_1400` to `0x1006_17f8`. Rows for the four registers this page adds (the presence-vector pair and the table) are in [registers.shub2.toml](registers.shub2.toml).

## Not read

- The conversion from the bitmap to the stack words (`0xff487fc0`, `0xff487c20`, `0xff487e50`) for a sharing mode other than 0, so the stored words for more than one node.
- The SPD decode routines' use of SPD bytes other than 29 and 42, and so the density code for a given SPD.
- Whether the type word read by the eight later sites changes the memory test.
- The caller region at `0xff53e74c` and `0xff53e79c`, and when the table is read back.
