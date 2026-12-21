# SHub 2: the routing tables the PROM writes after numbering (`0x2_5002_0000` block, first store `0x2_5002_4000`)

Question. After "Waiting for peers ... DONE" the SHub 2 PROM stores `0x800000000000000f` to `0x2_5002_4000` (address seen as `0x5002_4000`).
Which routine, which step, which register block, and does the PROM read any of it back? The SHub 1 tables
(`md_local_table` at `0x1_5002_4000`, 128 entries) are in [registers.md](registers.md), the SHub 2 rows in [registers.shub2.md](registers.shub2.md); this page is the SHub 2 account and shows the SHub 1 unit assignment does **not** carry over.

Image: `shub2snprom.bin` (snprom 10.54 build 70399, SAL 1.54, sha256 `3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`), read in a
flat `ia64-linux-gnu-objdump -D -b binary -m ia64 --adjust-vma=0xff400000` listing; the PROM's own register-name table was decoded as described in
[prom-scratch.md](../../software/firmware/snprom/prom-scratch.md). Nothing was run and no hardware was read. **Grades:** *established* is read in the listing or the name table, *inferred* is reasoned,
*software expectation* is what the PROM requires of a model, *unknown* is not settled.

## Short answers

Names others search for: `SH2_NI0_LOCAL_TABLE`, `SH2_NI0_GLOBAL_TABLE`, routing table, `0x5002_4000`, "Distributing routing tables", progress `0x1d`.

