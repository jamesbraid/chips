# SHub 2: the first memory-test write (`0x3_8000`), the engine behind it, and what the PROM does with the result

Question. A model run of the SHub 2 PROM passes "Initializing memory controller ... DONE", prints the two `shub2_port_status ... Hub got HW err accessing rtr.` lines, then stops on an 8-byte store of `0x800_0000_0000` to `0x3_8000` (global window, node 0). What is that register, which routine stores it, what follows, and does the PROM need the engine or the DRAM to move real data?

Image: `shub2snprom.bin` (snprom 10.54 build 70399, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`), flat at `0xff40_0000`, `gp` `0xff7b_8000`, read in an `ia64-linux-gnu-objdump` listing of the whole image (slots are bundle +0, +6, +0xc). Register names and field ranges are the PROM's own name table (decoded as on [shub2.md](shub2.md#the-node-set-up-method-and-the-crb-timeout-skid-0xff4a9aa0-progress-0x12)); Linux v5.3 and the Linux SN2 tree define no `BIST` register, so no name here is Linux's. Nothing was read on hardware and no SHub 2 specification is held. **Grades**: *established* is read in the listing or the name table, *software expectation* is what the code needs a register to return, *inferred* is reasoned, *unknown* is not settled. A model run is behaviour of the model, not of a chip.

## Answers

| Question | Answer | Grade |
|---|---|---|
| (a) What is `0x3_8000` | `SH2_MD_DQLP_MMR_XBIST_H`, the high half of the X-side data-pattern register of memory-directory port DQLP. Name-table fields: `ARM` 43, `RANDOM` 42, `ROT` 41, `INV` 40, `PAT` 31:0. The value stored, `0x800_0000_0000`, is `ARM` alone: pattern 0, `INV`, `ROT`, `RANDOM` clear | established (name, fields, value); inferred (what the fields do) |
| Bit 43 | `ARM`. The name table gives it field class 7, the class of `SEND`, `START`, `PULSE` and `RESET` fields (`SH2_IPI_INT`, `SH2_PTC`, `SH2_HARD_RESET`): a write-1 trigger, not stored state. The PROM sets it only in the eight `_H` registers (`XBIST_H` and `YBIST_H` of each of the four ports), once per engine command, and never reads or clears it | established (class from the table); inferred (a self-clearing trigger; the class code's meaning is not documented) |
| Routine and phase | The memory test routine `0xff47a970`, in its first action, before it prints "Testing memory" and before it tests the level for "Skipping memory test": a zero fill that starts at bank base + size - size/32 with `BLOCK_LENGTH` size/256 in the first populated bank, part of the credit raise whose BTE timeout message names `memctl_mbist_credit_war()` (the only place the image carries that name). It is not the pattern test (`0xff479340`), not the "Initializing memory" fill (`0xff486c40`) and not discovery | established (routine, phase, start, length); inferred (that the span is the top 1/32: it needs `BLOCK_LENGTH` to count 8-byte units) |
| (b) Accesses | section 2; on a pass the PROM reads `0x2_0088` (twice per command) and, after command `0x10` only, `SH2_MMRBIST_ERR` (`0x80`) `DETECTED` (bit 36); it reads no pattern, ECC or error-port word | established |
| (c) Plain or behaviour | The `0x3_8xxx` registers are plain storage as far as the PROM can tell: they are written before the command, never polled, never read on a pass. The engine starts on the `0x2_0088` command write, not on `ARM`. Reset values: none read before the first write | established (access, order); software expectation (storage suffices); unknown (hardware behaviour, reset values) |
| (d) Next | section 5 | established for the order; inferred for the stated counts |
| Does the PROM need real data? | **Yes, for the processor-side address tests** (section 4): they store 16-byte patterns with uncached stores into the bank and load them back, so the DRAM must be real read-write memory. **No, for the engine tests**: the PROM learns the engine's verdict from `0x2_0088` bits 41:40 and, after command `0x10`, `MMRBIST_ERR` bit 36 | established |
| L1 request `0x100b` | Yes: one instruction site (`0xff4a65c0`), reached from two direct call paths (and possibly two more through untraced method wrappers); section 6 | established (site); unknown (why the earlier run counted four trace lines and later runs two) |

### Short answers on the engine registers

Names others search for: `SH2_MMRBIST_BASE`, `SH2_MMRBIST_CTL`, `SH2_MMRBIST_ERR`, `SH2_MEM_ERROR_SUMMARY`, `BIST_DONE`, `XBIST`, `YBIST`, memory test, `0x2_0080`, `0x2_0088`.

| Question | Answer |
|---|---|
| `0x2_0080` and `0x2_0088` | `SH2_MMRBIST_BASE` (`DWORD_ADDR` bits 49:3, the start of the span) and `SH2_MMRBIST_CTL` (command, block length, `IN_PROGRESS` bit 40, `FAIL` bit 41, `MEM_IDLE` bit 42). The command starts when `0x2_0088` is written with bit 40 set. Established (names and fields from the PROM's name table; what the fields do is inferred). |
| The poll, and what ends it | Reads of `0x2_0088` until bit 40 is clear or bit 41 is set, with a deadline of 20,000,000 microseconds on the real-time clock. On either exit the PROM writes `0x80_0000_0000` to `0xc0` (`SH2_MEM_ERROR_SUMMARY_ALIAS`, which clears `BIST_DONE`, bit 39, of `SH2_MEM_ERROR_SUMMARY` at `0xb8`). The timeout path skips that write. A timeout and a set bit 41 are both ignored by the caller. Established. |
| Accesses per command, and the twelve commands | A completed command is 26 accesses (19 reads, 7 writes). The memory-controller set-up issues twelve of them per populated half (the DDR2 power-up sequence, inferred), tabulated in [the memory-controller page](shub2-memctl-init.md#6-the-memory-test-command-in-full-steps-22-to-24). Established. |
| What a pass reads back | Only `0x2_0088` (twice per command) and, after the command numbered `0x10`, `SH2_MMRBIST_ERR` bit 36. No pattern, ECC or error-port word is read on a pass. Established. |
| Smallest model that lets the memory test pass | On a write to `0x2_0088` with bit 40 set, store the word with bits 40 and 41 clear soon after; accept `0xc0` writes; `0x3_8000` to `0x6_8810` plain storage; `0x2_0080` plain storage; `SH2_MMRBIST_ERR` bit 36 reads 0. The engine tests need no real data; the processor-side address tests need working RAM. Software expectation. Reset values of the pattern ports: unknown. |
| What comes after the memory test | "Initializing memory" (a second fill of every populated bank), then the NUMAlink discovery of [section 5](#5-what-comes-next). Established. |

## 1. Call chain to the stop (all established)

| Step | Site | What |
|---|---|---|
| reset entry | `0xff42fe30` calls `main` at `0xff4302ac` | |
| `main` `0xff42b9c0` | progress `0x17` (`mov r40=23`, `0xff42c210` to `0xff42c21c`), then `call 0xff47a970` at `0xff42c23c` | progress `0x17` is the last non-zero code the run saw |
| memory test `0xff47a970` | after reading `0x1_0010` (`0xff47ad4c`), `call 0xff48c840` at `0xff47ad6c` | the level test (`cmp4.eq p7=1, r38`, `0xff47ad70`) and the "Testing memory" print (`0xff47ad9c`) come after this call |
| `0xff48c840(node, rec)` | `call 0xff48b420(node, rec, 4)` at `0xff48c86c`; then `0xff48c290(node, 1)` | |
| credit raise `0xff48b420` | `call 0xff479880` at `0xff48ba0c` | |
| fill wrapper `0xff479880(node, start, length)` | builds a test description on the stack, command `0x30` (`mov r40=48`), `call 0xff4775c0` at `0xff47998c` | |
| `0xff4775c0(desc, cmd)` | clears the two flag bytes at +76 and +77, `call 0xff47bf60` at `0xff4775fc`, then `0xff47bb60(desc, cmd, 20,000,000)` | |
| port loader `0xff47bf60(desc)` | sixteen stores through the write-64 leaf `0xff420840`; the store is at `0xff420850` | the run's `ip` |

The earlier "Initializing memory controller" reads and the 24 engine commands before the stop belong to `0xff4856b0` ([shub2-memctl-init.md](shub2-memctl-init.md)); they use the `0x2_0088` engine without the pattern ports. The `shub2_port_status` print routine is `0xff4698a0`; which caller prints it before progress `0x17` was not traced (unknown, no effect on the model).

## 2. Every access from the stop, in order (node 0, bank 0 of 2 GiB; each access is preceded by the two reads of `V`, `0x2_2011_0000`, that form the node address)

Addresses are offsets in the node's global window (`0x3_0000_0000 | nasid << (40 - V)`); `0x2_0088` is offset `0x2_0088` written `0x20088`. The 2 GiB bank is the four 512 MB DIMMs: bank size is `4 * (512 MB << density code << shift)` ([shub2-memctl-init.md](shub2-memctl-init.md)); another size changes only the start, length and BTE values below.

| Order | Access | Value | Notes |
|---|---|---|---|
| 1 to 16 | W8 `0x3_8000`, `0x3_8010`, `0x3_8800`, `0x3_8810`, then the same four at `0x4_8xxx`, `0x5_8xxx`, `0x6_8xxx` (`XBIST_H`, `XBIST_L`, `YBIST_H`, `YBIST_L` of DQLP, DQLS, DQRP, DQRS) | `_H`: `0x800_0000_0000`; `_L`: 0 | The value is `(pattern & 0xff_ffff_ffff) \| flagbyte76 << 40 \| flagbyte77 << 41`, with `0x800_0000_0000` or-ed into the `_H` copies (`0xff47bfa6`); X and Y get the same value. The first of these is the stop |
| 17 | W8 `0x2_0080` (`SH2_MMRBIST_BASE`, field `DWORD_ADDR` 49:3) | `0x7c00_0000` | start = bank base + size - size/32 (`0xff48b9ac` to `0xff48b9d6`) |
| 18 | W8 `0x80` (`SH2_MMRBIST_ERR`) | 0 | |
| 19 | W8 `0xc0` (`SH2_MEM_ERROR_SUMMARY_ALIAS`) | all ones | |
| 20 | W8 `0x2_0088` (`SH2_MMRBIST_CTL`) | `0x4_0130_0080_0000` | `BLOCK_LENGTH` `0x80_0000` (size/256), `CMD` `0x30`, `IN_PROGRESS` (bit 40) and `PIO_MODE_STOP_ON_ERR` (bit 50) set |
| 21 | 16-bit progress store `0x58` to the slice's junk-bus LED port | `0x58` | by the poll routine `0xff47b7a0`; the previous code (`0x17`) is restored at the end |
| 22 | poll: R8 `0x2_0088` (after two `V` reads each pass) | needs bits 41:40 not equal to `01` (`IN_PROGRESS` set, `FAIL` clear keeps waiting) | deadline 20,000,000 us on the RTC clock (`0xff420010`); a timeout returns `-3` and goes to the failure report |
| 23 | W8 `0xc0` | `0x80_0000_0000` | after the poll ends |
| 24 | R8 `0x2_0088` | bit 41 must be 0 | set sends the PROM to its error report `0xff4809e0` |
| 25 | W8 `0x1_00d8` (`SH2_PIO_RQ_CRD_CTL`, `DEPTH` 5:0) | 4 | the credit raise; SAL_A had written 2 and the routine took the "old < 4" branch (`0xff48b800`, `0xff48b82c`) |
| 26 to 29 | block transfer engine: W8 `0x3004_0100` (`SH2_BT_ENG_DEST_ADDR_0`), `0x3004_0180` (`NOTIF_ADDR_0`), `0x3004_0080` (`SRC_ADDR_0`), each `bank << 36 \| node << 40` = 0; then W8 `0x3004_0000` (`SH2_BT_ENG_CSR_0`) = `0x1110_0004` | | The Linux v5.3 header names the four registers (established). The name table gives the CSR `BUSY` 20, `ZEROFILL` 24, `NOTIFY` 28, `LENGTH` 15:0, so the word is `BUSY \| ZEROFILL \| NOTIFY \| LENGTH 4` (established). The Linux SN2 tree's driver builds the same word, `IBLS_BUSY \| (mode << 24) \| len`, with mode `BTE_ZERO_FILL` and `len` in cache lines (`arch/ia64/include/asm/sn/bte.h`, `arch/ia64/sn/kernel/bte.c`, commit `69571599c577`; software expectation). `2 * (4 - old)` is the PROM's length |
| 30 | poll: R8 `0x3004_0000` | bit 20 (`0x10_0000`) must clear | deadline 2,000,000 us on the RTC; a timeout prints "memctl_mbist_credit_war(): BTE TIMEOUT ERROR. CSR_0:0x%lx" and the routine returns, so it is not fatal (`0xff48c28c`) |
| 31 to 34 | R8 `0x1_0020`; W8 `0x1_0020` and `0x1_0050` (`SH2_X_CFG`, `SH2_Y_CFG`) with bit 0 set; R8 `0x1_0020` | | `0xff48c290(node, 1)` |

The check after step 23 has two reads of `0x2_0088`: the engine wrapper (`0xff47bb60`, read at `0xff47bd8c`, bit 41 test at `0xff47bd96`) and then `0xff4775c0` (read at `0xff47777c`, `tbit.z` at `0xff477786`). For command `0x10` the wrapper also reads `SH2_MMRBIST_ERR` (`0x80`) between them and sends the PROM to the error report when `DETECTED` (bit 36) is set (`0xff47be30` to `0xff47bf46`); command `0x30`, which the credit raise uses, skips that read. Established.

What each poll needs back: `0x2_0088` bit 40 clear (or bit 41 set, which is a failure) soon after the write; `0x3004_0000` bit 20 clear within 2 s or only a message appears; the RTC (`0x2_101c_0000`) must advance for both deadlines. A plain 64-bit register keeps bit 40 set from the command write, so the engine poll runs 20 s and fails; the BTE poll runs 2 s and prints the message.

Steps 17 to 24 are `0xff47b270` (writes), `0xff47b7a0` (poll) and the check at the end of `0xff4775c0`; the same eight accesses follow every engine command in this page. Established: sites, offsets, widths (all 8 bytes except the progress store), values, branches, deadlines. Software expectation: the register values a pass needs. Inferred: that the start and length select the top 1/32 of the bank. The unit of `BLOCK_LENGTH` is 8 bytes (inferred: the whole-bank fill passes size/8, this one size/256, and 1/32 of the bank is the top-of-bank span the start address names); what lives in the top 1/32 is unknown.

**No pattern or error-port word is read back on a pass.** The pattern registers and `XBIST_ERR_H/L`, `YBIST_ERR_H/L` are read only by the error report `0xff4809e0` through `0xff47d260` (called from `0xff480e1c`), which runs when bit 41 reads set or the poll times out. `MMRBIST_ERR` is the exception: after command `0x10` the engine wrapper reads it and tests `DETECTED`, as above. `XBIST_MASK` (`0x3_8040`, `COMP_DIS` 31:0) is never named by an immediate in the image (no immediate equals any of the eight port mask offsets `0x3_8040`, `0x3_8840`, `0x4_8040`, and so on).

## 3. The credit raise is a bracket (correction to [shub2-to-shell.md](shub2-to-shell.md))

`0xff48b420` is entered twice on a normal run, with different targets:

| Caller | Target | `0x1_00d8` read | Branch | Effect |
|---|---|---|---|---|
| memory test `0xff48c840`, always, before the level test | 4 | 2 (SAL_A) | old < target (`0xff48b990`) | zero-fill the top 1/32 of the first populated bank (`0xff479880`, step 17 to 24), write `0x1_00d8` = 4, run the BTE, poll bit 20 |
| "Initializing memory" `0xff48c8d0`, from `0xff486c40` | 2 | 4 (the PROM's own write) | old > target (`0xff48b840`) | write `0x1_00d8` = 2, then `0xff479880(node, bank << 36, (4 - 2) << 5)`: a zero fill of 64 units from the bank base (512 bytes if a unit is 8 bytes, inferred; the matching BTE word is 4 lines of 128 bytes, the same 512 bytes), control word `0x4_0130_0000_0040` |

An earlier version of the shell page said the second call returns at once because the register reads 2. That holds only if the memory test did not run, which it always does (the fill precedes the level test). With the simulator marker (CPUID register 2 = `0xaeee_eeee_8bad_beef`) the routine returns first (`0xff48b46c`); that is a different path from hardware's.

## 4. The test proper: engine and processor

After the credit raise `0xff47a970` tests the level `r33 & 15`, taken from bits 1:0 of the debug word `0x2_101d_0380` (`0xff429b30`, reading `0xff4ae6f0(0, 2)`; the node-type argument comes from `0xff5b3300`, a stub returning 0, so the "level 1 unless chip type matches" shortcut does not apply). Level 1 prints "Skipping memory test, as requested" and returns. Level 0 (debug word 0) is the default a plain-storage debug word gives: for each of the four banks whose present flag is set and whose `0x1_0010` size field is not 7, it prints a progress dot (R and W8 `0x2_5003_1580`, +1) and calls `0xff479340(level, node, bank)`:

1. **Engine pattern test** `0xff4777f0`: three patterns at level 0 (four at level 2, five at level 3), from the table at `0xff601608`: all-zero with `INV`, all-ones with `INV`, and `1` with `ROT`. Each pattern runs `0xff477220`: sixteen port stores as in steps 1 to 16 (`_H` = `PAT \| INV << 40 \| ROT << 41 \| ARM`), then the engine command `0x30` (start = bank base, length size/8 capped at `0x7f00_0000`), then the sixteen stores again, then command `0x10`. After each command the PROM reads `0x2_0088` and fails the bank on bit 41; after command `0x10` it also reads `MMRBIST_ERR` and fails the bank on `DETECTED` (bit 36). So `0x30` writes the pattern and `0x10` reads it back and compares **inside the engine** (inferred from the order and the use of `0x30` for zero fills; the commands' meaning is not documented).
2. **Zero fill** `0xff4775c0` with command `0x30`, pattern 0, whole bank.
3. **Processor address tests** `0xff478130(level, node, bank)`: five subtests, named in the failure report as "Base Address", "Walking Address", "Base + Walk/Inv", "Addr March/Inv" and "Short Sequences". They store 16 bytes (two 8-byte stores) of a data pattern from the 16-entry table at `0xff5d6758` and read them back with the compare `0xff47b090`, which loads the 16 bytes from the same address and compares them with the expected pair, or its complement. The addresses are uncached: `bit 63 \| 3 << (38 - V) \| node << (40 - V) \| bank << (36 - V)` plus the offset, where the offsets walk single bits up to the bank size and one run covers 256 contiguous bytes (read in the listing; the number of accesses was not counted). With the simulator marker the bank size is taken as 64 KiB (`mov r56=65536`, `0xff478330`).

Therefore: the engine tests need `0x2_0088` to finish with bit 41 clear and, after command `0x10`, `MMRBIST_ERR` bit 36 clear (a plain register the PROM wrote 0 to at step 18 does both), and they leave nothing else the PROM checks. The processor tests need the DRAM at those addresses to return what was stored (a plain RAM region works); a hole is a bus error, and a stale or aliased cell fails the test (`MAIN MEMORY ERROR`), after which the PROM marks the bank failed and clears its present flag (`0xff47af40` to `0xff47af80`). The tests leave non-zero patterns scattered through the bank; the next thing that clears them is the "Initializing memory" fill (command `0x30`, pattern 0, `0x4_0130_1000_0000`). The PROM contains no check that memory reads zero after that fill (none found; not exhaustive), so the engine need not clear RAM for the PROM to pass; a model that does clear it must not clear the cache-as-RAM window.

**Cache-as-RAM caution (inferred).** Before memory is initialised the PROM keeps its working data at physical `0x100_0000` through the PAL call of index `0x208` ([shub2-model-rows.md](shub2-model-rows.md); the role is inferred). The engine commands above cover bank offsets from 0, so an engine that really writes the pattern and the zero fill would overwrite that window if the model backs it with the same bytes; likewise the walking-address store at offset `0x100_0000` of the AS=3 address. On hardware the engine writes DRAM and the PROM data sits in the processor cache. Keep the window apart from the bank, or let the engine be data-less.

## 5. What comes next

In order, with the established sites in [shub2-to-shell.md](shub2-to-shell.md): bank loop of section 4 for each populated bank, then "DONE" (`0xff47aedc`) and return to `main` (progress `0x17` still current); R `0x2_101d_0380` bit 8 (`0xff4ae670(8)`); R `0x1_0010` (`0xff4879d0`); "Initializing memory ..." `0xff486c40` (a mode-1 `0xff479340` fill of every populated bank: steps 1 to 24 again with start `bank << 36`, length size/8, then the restore fill of section 3, `0xff48c290(node, 0)`, four zero stores to the first cache lines, `DIR_CONFIG` bit 3); the empty hooks (progress `0x18`, `0x19`); "Switching to RAM and testing CPU ..." (`0x40` to `0x45`, SAL shadow with engine command `0x40`); `main_two` (`0x1a` to `0x1e`) including discovery `0xff450350` (progress `0x1c`).

**Discovery and "Found N objects".** The line "Discovering NUMAlink connectivity ..." (`0xff450556`) and "Found %d objects" (`0xff450260`) are printed by `0xff450350`; they appear after the memory test, so the run has not reached them. With a network interface present (SCRATCH1 bit 40) each port is probed by `0xff4690b0`: the port is up only when `0x2_5000_0000 + 0x2000 * p` reads low nibble `0xe` and `0x2_5000_1040 + 0x10 * k` bits 22:16 become non-zero; anything else is "down" and no neighbour is probed. The two "failed" lines already printed are that answer from the earlier status routine. With both ports down the pass ends with one chipset, so the count is one object ([shub2-to-shell.md section 4a](shub2-to-shell.md#4-main_two-0xff42cd70-codes-0x1a-to-0x1e), [shub2-object-count.md](shub2-object-count.md)). Established: the probe offsets and tests; inferred: the final "Found 1 objects" text for one node, which no run has reached.

## 6. L1 request `0x100b`

The 4700 PROM sends it. The immediate `4107` is an instruction operand once, at `0xff4a65c0` in `0xff4a64f0`, which builds the request (three arguments) and sends it through `0xff494350` and `0xff495020`. `0xff4a64f0` has one caller, `0xff430cfc` in `0xff430b00`, reached on both branches of the node-id test at `0xff430b5c`. `0xff430b00` has four call sites: `main` (`0xff42bbac`, after progress `0x12` and before the memory controller), the routine `0xff42b7f0` (`0xff42b8dc`), which `0xff42fe30` calls at `0xff43058c` on a different path from its call of `main` at `0xff4302ac`, and two small wrappers (`0xff430640` at `0xff43066c`, `0xff4306a0` at `0xff4306cc`) that are not called directly: their addresses sit in function descriptors at `0xff670fb0` and `0xff671350`, which were not traced. Those two are a third and fourth possible path. Whether one processor runs both was not traced. Each call sends once; the send routine `0xff4a08d0` repeats a failed send until a 15 s deadline (`0xe4e1c0` us). Established: the single instruction site and the two direct call paths (the two wrapper paths are untraced). Unknown: why the run counts differ. Every count in both runs is even (two for each command, sixteen for `0x0006`), so each request may be traced twice, which would make the earlier four lines two requests and the later two lines one. Either reading fits two call paths or a resend; the untraced wrappers could add more. What would settle it: the sequence and tag bytes of the `0x100b` frames in an L1 chunk trace of a new run.

## 7. Unknown, and what would settle each

| Unknown | Route |
|---|---|
| Reset value, readback and any side effect of the `0x3_8xxx` ports; whether `ARM` self-clears and what it latches (the PROM writes `_H` before `_L`) | a SHub 2 specification, or a read-only register read on an Altix 4700 (needs the owner's approval; none exists) |
| Engine semantics: what `CMD` `0x30`, `0x10` and the early-path `0x10` mean, the effect of `INV`, `ROT` and `RANDOM`, the unit of `BLOCK_LENGTH` (8 bytes inferred), the word the bit-50 flag selects | the same; or the failure report's reads of the error registers, read in full (`0xff4809e0`, `0xff47d260`) |
| What the top 1/32 of a bank holds (the zero-filled span of section 2) | a SHub 2 specification; the directory sizing code of `0xff488140` |
| The BTE's effect: source, destination and notify address are all the bank base. The word is a zero fill with notify: the Linux SN2 driver zeroes `len` cache lines at the destination and expects the notify word to be rewritten on completion; the credit raise waits only for bit 20 of the CSR to clear | a SHub 2 specification; what value the hardware writes to the notify word (not in the driver's source) |
| Whether any later code needs RAM zeroed after "Initializing memory" | a search for reads of memory the PROM never stored; not found in the code read here |
| Number of processor-side test accesses per bank | counting the loops of `0xff478130` (`0xff4785b0` to `0xff478e20`); not done |
| Which caller prints `shub2_port_status` before progress `0x17` | reading the callers of `0xff4698a0` (`0xff469420`, `0xff46a120`) back to `main` |
