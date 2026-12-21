# IP35 processor slices: how each slice sees low node memory (exception vectors, cache-error area, cached alias)

Question. On an Origin 3000 node (Bedrock, IP35) up to four processors share one node's memory. IRIX 6.5.30 writes
each processor's exception vectors to low memory at addresses that depend on the processor's slice number. Which
address bits does the node controller change for a slice's low-memory accesses, over what range, for which access
types, does the processor interface or the processor core do it, and how does the cached alias (CALIAS) fit?

Also searched as: PI low memory, UALIAS, CALIAS, per-slice vectors, `PI_CALIAS_SIZE`, Origin 350, Tezro, IP53 slice XOR, interface 1 processors. For which access types the remap applies (instruction fetch, cached, uncached, DMA), who applies it and the reset state, see the table below.

Grades: **established** (read in the named bytes, or a published source states it), **software expectation** (shipped
code relies on it; the code is established, the hardware behaviour is not), **inferred** (reasoned, reasoning given),
**unknown** (route to settle it given). No Bedrock specification is held and no hardware read is recorded, so a statement
about Bedrock hardware on this page is a software expectation at best (shipped code or a public header for the register relies on
it), and most are inferred.

## Answer in one table

| Part | Statement | Grade |
|---|---|---|
| Slice number | `slice = PI_CPU_NUM`: bit 0 is the processor slot (A or B), bit 1 the interface (PI0 or PI1), so slices 0 to 3. IRIX keeps it in a per-processor byte at offset 1320 | established (code); the register meaning is a software expectation (public header, [Bedrock PI](../../devices/bedrock_pi/README.md)) |
| Where slice `s` keeps its low-memory state | node offset `s << 15` (0x8000 apart): the cache-error frame of slice `s` is at node offset `(s << 15) + 0x568`, read by the kernel through an explicit node address | software expectation |
| Cached alias | cached accesses to node offset below `0x1000 << (code - 1)` bytes (code 0 = off) go to the reader's own node memory; IRIX's boot processor stores code 2, 8 KiB, on every node (section 1) | software expectation (the store is established code; the hardware effect is the public header's statement) |
| Is the cached alias per slice | **no**: the slices of a node share one cached view, so vector fetches (kseg0 `0x80000000`, `0x80` and so on) read node offset 0, 0x80, 0x180 for every slice | inferred |
| Per-slice view | **uncached** accesses to the low alias space (the part of the uncached alias that reaches the reader's own memory, UALIAS) have address bits 16:15 exclusive-ORed with the slice number, over at least the first 0x20000 bytes (128 KiB). It covers instruction fetch and data, not explicit node-addressed accesses | inferred |
| Who applies it | the node controller's processor interface; the R12000/R14000 core has no slice-dependent addressing | inferred |
| DMA and other requesters | unknown (no slice exists for them) | unknown |
| Reset and PROM state of `PI_CALIAS_SIZE` | PROM 6.210 stores 1 (4 KiB) on every processor's reset path; the boot processor's `mlreset(0)` then stores 2 on both interfaces of every node; reset value unknown | established (stores and call path), software expectation (what the register then holds), unknown (reset) |

What an implementer needs, if these inferences are taken as the rule. For a processor of slice `s`:

1. A cached access to node-local offset `a` below the alias size reaches the node's own memory at `a`, the same for every slice.
2. An uncached access through the uncached alias space (the `0x9000...` special space, the compatibility segment at `0xffffffffa0000000`
   if it carries that space, and kuseg while ERL is set) to offset `a` below 0x20000 reaches the node's own memory at `a ^ (s << 15)`.
3. An access carrying an explicit node number is not changed.

That reproduces everything the kernel does below: slice 1's store to `0xa0008080` lands at node offset `0x80`, where every
slice's cached vector fetch finds it, and slice 1's cache-error code at `0xa0000100` lands at `0x8100`.

## What was read

| Item | Identity |
|---|---|
| IRIX 6.5.30 IP35 `kernel.o` | sha256 `2e847fdcadfdb958f84acf54ac91325980a0bfcce282f89b6df70da1043b47c4`; offsets are `.text` offsets, relocations read with `objdump -dr`. The linked 6.5.30 address is the offset plus `0x40180` (the existing sites `0x2dbcc` and `0x2dd8c` link at `0x6dd4c` and `0x6df0c` in [decode-reset-and-kseg1.md](../decode-reset-and-kseg1.md)) |
| IRIX 6.5.30 IP35 `os.a` | sha256 `d6ad87d7d844455cde58e43cfbafe4b6415e6e27ac141e70727800090a9e3cf0`; member `startup.o`, which holds `mlsetup` |
| IRIX 6.5.30 IP35 linked `unix` | sha256 `412a1aae553a348376bc30cacbaf65044de1745d30222f02ec5f88297dcb1dfa`; read for the callers of `mlreset` and `mlsetup` and for other writers of `PI_CALIAS_SIZE` |
| IRIX 6.5.30 IP27 `kernel.o` | sha256 `0e5875e8ed602411d59a77be27057dbb54f12da19393015e101afdc158b74212`; the Origin 2000 counterpart, read for the same routines |
| IP35 CPU PROM 6.210 | unpacked segment sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, load `0xc00000001fc00000`; addresses are `0x1fc...` load addresses |
| Public Linux | tag v2.6.12 `include/asm-mips/sn/addrs.h`, `kldir.h`, `sn0/addrs.h`; v2.5.40 `include/asm-ia64/sn/sn1/hubmd.h` and `sn1/addrs.h`; the out-of-tree IP35 port's `arch/mips/include/asm/sn/sn1/addrs.h`; mainline `arch/mips/sgi-ip27/ip27-init.c`, `ip27-memory.c` |

## 1. What the shipped kernel does (established code)

**Vector writer.** `_hook_exceptions` (`kernel.o` 0x2db7c, 836 bytes, linked 0x6dcfc) is called once by every processor from
`cboot` (call at 0x263dc), after `mlreset` and before `per_cpu_init`. It reads the slice from the byte at offset 1320 of its own
per-processor data (loads at 0x2dbc8, 0x2dce4, 0x2dde4) and copies code with word stores through the compatibility
segment `0xffffffffa0000000`:

| Vector | Code copied | Destination | Site |
|---|---|---|---|
| 0x000 | TLB-refill prolog (16 bytes), patched first word, then either the inline refill handler or a jump stub (limit 128 bytes, assertion at 0x2deac) | `0xa0000000 \| (0x80000000 ^ (slice << 15))` | 0x2dbd8 to 0x2dc44 |
| 0x080 | same | `0xa0000000 \| (0x80000080 ^ (slice << 15))`, literal `.lit8`+0x310 | 0x2dce8 to 0x2dd48 |
| 0x100 | cache-error code `_ecc_errorvec` to `_ecc_end` (88 bytes, 0x2e2c0) | `0xa0000100`, **no slice term** | 0x2dd8c to 0x2ddc4 |
| 0x180 | general-exception jump `_j_exceptnorm` (16 bytes, 0x2dec0) | `0xa0000000 \| (0x80000180 ^ (slice << 15))`, literal `.lit8`+0x318 | 0x2dde8 to 0x2de28 |

So slice 1, 2 and 3 write their refill and general vectors at node offset 0x8000, 0x10000 and 0x18000 plus the vector, and all
four slices write the cache-error code to the same address. The routine then stores two per-processor mapped-page addresses (`0xffffffffffffc000`, `0xffffffffffffc560`) into a per-node
structure (through an explicit `0x9600000000000000` plus node address) and calls `flush_cache`. The Origin 2000 routine
(`kernel.o` 0x33b7c) has the same shape with a one-bit slice test: slice 0 uses `0xa0000080`, any other slice `0xa0010080`
(offset 0x10000, its per-processor byte is at 1312); the cache-error vector again has no slice term.

**Cache-error handler data.** The code at 0xa0000100 (`_ecc_errorvec`, 0x2e2c0) saves `k0`, `k1` and `at` with
`sd ...,0x4c8(zero)`, `0x4d0(zero)` and `0x400(zero)` and reads a stack pointer from `0xfe0(zero)`; `ecc_exception` (0xa690)
sets `k1` to 0x400 and builds its frame at `k1 + 360`, which is 0x568, and its stack at `0xfd0` or the word at `0xfe0`. These
are addresses below 0x1000 reached with the status register's ERL bit set, where kuseg is unmapped and uncached. Every
processor of every node runs the same code, so the hardware must show each processor its own memory there.

**Where the kernel reads those frames back.** `ecc_printPending` (0x3c608) walks every processor's data and forms
`0x9600000000000000 + (node << 33) + ((slice << 15) + 0x568)` (loads of the slice at 0x3c69c, shift at 0x3c6a4, add at 0x3c6ac;
the node comes from the halfword at offset 1068). So slice `s`'s frame is at node offset `(s << 15) + 0x568` for the writer
that stored it at `0x568`: whatever the hardware does to a low uncached address, it adds the slice term `s << 15` to an offset
below 0x8000. **Software expectation**, both ends read. In `kernel.o` these are the only two routines that shift the slice by 15
(checked at all 81 byte loads at offset 1320, the next 14 instructions after each).

**Cached alias.** `memory_iscalias` (0x100c4) reads `PI_CALIAS_SIZE` through `0x9200000001000028`, masks the argument to 33
bits (node offset) and returns true when the size code `c` is nonzero and the offset is below `0x1000 << (c - 1)`.
`page_local_calias` (0x10124) does the same for a page number. Code 1 is 4 KiB, 2 is 8 KiB, doubling to 15 (64 MiB), the same table the
Origin 2000 header gives. `mlreset` (0xd7cc, linked 0x4d94c) takes a flag. At 0xd83c `beqz s3` takes the store path only when the flag is 0; with a
nonzero flag it flushes the TLB and caches (0xd844, 0xd84c) and returns. The flag-0 path stores 2 to
`PI_CALIAS_SIZE` of **both** interfaces of every node (store at 0xdb08, linked 0x4dc88; node-indexed aliases `+0x1800028` and
`+0x1a00028`), next to the region-present stores (0xdb00), looping over `maxnodes`.

Who calls it with which flag. The only call in `kernel.o` is in `cboot` (0x263c0, `li a0,1` at 0x263bc), reached from
`bootstrap` (0x252e8, `j cboot` at 0x253b0), so that call takes the nonzero path and stores nothing.
The flag-0 call is in `mlsetup`, an undefined symbol in `kernel.o` that `os.a` member `startup.o` defines: `start` (`kernel.o`
0x1990, linked 0x41b10) calls `mlsetup` at 0x1b80 (linked 0x41d00) just before `main`, and `mlsetup` calls `mlreset` at
`startup.o` 0x114 (linked 0x2a239c) with `move a0,zero` in the delay slot. Both arms of the test at linked 0x2a2388 reach that call. The linked
6.5.30 `unix` has no other call of `mlreset`. That the boot processor is the one that enters `start`, and the others `bootstrap`,
is **inferred** from what each goes on to call (`main` after `start`, `cboot` after `bootstrap`).

What is left in the register. No other store to `PI_CALIAS_SIZE` turned up in the linked kernel: its address constant (the
`.lit8` word read at `gp+2440`) is loaded only by `memory_iscalias` and `page_local_calias`, both reads, and the one place that builds the
node-indexed `0x28` and `0x200028` offsets is the `mlreset` loop. That is a search for immediate forms, so a store through a
computed address would not show (**inferred**). So IRIX leaves code 2 (8 KiB) in both interfaces of every node the boot
processor enumerated: established as the stored value and its call path, a **software expectation** as the register's content, since no hardware read
exists.

`protect_hub_calias` (0xe11c) on IP35 stores nothing (the Origin 2000 version clears the
protection of the two alias pages; [runtime-address-decode-changes.md](../../devices/hub/runtime-address-decode-changes.md) section 5).

## 2. What public sources say

- **Cached alias, both chips (software expectation, header text).** The Origin 2000 and the IP35 port's headers define CALIAS as a
  space of varying size that points to the first n bytes of memory *on the reader's node*. The Bedrock register header (Linux
  2.5.40 `hubpi.h`) says every node's alias size must be the same and that region-present does not affect alias accesses
  ([Bedrock PI](../../devices/bedrock_pi/README.md)).
- **Uncached alias, per-processor flip (software expectation for the Origin 2000, header text).** The Linux v2.6.12 `addrs.h` (an SGI header) defines
  UALIAS as a 256 MiB space at the start of the special space (the `0x9000000000000000` attribute-0 space) whose reads become
  uncached references to the reader's node memory, and says the bottom 128 KiB of it is **flipped depending on which processor
  accesses it, to give every processor unique uncached memory at low addresses**. The flip is bit 0x10000 (`UALIAS_FLIP_BIT`),
  applied to the address when the processor's slice is not 0; the flipped range is 0x20000 bytes. The kernel-directory map in `kldir.h`
  puts "Exception handlers (UALIAS copy)" at 0x10000 and a second cache-error frame at 0x10400, the same layout as the first
  processor's at 0x0 and 0x400 (so the page at 0x10000 is processor B's flipped view). The IP35 port's copy of the header keeps
  the flip macros under an Origin-2000-only condition and leaves them out for IP35, so Bedrock's flip is not stated in a public header.
