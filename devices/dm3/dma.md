# DM3 DMA: map RAM, the two pipes, the status ring, start, stop and abort

Status: **first full pass, not independently reviewed.** Grades and tags are defined in the [README](README.md). Offsets
are byte offsets from the widget window base. The DMA start routine and the interrupt service are unnamed or huge
routines of the kernel driver; they were read as disassembly in the Octane2 build (K30) function by function, and the
Tezro and Onyx 350 build (K35) was compared constant by constant (README section 2): identical except the differences
stated below. Where an address is cited it is a K30 `.text` offset unless marked K35.

## 1. What the board does with host memory

- The board **masters** reads (output pipe: host memory to video) and writes (input pipe: video to host memory) to host
  memory, and it writes a **status ring** into host memory. The host never reads a board register to learn that a
  transfer progressed: it reads the ring ([interrupts.md](interrupts.md)). Established.
- The board does not use raw host addresses. It has its own flat 16 KiB-page address space, translated by the **map RAM**,
  which the driver fills with the host's DMA addresses. The driver writes no register that holds a buffer address or a
  descriptor; a slot is armed by a valid bit in the DMA control register and the buffer's offset comes from two start-address
  registers. Established.
- On IP35 hosts the host DMA address for a page is the physical address of the page, unchanged ([placement.md](placement.md)
  section 6). The widget the board's requests target is held in widget control bits 25:22 or implied; software cannot tell
  (**unknown**).

## 2. Map RAM

`map_ram` is an array of 32-bit words at `0x100000 + 4 * (board_dma_address >> 14)`: one entry per 16 KiB page. The driver
writes each entry with one big-endian 32-bit store followed by `sync`, no swapping (established, `xtdigvid_write_mapram`
and `xtdigvid_invalidate_mapram`, identical in all three builds).

| Entry | Bits | Value |
|---|---|---|
| valid | 29 | 1 |
| | 28 | 0 |
| | 27:2 | `v & 0x3ffffff`, where `v` is the system DMA address of the 16 KiB page shifted right 14 (so address bits 39:14) |
| | 31:30, 1:0 | 0 |
| invalid | whole word | `0x10000000 \| i`, where `i` counts down from `n - 1` to 0 over the run, so one invalid page is exactly `0x10000000` |

The routine asserts that `v` has no bit in 31:28. What the hardware reads from the entry beyond what is stored, which bit
pattern it treats as invalid, and the byte order it applies are **unknown**: no software reads an entry back.