| Question | Answer |
|---|---|
| Which function stores `0x800000000000000f` to `0x5002_4000` | Method slot `0x1d8` (`0xff46a910`), called per object from "Distributing routing tables" (`0xff467320`) after numbering, under progress code `0x1d` (29). Established ([section 1](#1-which-function-which-step-established)). |
| What register block it is | `SH2_NI0_LOCAL_TABLE`: 256 entries of 8 bytes, `VALID` bit 63, `V0` bit 4, `DIR0` bits 3:0; the global table is at `+0x800`. Five units (IILB, PI, NI0, NI1, MD) sit at `0x5002_0000` to `0x5002_9fff`. The SHub 1 unit assignment does not carry over ([section 2](#2-the-register-block-name-and-offsets-established-field-positions-and-role-inferred)). Name, offsets and entry count established; field positions inferred (the field table was not traced); role inferred. |
| Does the PROM read an entry back | Only when bit 0 of the flag byte at object offset 43 is set; clear (expected for a lone node) writes every entry and reads none. Plain 64-bit storage satisfies either mode ([section 3](#3-does-the-prom-read-it-back-established-structure-unknown-selector)). The selector is unknown. |
| The next writes after the first | `0x5002_4008`, `4010`, `4018`, `4020`, `4028`, `4030`, `4038`, `4040`, `4048`, `4050`, then up to `0x5002_47f8`, the global table `0x5002_4800` to `0x5002_4ff8`, then `0x5002_5000` = 0 ([section 4](#4-accesses-after-the-first-write-one-node-unconditional-mode)). Offsets and order established; values inferred. |

## 1. Which function, which step (established)

| Level | Address | What |
|---|---|---|
| `main_two` (`0xff42cd70`) | `0xff42d1ec` | progress code 29 (`0x1d`), through `0xff420380` |
| numbering | `0xff42d20c` | `0xff455e80`, before the tables (failure code 139) |
| "Distributing routing tables" | call `0xff42d24c` to `0xff467320`; string printed at `0xff46753c`; failure code 140 | walks the node record, one pass per object |
| per-object call | `0xff467cac` | indirect call of method slot `0x1d8` (load of `[class + 472]` at `0xff467c80`); first a progress dot (`0xff44f470`, R/W `0x2_5003_1580`) at `0xff467c2c` |
| SHub 2 slot `0x1d8` | `0xff46a910` | descriptor `0xff670d20` in table `0xff5fce08` (slot at `0xff5fcfe0`, part `0x254` not independently checked); the TIO table's slot is `0xff46eaa0` ([neighbour page](shub2-numalink-neighbour.md)) |
| vector write | call at `0xff46ae1c` to `0xff41ad30` | arguments: route (object word at +24 from the slot's argument pointer), the local node id, address `0x5002_4000 + 8j`, data |
| route 0 (local) | `0xff41ad30` branches to the vector path only for a non-zero route (`0xff41ad6c`); route 0 falls through | forms an address, then calls the leaf |
| leaf write 64 | call `0xff41aeac` to `0xff420840`, store `st8 [r32]=r33` at `0xff420856` (bundle `0xff420850`) | the faulting store |

Frame arithmetic (established): `0xff41ad30` opens with `alloc r57=ar.pfs,30,27,0`. The disassembler prints alloc as frame size, local size and rotating size, so the frame is r32 to r61, the locals are r32 to r58 (r57 keeps `ar.pfs`) and the outputs are r59 to r61. The leaf `0xff420840` has no alloc, so after the call its r32 and r33 are the caller's r59 and r60: the address formed in r59 is the store address, and r60 is the data. That the read helper `0xff4207a0` receives the V-register address the same way is inferred.

Address formed on route 0 (established, `0xff41ad76` to `0xff41aea6`): two reads of `V` at `0x8000000220110000` (`0xff41ad8c`, `0xff41ae2c`), then
for an even node id `N`: `0x8000000300000000 | offset | N << (40 - V)`, the global window of node `N`; for an odd `N`: `0x8000000000000000 | offset | N << (40 - V) | 0x80000000 | 1 << (38 - V)`.
For node 0 the target is `0x3_5002_4000`, the global-window alias of the local `0x2_5002_4000` ([address map](../address-map.toml)); the odd-id window is not described elsewhere and was not decoded further.
The model's report of `0x5002_4000` is that offset without the window bits (model side, not read). The node id comes from `0xff420290`: `0x2_1006_0f00 >> 32`, masked ([shub2.md](shub2.md)).

The slot receives a pointer P to the object. Fields it uses (established offsets from P): +0 node id (16 bits, replaced by the local id for the vector call), +2 part, +24 route, +32 class pointer, +43 flag byte, +48 pointer to
a per-port route-information block. The block is 40 bytes per port starting 40 bytes in: +16 pointer to a 256-byte array A (low nibble: direction for the NI tables, high nibble: for the others), +24 pointer to a second array B, +3 flag byte.
**Unresolved:** the walk at `0xff467320` steps objects by 72 bytes and passes the entry start plus 48 as P, yet P+43 and P+48 lie beyond 72 bytes from the entry start; the layout is read by offset only. The same oddity is on [the shell page](shub2-to-shell.md) (`0xff44d500` reads bytes at +90 and +104 of a 72-byte entry). Route: read the allocation size and the copy in the insert `0xff44dad0` to see whether the 72 bytes are a header of a larger record or the stride is not the record size.

## 2. The register block (name and offsets established; field positions and role inferred)

The PROM's register-name table has record 879 at `0xff61f428` (= `0xff61bd38 + 16 * 879`; field table index 2486, four fields). Its name offset `0x8337` resolves against the name pool at `0xff620cf8`; that base is inferred from the neighbouring records 878 and 880 (`SH2_PI_RSP_PLANE`, `SH2_NI0_GLOBAL_TABLE`). The record names `0x5002_4000` **`SH2_NI0_LOCAL_TABLE`**: the bit fields VALID bit 63, `V0` bit 4, `DIR0` bits 3:0, bits 62:5 reserved, are read from the field table index but that table was not traced, so the positions are **inferred** (settle by dumping field table index 2486 from the image). Fifteen records give the whole block, five units at a `0x2000` stride in the SHub 1 order, each with a local table, a global table and an override entry:

| Unit | Local | Global | Override | Fields beyond `V0`/`DIR0` |
|---|---|---|---|---|
| `SH2_IILB_*` | `0x5002_0000` | `0x5002_0800` | `0x5002_1000` | `NI_SEL0` bit 5 |
| `SH2_PI_*` | `0x5002_2000` | `0x5002_2800` | `0x5002_3000` | `NI_SEL0` 5; `DIR1` 11:8, `V1` 12, `NI_SEL1` 13 |
| `SH2_NI0_*` | `0x5002_4000` | `0x5002_4800` | `0x5002_5000` | none |
| `SH2_NI1_*` | `0x5002_6000` | `0x5002_6800` | `0x5002_7000` | none |
| `SH2_MD_*` | `0x5002_8000` | `0x5002_8800` | `0x5002_9000` | as PI |

(add `0x2_0000_0000` for the local window). On SHub 1 `0x1_5002_4000` is the **memory-and-directory** table; on SHub 2 it is NI port 0's. Do not reuse the SHub 1 unit mapping.

- **Table, not router or NI-port control:** this is a routing table of the node's own chip, local to the node (port 0's; port 1's is `0x5002_6000`). The router chips' tables (`R4_*_LOCAL_TABLE`) are a different register set. Established for the name and fields; inferred for "routing table of port 0" (name and the PROM's use).
- **Entries and stride (established):** 256 entries of 8 bytes. Local `+0x000..0x7f8`, global `+0x800..0xff8` (the PROM's loops run 0 to 255, `0xff46ae30`, `0xff46afc6`), override one doubleword at `+0x1000`. SHub 1 has 128 local and 16 global entries; the SHub 2 sizes are the PROM's loop bounds, not a header.
- **Index (established for the loop, inferred for the meaning):** entry j is the j-th byte of array A (local) or B (global) of the port's route block, read as `(byte >> 0) & 15` (`0xff41bc00`, nibble index 0). The local table's own entry is the object's node id mod 256 (`0xff46abe0` to `0xff46ac4c`). So j is the destination node number (low 8 bits).
- **Value and store rule (established computation, inferred meaning):** every value written has bit 63 set: `movl r51=0x8000000000000000` at `0xff46aa46`, `or r15=r51,r8` at `0xff46acfc`, `st8 [r62]=r15` at `0xff46ad56`. The conditions decide whether an entry is stored at all. Local table, entry j: `j == 0` is always stored (`0xff46ad1c` to `0xff46ad40`); otherwise it is stored only when `nibble != 0xf` or `j` equals the match value, the object's node id mod 256 (`0xff46ad36`, `0xff46ad3c`). An entry with nibble `0xf`, `j != 0` and no match is skipped and keeps its prior value, which for a model is its reset value. Global table: not independently checked (the earlier rule, bit 63 set whenever `nibble != 0xf`, is at `0xff46aef0` to `0xff46af00`). `0x800000000000000f` is entry 0 with nibble `0xf`: VALID set, `DIR0 = 0xf`. Reading `0xf` as "no outgoing port" follows the PROM's compare with 15 and the SHub 1 page; no source states it: **inferred**. The PROM never sets `V0` (bit 4) in the NI tables.
- **Where the nibble comes from (unknown):** the route arrays are built by the route calculation before this step ("Calculating routes"); not traced. Entry 0's nibble is `0xf`; the other entries of A were not read.
- **IILB, PI and MD (established arithmetic):** the same loop writes these three units with one value each: port 0's high nibble in `DIR0` (else port 1's high nibble with `0x20`), copied into bits 11:8 (`0xff46b0d0` to `0xff46b150`); the first pass uses the +16 arrays (`0xff46b050` to `0xff46b2fc`), the second the +24 arrays (`0xff46b340` to `0xff46b58c`).

## 3. Does the PROM read it back? (established structure; unknown selector)

Every table write goes through `0xff41ad30`. The slot reads an entry first (vector read `0xff419e80`, calls at `0xff46adbc`, `0xff46af4c`, `0xff46b1cc`, `0xff46b45c`) only when bit 0 of the flag byte at P+43 is set (`0xff46aab6` to `0xff46aacc`); with the bit clear it writes every entry and reads nothing (`0xff46ad7c` branches to `0xff46adf0`). The byte is set only by properties 2 and 19 of the object-property setter `0xff45d070` (switch cases `0xff45d530`, store `0xff45d220`); its four callers (`0xff42cbac`, `0xff4dae8c`, `0xff4e02bc`, `0xff4fbe5c`; no descriptor points at it) pass properties 12 and 21 only. So the unconditional mode is the expected one on a lone node (**inferred**: other stores to the byte, such as a copied record, were not enumerated).
Route 0 read (`0xff419e80`) is one `ld8` of the same formed address stored through the caller's pointer. The caller tests the returned r8 as a status after each read call: `cmp4.lt r8,r0` at `0xff46adc0` branches to `0xff46b750` when the status is negative. **Plain 64-bit storage** is enough in either mode, as far as that test shows.

## 4. Accesses after the first write, one node (unconditional mode)

Each write below is preceded by the two `V` reads of section 1. All offsets add `0x2_0000_0000` (or the node window).

| # | Access | Value | Where | Grade |
|---|---|---|---|---|
| 0 | W8 `0x5002_4000` | `0x800000000000000f` | `0xff46ae1c` (faulting) | established |
| 1..10 | W8 `0x5002_4008`, `4010`, `4018`, `4020`, `4028`, `4030`, `4038`, `4040`, `4048`, `4050` | nibble of A[j] with bit 63 set; written only where section 2 stores the entry | same call | established (offsets, order); inferred (value) |
| then | W8 `0x5002_4058` to `0x5002_47f8` | same rule | same | established |
| then | W8 `0x5002_4800` to `0x5002_4ff8`, 256 writes | nibble of B[j] with bit 63 set; global store rule not independently checked | `0xff46afac` | established (offsets); inferred (values) |
| then | W8 `0x5002_5000` | 0 | `0xff46c26c` | established |
| then | one RMW, port 0, by byte +3 of the port block (`0xff46c290`): bit 5 set, R then W8 `0x5003_0490` (OR 1); bit 5 clear, which runs only when r33 == 0 (`0xff46c2b6`): R then W8 `0x5003_0520` (clear bits 15:8, set bits 15:14); bit 5 clear and r33 != 0, none | | `0xff46c3dc`, `0xff46c42c`; `0xff46c30c`, `0xff46c36c` | established (offsets, conditions); the byte is unknown; r33's router meaning inferred |
| then | port 1: the same with `+0x2000` for tables (`0x5002_6000`, `0x5002_6800`, `0x5002_7000`) and `+0x200` for the RMW (`0x5003_0690` or `0x5003_0720`) | | loop `0xff46afe0` | established |
| then | W8 `0x5002_8000 + 8j`, `0x5002_0000 + 8j`, `0x5002_2000 + 8j`, j = 0 to 255, in that order per j; then the same at `+0x800` | combined nibbles, section 2 | `0xff46b22c`, `0xff46b27c`, `0xff46b2cc`; `0xff46b4bc`, `0xff46b50c`, `0xff46b55c` | established |
| then, if the halfword at record +8 has bits 0 and 3 clear | W8 `0x1006_8300` (`SH2_MCAST_MASK`, byte fields cleared from the previous value), W8 `0x1006_8200` (`SH2_MCAST_INV_CONFIG`, 0), then W8 `0x5002_1000`, `0x5002_9000`, `0x5002_3000` := 0 | | `0xff46b6cc`, `0xff46b71c`, `0xff46b7ac`, `0xff46b7fc`, `0xff46b84c` | established (sites); the halfword's value unknown |

Other values of that halfword take paths from `0xff46b920` and `0xff46bea0` that were not read, and a following call chain (`0xff469a50`, `0xff4b7b60`, `0xff4a9880`) runs when the object's word at +56 has bit 16 set; not read.

## 5. What the model must do

1. Treat `0x2_5002_0000` to `0x2_5002_9fff` as 64-bit read/write storage, access width 8, with the five-unit layout above. Keep all 64 bits: PI and MD entries carry bits 13:8.
2. Answer the same offsets through the node's global window: a route-0 write lands at `0x3_0000_0000 | N << (40 - V) | offset` for even `N` (and the odd-id form). Without that alias the first write faults even after step 1.
3. Keep `0x2_2011_0000` stable (read twice per access). Reset value of the tables: unknown, 0 satisfies the PROM.
4. Plain storage for `0x2_5003_0490/0690` and `0x2_5003_0520/0720` (read, modify, write back) and for `SH2_MCAST_MASK` and `SH2_MCAST_INV_CONFIG` (`0x2_1006_8300`, `0x2_1006_8200`).
5. Do not give the registers side effects: no routing behaviour is needed for one node.
6. If the model later logs an unexpected offset in the block, compare it with section 4; anything outside `0x5002_0000..0x5002_9008` is a different register.

## Still unknown, and what would settle it

- The content of route arrays A and B for a lone node, hence every value except entry 0. Settled by tracing "Calculating routes" (the route-table builder behind the +48 pointer), or by one model run that logs all 256 writes.
- Whether the flag byte at P+43 is ever set on a node that takes part in discovery (a model run reading `0x2_5002_4000` would show it); the other stores to it.
- The meaning of `V0`, `NI_SEL0` and entry values other than `0xf` in hardware, the hardware reset values, and whether the override entry at `+0x1000` has a power-on state other than 0 (no public SHub 2 header names these; the SHub 1 header's `_INIT` macros are SHub 1).
- The halfword at record +8 and the paths from `0xff46b920` and `0xff46bea0`.
- The object layout oddity (offsets above the 72-byte stride) in section 1.