- **Bedrock has the uncached alias (software expectation, header text).** The Linux 2.5.40 SN1 `hubmd.h` says the region bit-vector covers
  the Bedrock's boot, register and directory special spaces and leaves out UALIAS and the ECC-bank space, which the
  directory's own protection covers. The SN1 `sn1/addrs.h` comment on the cache-error area says that the alias holds the
  cache-error frame and related data at 0x400 to 0x1000, so it is the alias the cache-error handler uses.
- **Linux shares the cached alias between slots (software expectation).** Mainline `per_hub_init` in `ip27-init.c` copies the
  first 0x200 bytes of node 0's vectors into each other node's memory once per node, by one processor, and then sets that node's alias
  size to 8 KiB. Both processors of every Origin 2000 node then fetch their vectors through the cached alias; that slots A and B read
  the same memory there is **inferred** (Linux does not say the slots are not flipped). This is the only held evidence that the cached alias is not flipped, and it is for the Hub.
- **IA-64 SN1.** The Itanium-based SN1 port writes size 0 to `PI_CALIAS_SIZE` ([sn1-ia64/fake-prom.md](../../software/firmware/sn1-ia64/fake-prom.md)); it uses
  neither the cached alias nor the processor-dependent low memory.
- The patents held (Bedrock family) and the Origin 3000 system architecture document have no word on either alias.