**Size.** The attach and the board-reset ioctl (bit 0) invalidate **0x8000 entries** (32K entries, `xtdigvid_invalidate_mapram(board,
0x8000, 0)`). The configuration word (`xg_config`, `0x64`) carries a size code in bits 5:3 (the driver prints `code * 32` as
"mapram %dk") and a type in bits 7:6 (0 `32K x 36`, 1 `64K x 18`, 2 `128K x 9`, 3 invalid, the order from the diagnostic's string
table). The diagnostic decodes the size code as 0 = 256K entries, 1 = 32K, 2 = 64K (the only value it accepts), 3 = 96K, 4 = 128K, 6 = 192K, 5 and 7 invalid (established; the kernel's times 32 agrees except for code 0), so the code a real board presents is **unknown** ([questions.md](questions.md) B6). The driver never bounds its use by the code. A model that wants to be safe supplies
at least 0x9004000 >> 14 entries (below).

**Layout of the board's DMA address space** (established, `xtdigvid_dma`, `xtdigvid_init_gif`):

| Region | Board DMA address | Map-RAM entries |
|---|---|---|
| pipe 1 (input) slot `k` window | `k * 0x1000000`, 16 MiB each, 0 to `0x3ffffff` | `k * 1024` to `k * 1024 + 1023` |
| pipe 0 (output) slot `k` window | `0x4000000 + k * 0x1000000`, to `0x7ffffff` | `4096 + k * 1024` and up |
| pipe 0 status ring (one page, 2 KiB used) | `0x8000000` | entry at `0x108000` |
| pipe 1 status ring | `0x9000000` | entry at `0x109000` |
| guard pages around each ring | `0x7ffc000`, `0x8004000` (pipe 0); `0x8ffc000`, `0x9004000` (pipe 1) | invalidated |

There are four slots per pipe. A slot's mapping is limited to 1024 pages: the driver rejects a transfer over 16 MiB
(`too-large transfer size`, error 7) and asserts the page count is at most 1024. After mapping a buffer it invalidates the page
before it (at `board_address - 0x4000`, when the address is at least `0x4000`) and the page after it. For a full 1024-page
buffer in slot 0 of pipe 0 the "before" page is the last page of pipe 1 slot 3 (a **hazard**: whether callers fill a slot
completely is **unknown**). The driver counts pages as `(size + 16383) >> 14` and takes one list element per chunk, ignoring the
offset of the buffer inside its first page, so it is correct only for 16 KiB-aligned buffers (whether the media layer
guarantees that is **unknown**). The ring's bus address is dropped to 16 KiB granularity, so the ring page must be 16 KiB
aligned (the driver does not check).

The raster start addresses (`pipe_start_addr1`, `pipe_start_addr2`) are validated to be below `0x1000000`
(`start_addr1 out of range`): they are offsets inside the active slot's 16 MiB window; the window base is implicit in which
slot's valid bit is raised. **Inferred.**

## 3. Registers the DMA code stores

All stores are followed by `sync`; the DMA start routine reads no board register. Pipe 0 is the output pipe, pipe 1 the input.

| Register | Pipe 0 (out) | Pipe 1 (in) | Stored |
|---|---|---|---|
| DMA control (`pipe_dma_control`) | `0x800014` | `0x80003c` | `shadow \| bits`, below |
| per-pipe words | `0x80007c` (reset word), `0x800074` (ring pointer reset) | `0x80006c`, `0x800064` | 0 |
| video control | `0x80200c` (`hdoc_enable`) | `0x80180c` (`vif_enable`) | the second shadow, bit 0 set or cleared |
| map RAM | `0x100000 + 4 * (addr >> 14)` | same | section 2 |

(`0x800064` and `0x800074` belong to pipe 1 and pipe 0 respectively; `0x80006c` and `0x80007c` are cleared at the start of a
stream. Three sites in K30 (`xtdigvid_init_gif`, the CLINK-timeout path of the ioctl, and the DMA start) all select the lower
offset of each pair for pipe 1. K35 uses the same constants at those sites; the selection instruction itself was read in K30
only.)

### 3.1 The DMA control word

- Bits 3:0 are **per-slot valid bits**, bit 4 is the **abort bit**, bit 16 is the **interrupt enable**; the driver's shadow
  never holds bits 4:0 (an assertion tests it): the driver ORs them into the value it writes. A single-slot start writes
  `(1 << slot) | shadow | 0x10000`.
- The valid bits are **inferred** to be write-one-to-set latches: the "programming both valid bits" path writes two words in a
  row, each with one valid bit, and only a surviving first bit leaves both slots armed.
- Bit 16 is stored as `0x10000` at pipe reset (kept in `pipe + 0xa74`), written into the control word at the interrupt-enable
  step, and zeroed at the end. The abort store (`shadow | 0x10`) has bit 16 clear; ring posting after an abort must still
  arrive for the drain to finish, so either bit 16 does not gate ring posting or it is a set-only latch (**unknown**).
- Initial shadows (stored at GIF initialisation): `0xea040` pipe 0, `0xa040` pipe 1. Bits 12, 10 and 9 are set and cleared by
  the raster configuration with load-linked/store-conditional updates; their roles are **unknown**. The diagnostic's mask for
  pipe 0 is `0x1e7fe0` and for pipe 1 `0x7fe0`, so bits 4:0 and 16 are not storage the diagnostic can test.
- Reset value, readback and what writing 0 to a valid bit does are **unknown**.

## 4. Start, run and stop of one stream (`xtdigvid_dma`, one call per transfer)

The routine is the whole streaming loop of a pipe, not one DMA command. About 80% of its code is trace logging that touches
no board register.

**Bring-up.** (1) serialise callers on the pipe; (2) a missing FIFO argument returns 22; (3) UST re-initialisation
(`xtdigvid_init_ust`: store 0 to `ust_msc_counter`, sample the host UST) and a sanity check of the host/board offset (a
warning when `host_now - (E + board offset)` exceeds `0x28f5c` raw ticks); (4) create the buffer list, the media FIFO and its
callback; (5) normalise the four slot semaphores to "free"; (6) **PIPE_RESET**: store 0 to `0x80007c` (pipe 0) or `0x80006c`
(pipe 1), zero the driver's slot counters, post a software event; (7) **INTR_ENABLE**: control = `shadow | 0x10000`.

**Per buffer.** (1) wait for the next block from the FIFO; (2) take `slot = next_index & 3` and wait until that slot's previous
use has completed; (3) release the previous buffer of the slot and clear the pipe's error word; (4) pin the user buffer (error
7 above 16 MiB) and record length, direction (1 on pipe 0, 0 on pipe 1) and address; (5) build the page list from the user
address in 16 KiB chunks; (6) **input pipe, first buffer only:** set bit 0 of the video-control shadow, store it to
`vif_enable`, and arm a **200-tick abort timer** (`xtdigvid_dma_abort`); the output pipe has no timer; (7) write the map-RAM
entries and the two guard entries; (8) **start:** if (`progressive` or `interleaved`) and not `ffmode`, one write
`control = (1 << slot) | shadow | 0x10000`; otherwise (replicate-a-field mode) hold the first slot pending and, when the next
arrives, write one control word for each, `(1 << this) | ...` then `(1 << pending) | ...`; then `next_index = (next_index + 1) & 3`;
(9) **output pipe, first buffer only:** after the valid bit, set bit 0 of the video-control shadow and store it to
`hdoc_enable`. So the input pipe enables video before DMA is armed and the output arms DMA before enabling video (reason
**unknown**; presumably to fill the output FIFO first). The loop ends when the media FIFO flags its last block.

