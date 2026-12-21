# R3000 Indigo (IP12): cache refill width and partial-word stores

What the PROM and the IRIX 5.3 kernel say about how many words the R3000 board's caches fetch on a miss, and whether any software depends on what a partial-word store does to the cache. The sizes, the
isolate and swap sequences and the cleaning loops are on [the IP12 page](README.md#caches-and-statusisc-swc); this page adds the refill width and the partial-store question.

Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. Tag **[binary]**: the three R3000-board PROMs (Rev C 070-8088-003 addresses unless named), the IRIX 5.3 IP12
`kernel.o`, its shipped header `IP12.h`, and the field diagnostic `hw_field.ide` ([sources](../../references/ip12-binaries.md)). The R3000 and R3010 manuals are not held. Nothing was measured on a board. No IRIX source was read.

## The refill width is a PIC1 strap the PROM decodes

The PROM prints the cache configuration at start-up and in its `hinv` listing from the PIC1 system mode register `0x1fa00004` ([PIC1](../../devices/pic1/README.md), the header's `SYS_MODE`, "reset configuration").
It reads the low byte once (`0xbfc15a20`) and decodes it (`0xbfc15a88` to `0xbfc15b30`). **Established [binary]** for the decode; the same code and strings are in Rev D (`0xbfc164e0`) and 070-8086-002 (`0xbfc15b30`):

| Field of `mode` | Decode | Printed as |
|---|---|---|
| bits 3:2 | the instruction refill size is `4 << ((~mode & 0xc) >> 2)` words: field 0 means 32 words, 1 means 16, 2 means 8 and 3 means 4 | `Instruction refill size: %d words` |
| bits 1:0 | the data refill size is `4 << (~mode & 3)` words, with the same four values | `Data refill size: %d words` |
| bit 4 | set: `Instruction streaming: Enabled` | |
| bit 6 | set: `Partial word stores: Enabled` | the header's `MODE_STP`, "store partial enabled" |

The fields are active low in the decode. The data cache size line above them comes from the sizing routine, not from `mode`. The register is read-only and software never writes it; its value is the board's strap, so the PROM discloses the
width the board is set to, in words, and the kernel does not.

The diagnostic repeats the decode (`0x800a53d0` to `0x800a541c`, with the same strings in its data) and its "Random cache refill test" uses the data value: it keeps it in a frame slot that also feeds the printed line and
masks its test addresses with its negation (`0x800a54f4`, `0x800a54f8`). A model whose cache is plain RAM passes that test. **Established [binary]** for the use; what the test would catch on a faulty board is a software
expectation.

**What a real board reports.** A 2004 Usenet post records quoting the Rev C PROM's `hinv -v` output with `refill size 8 words` (the message-id is on [the IP12 page](README.md#prom)). That post
was not re-read for this page (the mail archive was unreachable), so the value is **inferred** here from a secondhand note. It would mean `mode & 3` = 2 for the data field. The shipped header's `IP12_CACHELINE_SZ` is 32 bytes, 8
words, "for kmem_alloc with CACHEALIGN ... r3k systems with multiple word cache lines and without cache coherency hardware": the kernel's own belief, which agrees with 8 words (**software expectation**; it is an
alignment constant, not a hardware readout).

**What the emulator printed.** The IRIX run of 2026-11-29 in the emulator printed `Instruction refill size: 32 words` and `Data refill size: 32 words`, which is what `mode` reading 0 gives (`4 << 3`). So the model's `mode`
register is zero, which disagrees with the 8 words above if that note is right.

## What the kernel does with the width

- It never reads `mode`: no load of `0x1fa00004` appears in `kernel.o` (a constant-tracking scan, [PIC1 reset values](../../devices/pic1/reset-values.md)).
- Its cache routines make no assumption about the refill width: `clean_dcache`, `clean_icache`, `flush_cache`, `config_cache` and `size_cache` (`kernel.o 0x10` to `0x4a0`) store zero words in 32-byte steps with eight word stores
  per pass, which covers every word whatever the line, and the PROM's equivalents (`0xbfc0f190` to `0xbfc0f520`) do the same. **Established [binary]**.
- The one place the 32-byte line matters is DMA buffer alignment through `IP12_CACHELINE_SZ`. A model with 4-word lines or no lines breaks nothing there; a model that fetches more than 8 words would be unobserved.

## Does software depend on partial-store miss behaviour?

The `Store partial` strap says the board accepts sub-word stores on the CPU bus as such. What the R3000 does to its cache array on a byte or halfword store that misses is architectural and not read from a manual here.

- **Cache control code.** The sizing, cleaning and swap routines in the kernel and the PROM, and the PROM's cache self-test (`0xbfc03f70` to `0xbfc04100`), contain no `sb`, `sh`, `swl`, `swr`, `lb`, `lh`, `lwl` or `lwr`:
  they use whole-word accesses only, including while `Status.IsC` and `SwC` are set. So nothing in them depends on how a partial-word store behaves against the array. **Established [binary]**; the scan covers
  those address ranges only.
- **Everything else.** Ordinary kernel and PROM code does byte and halfword stores to cached memory and expects the usual result: the written bytes merged into memory and a later load seeing them. That is the architectural
  result and the only dependence found. Whether a miss invalidates the line, allocates it or bypasses it is invisible to that code unless a DMA or another bus master reads memory in between; the kernel does
  not flush on partial stores (`dcache_wb` is empty in the header, `dcache_wbinval` is an invalidate). **Inferred**: no discriminating case was found; the whole kernel was not read for sub-word stores that precede a DMA.
- **The strap bit itself.** Only the PROM and the diagnostic read it, and only to print.

## What a model needs

- Make `mode` an option: data field 2 (8 words) and, unless a capture says otherwise, the same for the instruction field (bits 3:2 = 2), streaming and store-partial bits as strapped.
  qtest: read `0x1fa00004` and check the PROM's printed refill lines.
- No behaviour for partial-store misses is needed to pass the PROM's cache test, the sizing probe or the diagnostic's refill test.

## Still unknown, and what would settle it

- The refill widths of a real board. Route: re-read the Usenet post named above when the mail archive is reachable, or any other `hinv -v` capture of an R3000 Indigo.
- Which `mode` bit patterns mean which width beyond the decode (the values the straps actually take, and what the instruction field holds on a shipped board). Route: the same captures.
- What the R3000 does on a partial-word store miss and whether the board's `Store partial` strap changes it. Route: the R3000 and PIC1 documents, neither held.
- Whether kernel code before a DMA depends on it. Route: a full-kernel read for sub-word stores before `dcache_inval` calls.