## 3. Why the combination is the rule (inferred)

Suppose, as the Origin 2000 header says, that uncached low-address accesses are flipped per processor and the cached alias is not.

1. Cache-error code at `0xa0000100` is fetched and written through the uncached view, so slice `s` writes and fetches the same
   copy at node offset `0x100 ^ (s << 15)`. No slice term is needed in software. That is why only vector 0x100 has none.
2. A TLB refill and the general exception are fetched from kseg0, the cached alias: node offset 0x80 and 0x180 for every slice. IRIX
   writes them through the uncached view, which would send slice `s` to the wrong copy; XORing `s << 15` into the store address
   cancels the hardware's flip exactly, because both are exclusive-ORs of the same bits. Every slice therefore writes the
   one shared copy, and whichever slice of a node hooks first makes the vectors valid for all of them. An addition would not cancel
   for slice 3 (0x18080 plus 0x18000), so the hardware operation is an exclusive-OR, as the Origin 2000 header says.
3. The cache-error data at 0x400 to 0xfe0, reached in the uncached view, is per processor, as `ecc_printPending` expects.
4. The Origin 2000 routine does the same with the one slice bit (offset 0x10000): slice 1 writes `0xa0010080`, and the header's flip bit is 0x10000.
   The stride of 0x8000 on Bedrock is four slices in the same 128 KiB (0x20000) flipped range.