**Stop.** (1) drain: wait on every slot semaphore, retrying an interrupted wait every 200000 microseconds; unpin buffers;
(2) read and clear the error word: bit 0 set returns errno 5; a word equal to 3 sets a "signal lost" flag; (3) **self-abort when
leaving with an errno and no board-reported cause** (store `shadow | 0x10` to the control register): **the
store sits in `xtdigvid_dma_abort` in all three builds; the second copy inside `xtdigvid_dma` itself is in K27 (`ori` at 0x22348, `sw` at 0x2234c) and K35 (`lw` at 0x21dd4, `ori` at 0x21de0, `sw` at 0x21de4) only, and the Octane2 build K30 has no such second site (the cleanup branches on past it)**. Each is the same read-modify-write; in K35 `xtdigvid_dma_abort` has `lw` at 0x14b48, `ori` at 0x14b50, `sw` at 0x14b54 (README section 2); (4) clear bit 0 of the video-control shadow and store it (input: when no error bit was seen or a signal
loss was; output: only when no error bit was seen); (5) interrupts off: `pipe + 0xa74 = 0`, control = bare shadow, post
a software event; (6) release resources, return the errno.

**Bound.** At most `XTHD_VIDEO_DMA_DEPTH + 1` = 5 buffers outstanding per pipe (the counter is asserted below 6).

## 5. The status ring

- **Location and size.** One ring per pipe in host memory, allocated by the driver: **16 entries of 0x80 bytes, 2048 bytes**,
  at board DMA address `0x8000000` (pipe 0) or `0x9000000` (pipe 1) through the map-RAM entry of section 2. The driver writes
  no register that carries the address: the two addresses are **inferred** to be built into the board.
- **Reset.** The driver zeroes the ring and its own tail index at GIF initialisation and when a CLINK send times out, and
  stores 0 to the ring-pointer register (`0x800074` pipe 0, `0x800064` pipe 1). The register is **inferred** to reset the board's
  write index so the next entry lands in entry 0.
- **Entry.** Word 0 (offset 0): 32-bit; bits 23:0 are the board's 24-bit counter (the driver extends it to 64 bits, which works
  only if bits 31:24 read 0, **inferred**). Word 1 (offset 4): the flag word, bit 0 VALID; the flags are in
  [interrupts.md](interrupts.md) section 5. Offsets 0x08 to 0x7f are copied and never read by any shipped software
  (**unknown**; "no software dependency" is a valid end state).
- **Protocol.** The board writes an entry, sets VALID last (**inferred**), raises the pipe's video interrupt. The host clears VALID with an
  atomic and-with-`-2` on word 1 of the entry at its tail, copies the entry to a host mirror, decodes it, advances the tail
  modulo 16 and repeats until it meets an entry without VALID. No register is written to acknowledge the interrupt. The board's
  write index is not visible; the wrap, and what happens when the next entry still has VALID set, are **unknown**. VALID is
  cleared before the entry is copied, so a board that writes immediately can race (whether the board waits is **unknown**).
- **Ordering inside an entry** (established): clear VALID; copy; for up to four slots take `slot = completion
  counter (pipe + 0x838)`, stop if neither DONE_slot nor ABORTED_slot is set, otherwise advance the counter and run the
  completion routine (posting event 32 for an abort); then F_INTR processing; then error bits; then the CLINK flags; then the
  tail.

## 6. Completion and the stamps it carries

The completion routine stores `(status & 4) | 2` in the slot status and releases the slot semaphore; slot status is 0 free,
1 armed, 2 completed (**inferred** names). It also copies the stamps. Inputs: `F`, the entry's F flag (bit 1); `par = c & 1`
where `c` is the field counter; `fresh`, true when less than 1 ms (1,000,000 ns) of host time has passed since the last
field interrupt was processed; the mode halfwords `progressive`, `ffmode`, `interleaved` from the raster block. With `p` the
previous field counter, `E` the extended ring word 0 and `E_p` its previous value, the pair assigned to the buffer is
(established; K30 addresses in the last column). On K35 node types other than 0 and 3, `E` and `E_p` are instead host clock
samples in nanoseconds, used unscaled ([video-paths.md](video-paths.md) section 8):

| Mode | Condition | MSC | UST source | K30 |
|---|---|---|---|---|
| progressive | not fresh | `c` | `E` | 0x330f0 |
| progressive | fresh | `p` | `E_p` | 0x316c4 |
| interlaced, `ffmode` 0, `interleaved` set | `F != par` | `p` | `E_p` | 0x33f30 |
| same | `F == par`, not fresh | `c` | `E` | 0x340a4 |
| same | `F == par`, fresh | `p - 1` | `2 E_p - E` | 0x33c30 |
| interlaced, `ffmode` 0, `interleaved` 0 (single-field) | `F == par` | `c` | `E` | 0x340c8 |
| same | `F != par`, not fresh | `c + 1` | `2 E - E_p` | 0x34560 |
| same | `F != par`, fresh | `p` | `E_p` | 0x343e8 |
| interlaced, `ffmode` set | `F != par` | `c` | `E` | 0x33a5c |
| same | `F == par`, not fresh | `p` | `E_p` | 0x33a70 |
| same | `F == par`, fresh | `p - 1` | `2 E_p - E` | 0x335ac |