The alternative that the cached alias is flipped and the uncached store is not (software would then deliberately write
each slice's own cached copy) fits the Bedrock kernel too, but it contradicts the Origin 2000 header (the flip is an uncached
alias property), the Linux evidence that A and B share the cached alias, and the name "UALIAS copy" of the second page. It is not excluded for Bedrock by a Bedrock source.

One more consequence: the stores must reach the node's **own** memory. A node other than 0 that stored through the compatibility
segment to node 0 would leave its own offset 0 empty and its cached vector fetches would read zeros, so the uncached view of low
addresses is local to the reader. Which attribute the compatibility segment carries on the bus is not stated by the
R10000 manual ([decode-reset-and-kseg1.md](../decode-reset-and-kseg1.md)), so that it belongs to the uncached alias is **inferred** from this and from the flash being
reached through the same segment in the same special space.

## 4. PROM and reset state

- The IP35 PROM 6.210 reset path stores 1 to `0x9200000001000028` at 0x1fc009ac, right after its first TLB install, so every
  processor sets its own interface's size to 4 KiB before memory is configured. No other store of `PI_CALIAS_SIZE` was found in the image
  (the constants `0x28` and `0x200028` are built only for unrelated network registers at 0x1fc0ce88, 0x1fc0cf28, 0x1fc0f1a4 and 0x1fc16a44).
  **Established** for the store; the meaning "4 KiB" is the kernel's code table above.