On the Octane2 build the UST source is then multiplied by 12 and converted with `ust_to_nano` plus the board's host-UST
offset; **the Tezro, Onyx 350 and Origin 3000 build does no multiplication** ([video-paths.md](video-paths.md) section 8). The DONE
loop runs before the F_INTR step of the same entry, so a DONE that arrives with its F_INTR is stamped with the previous field
interrupt's state, and two slots completed in one service pass get identical stamps.

The `fresh` comparisons on K35 are at 0x314ec, 0x335b8, 0x33adc and 0x34290. The rule assumes that field interrupts
arrive a field period apart. If two are served less than 1 ms apart, a completion in the second with `F == par` takes the
`p - 1` pair: the MSC sequence repeats a value and then skips, and the library reports a lost sequence although no field
was lost (**inferred** from the table above and the check in [video-paths.md](video-paths.md) section 9). A real board
cannot raise fields that close; only interrupt latency of nearly a whole field could make the driver see them so.

### What the board has to deliver per field

This is what the DM3's software needs, not an observation of the board. K30 (sha256
`952c3d9ecca0864360619236b807e38c58f5025a90e85745b956ee7a275d772b`) addresses are `.text` offsets; L is the release
`libdigvid.so`.

| Rule | Grade | Where |
|---|---|---|
| One entry with F_INTR (bit 7) for each field of an interlaced pipe: the driver adds 1 to its field counter per such entry, and the library expects 2 per interleaved frame | established | K30 0x350f0 to 0x35100; L 0x40ca20 |
| FIF (bit 6) alternates: after the increment the driver compares it with the counter's low bit and adds 1 more on a difference | established | K30 0x3a0a4 to 0x3a0d4 |
| FIF on the first field entry of a stream. The counter starts at 100 or 101 ([video-paths.md](video-paths.md) section 8), so FIF = 1 or 0 respectively avoids the one extra increment. Which the board sends, and what a pipe reset does to it, are not settled | unknown | K30 0x3a0a4; a capture of the ring |
| Word 0 of the F_INTR entry is the 24-bit counter the driver turns into UST | established | K30 0x38368 to 0x383b4 |
| Word 0 holds the time of that field, read from the driver's use of it | inferred | K30 0x38368 to 0x383b4 |
| Field entries are one field period apart. The driver measures no period; this follows from the video timing and the confidence test's UST limit | inferred | [dm2/ust-msc.md](../dm2/ust-msc.md) section 4 |
| VALID (bit 0) is written after the rest of the entry: the host takes VALID as "entry complete" | inferred | K30 0x34e78, 0x361c8 |
| DONE_n (bits 8 to 11) in arming order. The driver tests only the slot at its completion counter (pipe + 0x838), which starts at 0 with the arming counter and advances modulo 4; a DONE for a later slot is not looked at | established | K30 0x36ec0, tests 0x371bc to 0x371e4, advance 0x371fc to 0x3720c; reset 0x16c28; arming 0x25af0 |
| DONE_n on the last field of the frame the slot holds. No code tests which field carries it; one slot holds one interleaved frame | inferred | [dm2/ust-msc.md](../dm2/ust-msc.md) section 1 |

A frame for which no slot is armed still advances the counter, so the next buffer's MSC jumps by more than the step and
the library reports it (**inferred** from the rows above).

### What the F flag means

**Established:** bit 1 of the entry that carries the DONE is passed to the completion routine as a boolean `F` (K30
0x36b0c to 0x36b20, call 0x36e88) and compared there with `par`, the low bit of the field counter (K30 0x3358c, 0x33a9c,
0x340c0). The DONE is handled before the same entry's F_INTR, so `par` is the parity of the last earlier field entry, in
FIF's sense.

**Inferred:** `F` is a field parity in FIF's sense. In every interleaved and single-field row of the table above the
chosen MSC has parity `F`, extrapolating by one field where needed, so `F` names the field whose stamp the buffer gets.
The frame-forcing rows choose the other parity.

**Unknown:** which parity the board writes for an interleaved frame. "`F` equals the previous field entry's FIF" makes
the completion take the newest stamp (`c`, `E`) when not `fresh`; the other value takes the one before it (`p`, `E_p`).
The MSC steps by 2 with either value held constant, so no shipped check requires either. A ring capture would settle it.

## 7. Errors and abort

| Condition | Result |
|---|---|
| missing FIFO argument | message, errno 22 |
| transfer over 16 MiB | `too-large transfer size`, errno 7 |
| allocation or mapping failures | errno 5, 12 or 22 per site |
| board error word bit 0 at the end | errno 5 |
| error word equal to 3 | "signal lost": no self-abort; on the input pipe the video-off store is kept |
| leaving with an errno and no board cause | self-abort store: the IP27 and IP35 builds only; the Octane2 build has none here (the abort routine's store is in all three) |

The error word (`pipe + 0xa00`) is written only by compare-and-swap from zero, so the first cause wins: the signal-loss
watchdog stores 3, the error-bit decoder stores a value derived from the status. The routine cannot tell hardware causes
apart.

**Abort write.** `shadow | 0x10` to the pipe's control register (`xtdigvid_dma_abort`; K27 and K35 repeat the read-modify-write inside `xtdigvid_dma` (K35: `lw a5,2568(s8)` at 0x21dd4, `ori a5,a5,0x10` at 0x21de0, `sw` at 0x21de4; K27: `ori` at 0x22348, `sw` at 0x2234c), K30 does not; it is not a bare `0x10` store).
After it the driver expects the board to post **ABORTED_n** for each armed, incomplete slot in arming order instead of DONE_n
(the end of the routine drains every slot with no timeout and only DONE_n and ABORTED_n release a slot): **inferred**. Whether
the board posts one entry per armed slot or only per started slot, and whether an already-posted DONE is replaced, are
**unknown**.

**Abort store in `xtdigvid_deinit_board`.** The IP35 build stores the abort bit alone, `0x10` (not `shadow | 0x10`), to each pipe's
control register at 0x2388, then stores 0 to the same register at 0x23a4 in the same pipe loop. The pipe-0 register is window
`0x800014` and the pipe-1 register `0x80003c`, chosen by a `movn` on the pipe index. Established (K35, read at 0x2350 to
0x23a4); what the board does with the bit is unknown, as for the other abort stores.

**Access to an invalid map-RAM entry.** The only reporter is XG error cause bit 13 with the entry address in `0x94`; whether the
board also sets DONE or ABORTED for the slot is **unknown**. The error handler masks the error interrupt, records the cause in
both pipes' error words and posts no event; the application learns after the fact from the ioctl's errno 5.

## 8. Differences from the Octane2 build

The self-abort block inside `xtdigvid_dma` (section 4, step 3) is in the IP27 and IP35 builds but **not** in the Octane2 build; the abort routine's own store is in all three. This is read from all three shipped objects. The stamps differ by the missing multiplication of section 6. The board's UST register
(`ust_msc_counter`) is zeroed at every transfer start in all builds.

## 9. Unknown

| Item | Route |
|---|---|
| Control register reset value, readback, latch behaviour | a capture of the control word on a running board |
| Map-RAM entry bits 1:0 and 31:30, the invalid pattern, byte order, true size | a capture; the XG specification |
| The ring write index: wrap, overrun, how many entries per field and per slot, bytes 8 to 0x7f of an entry | a capture of ring memory |
| Whether the ring addresses are built into the board | the GIF configuration |
| What the start-address and raster registers select in the FPGA | the GIF configuration |
| Whether board DMA requests target the widget in control bits 25:22 | a transaction capture |
| 16 KiB alignment guarantee and whether a full 1024-page slot is used | the media module's allocation code |
| The tick unit of the 200-tick abort timer and the 175-tick signal-loss timer | the host kernel's timer clock |