- IRIX replaces it with 2 (8 KiB) on both interfaces of every node in `mlreset(0)`, called from `mlsetup` on the boot
  processor (section 1); the other slices run `mlreset(1)`, which does not touch `PI_CALIAS_SIZE`, so what the kernel leaves is 2 and not the PROM's 1.
  That the store precedes the other slices' `cboot` is **inferred** from `start` calling `mlsetup` before `main`. A published OpenBSD boot log shows size 2 on a Fuel read after firmware; the writer of that 2 is not in PROM 6.210's
  stores (the value could be from a different PROM, **unknown**).
- The PROM does not use the flipped region: its per-processor stack is a mapped address, `0xc00000001fde8000 + (slice << 15)`
  (0x1fc6ad08 to 0x1fc6ad10), four 32 KiB stacks ending at the top of its 2 MiB window; it takes the slice from the whole
  doubleword of `PI_CPU_NUM` (routine 0x1fc6b530). Its "switching stack into UALIAS" step (message at 0x1fc70a38, printed at 0x1fc6acd8)
  and the mapping it calls UALIAS (RAM at physical 0x01a00000 with attribute 0) need only the fixed uncached alias of the reader's
  node, not `PI_CALIAS_SIZE`: that resolves the open item in [IP27 node numbering](../../software/firmware/ip27/prom-node-numbering.md) that no alias
  register explains the PROM's node-0-numbered uncached RAM (**inferred**: the same fixed decode). The PROM contains no load or store through the
  compatibility segment ([decode-reset-and-kseg1.md](../decode-reset-and-kseg1.md)), so it never writes the vectors itself.
- Had `mlreset(0)` never run, the PROM's 1 (4 KiB) would stay, and the vector area would still fit: everything `_hook_exceptions`
  writes into the shared cached copy ends below 0x200, so the cached fetches at 0x000, 0x080 and 0x180 are inside 4 KiB, and so is the 0x100 cache-error
  vector (fetched uncached, not through the cached alias). Code 2 only adds the 0x1000 to 0x2000 range, whose use is not
  determined here (**inferred**).
- Reset value of `PI_CALIAS_SIZE`: **unknown**. The header says it is not cleared by a soft reset and gives no value; the chips
  register file records none for it.

## 5. Open items and the test that would settle them

- **Which uncached accesses are flipped, and whether the cached alias is** (unknown for Bedrock, inferred from the Origin 2000). Test
  on a real node, from a processor of slice 1 or higher, in a stand-alone program on a free word below 0x1000 that no firmware
  or IRIX is using: store a marker through the compatibility segment (`0xffffffffa0000000 + X`), then read node offset `X` and
  `X + 0x8000` through explicit node addresses (`0x9600000000000000 + (node << 33) + offset`, attribute 3), and read `X` back
  through kseg0 (`0xffffffff80000000 + X`). The rule above predicts the marker at `X + 0x8000` for slice 1 (`X + 0x10000` for slice 2) and
  the kseg0 read to see node offset `X`. If the cached alias were the flipped one, the marker lands at `X` and the kseg0 read sees `X + 0x8000`. Slice 1 of a TLB
  refill on a real machine fetches its vector from node offset 0x80 under the rule and from 0x8080 under the alternative.
- Whether the compatibility segment, xkphys attribute 0 and kuseg-under-ERL are all flipped (the same test through each).
- The size of the flipped range on Bedrock (0x20000 here by analogy; four 0x8000 strides fit in it) and whether bits other than 16:15 take part.
- DMA and I/O reads and writes to low offsets: whether the uncached alias applies to them and with which slice.
- The reset value of `PI_CALIAS_SIZE`, who stores 2 on a Fuel after the PROM, and the behaviour with size 0 (the IA-64 port): does the
  uncached flip stay on?
- Protection: the directory protects the alias pages of the Origin 2000 (`protect_hub_calias` clears two entries); Bedrock IRIX writes none, and
  whether another region's access to the alias pages is refused is unknown.
