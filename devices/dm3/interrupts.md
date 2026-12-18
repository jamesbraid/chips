# DM3 interrupts: sources, the error cause word, the status-ring flags

Status: **first full pass, not independently reviewed.** Grades and tags are defined in the [README](README.md). The
video interrupt service is an unnamed static routine of the kernel driver, reached from both video handlers; it was
read in the Octane2 build (K30) in address order and compared constant by constant with the Tezro and Onyx 350 build
(K35). Addresses are K30 `.text` offsets unless marked.

## 1. The path in one paragraph

The board writes a 0x80-byte entry into a 2 KiB ring in host memory ([dma.md](dma.md) section 5), sets bit 0 (VALID) of
the entry's second word, and raises one of two video interrupts, one per pipe. The handler is a thin wrapper that calls
one shared service routine for the interrupting pipe. The routine atomically clears VALID, copies the entry, decodes the
flag word bit by bit (completions, the field interrupt, errors, breakout-box link events), advances its tail modulo 16
and repeats until it meets an entry without VALID. No register is written to acknowledge the interrupt and no register is
read to learn the cause. The error interrupt is separate: its handler reads and clears the cause word. Software
expectation throughout.

## 2. Sources and the registers that route them

| Source | Handler | Pipe | Vector field in `xg_int_vectors` (`0x5c`) |
|---|---|---|---|
| video 0 ("xtdigvid gv 0") | `xtdigvid_gv_intr_0_handler` | pipe 1, the input pipe (`board + 0xa3b8`) | bits 7:0 |
| video 1 ("xtdigvid gv 1") | `xtdigvid_gv_intr_1_handler` | pipe 0, the output pipe (`board + 0x50`) | bits 16:9 |
| XG error ("xtdigvid XG err") | `xtdigvid_xg_intr_handler` | none | bits 25:18 |

All three are connected with `xtalk_intr_alloc` on the widget. The two video interrupts are given the kernel's video priority
level and are forced to the same CPU as the error interrupt (the driver asserts it). The driver also asserts that the three
interrupt objects have the same address and target, so one destination serves all three (the words at `0x34` and `0x3c`;
[placement.md](placement.md) section 5). The words stored at attach: control `0x24` = `(widget & 0xf) | (target << 22 & 0x3c00000) |
0x4200`, then interrupt destination lower and upper, the vectors `vector(gv0) | vector(gv1) << 9 | vector(error) << 18 |
0x20100`, then control `|= 0x20000`.

The board is **inferred** to raise an ordinary Crosstalk interrupt packet toward the destination with the vector of the source;
no register write deasserts it. Bits 17 and 8 of the vector word (the constant `0x20100`) are **inferred** to be per-source
enables. By position, bit 8 sits directly above video 0's eight-bit field and bit 17 directly above video 1's, so bit 8 is
inferred to belong to video 0 and bit 17 to video 1; no bit above the error field is set, and the error source is gated by control bit 17 instead. Which is which is
not shown by any access: **unknown** (a transaction capture would settle it).

**Control bit 17** (`xg_error_int_enable`) is cleared by the error handler first thing and is set only by `xtdigvid_init_xg`
(at attach and from the board-reset ioctl when that routine runs, i.e. not on SN12 hosts; README section 2) and cleared at detach. After
one error interrupt the error interrupt therefore stays masked until the board is reattached or, on an Origin 3000 compute node,
reset again (the media library resets once, at initialisation). That masked errors are lost rather than queued is **inferred**.

## 3. The error interrupt

Order (K30 `0x3d180`, 0xb68 bytes): print `XG error interrupt` unconditionally; read `xg_error_cause` (`0x6c`); clear control bit
17 (read-modify-write, `sync`); record `(cause << 32) | 1` by compare-and-swap from zero in both pipes' error words; when the cause
is non-zero **write the value read back to `0x6c`**, `sync`; print one message per set bit; for bits 12 and 13 print the address
read from `xg_mapram_err_addr` (`0x94`, `%05x`, 20 bits). That the write-back is write-one-to-clear is **inferred**: the
handler writes exactly the bits it read; the diagnostic writes 0 to the register in its map-RAM test.

The routine `xtdigvid_init_xg` calls just before enabling the interrupt reads `0x6c`, prints `XG ERR_STAT==0x%x after reset.`
when it is non-zero, stores 0 to `xg_req_timeout` (`0x2c`), reads `0x6c` again and writes it back. So **the cause word must
read 0 after a reset**, or the driver complains and continues.

## 4. The error cause bits

Software expectation (K30 `xtdigvid_xg_intr_handler`; the same shift sequence is in K27 and K35). The bit number of each
message is established by the code; the hardware meaning is the message text, **inferred**.

| Bit | Message | Bit | Message |
|---|---|---|---|
| 0 | Guava overlap | 16 | Guava bus parity |
| 1 | Guava PIO data response overflow | 17 | Xtalk request credit overflow |
| 2 | Guava PIO command response overflow | 18 | Xtalk request credit underflow |
| 3 | Guava valid-when-idle | 19 | Xtalk response credit overflow |
| 4 | Guava bad command | 20 | Xtalk response credit underflow |
| 5 | Guava bad interrupt | 21 | graphics cache-line credit overflow |
| 6 | Xtalk address | 22 | graphics cache-line credit underflow, and the same bit prints "graphics double-word credit underflow" |
| 7 | Xtalk bad command | 23 | graphics double-word credit overflow |
| 8 | Xtalk read request timeout | 24 | **never tested** (**inferred** to be double-word credit underflow, the intended message of the duplicated test) |
| 9 | Xtalk response | 25 | command FIFO overflow |
| 10 | Xtalk request | 26 | ODMA FIFO overflow |
| 11 | graphics FIFO overflow | 27 | IDMA response size |
| 12 | map RAM parity (address from `0x94`) | 28 | IDMA response invalid tag |
| 13 | map RAM invalid (address from `0x94`) | 29 | Guava write too few |
| 14 | Guava bus command parity | 30 | Xtalk write to full input FIFO |
| 15 | Guava bus data parity | 31 | no test seen |

"Guava" is the driver's name for the 100 MHz bus behind the XG. Thirty-one messages exist for thirty tested bits.

## 5. The status-ring flag word

The driver carries a 20-entry table (bit number, name) that its debug dump uses; bit numbers and names are read from it
(software expectation). What each does in the service routine is read from the code; what each means in hardware is **inferred**
from its name. "Pipe 0" is the output pipe (video 1), "pipe 1" the input pipe (video 0).

| Bit | Mask | Name | What the service routine does |
|---|---|---|---|
| 0 | `0x1` | VALID | entry present; the host clears it first |
| 1 | `0x2` | F | passed to the completion routine as `fbit`; compared with the field counter's parity ([dma.md](dma.md) section 6); video meaning **unknown** |
| 2 | `0x4` | INPUT_OFF | pipe 1 only: with IN_CHANGE means the input signal went away |
| 3 | `0x8` | TRS_ERROR | pipe 1 only: logged and ignored |
| 4 | `0x10` | OVERFLOW | pipe 0: a transfer error. Pipe 1: "hw seq lost", logged, no event |
| 5 | `0x20` | IN_CHANGE | pipe 1 only: input state changed |
| 6 | `0x40` | FIF | with F_INTR: the device's field parity, compared with the low bit of the field counter |
| 7 | `0x80` | F_INTR | field interrupt: counters, host timestamp, watchdog re-arm, timestamp event |
| 8 to 11 | `0x100` to `0x800` | DONE_0 to DONE_3 | slot completion |
| 12 to 15 | `0x1000` to `0x8000` | ABORTED_0 to ABORTED_3 | slot aborted: event 32, then completion |
| 16, 17 | `0x10000`, `0x20000` | CURRENT_VALID_0, _1 | **never tested** by the service routine |
| 18 | `0x40000` | CLINK_XMIT_DONE | breakout-box message acknowledge |
| 19 | `0x80000` | CLINK_RCV_DONE | breakout-box message received |

Bits 20 to 31 have no table entry and no test.

### 5.1 F_INTR

Order: sample the host clock into `pipe + 0xac8` and extend the ring word 0 to 64 bits (`word0 | prev & ~0xffffff`, or
`word0 | (prev + 0x1000000) & ~0xffffff` when word 0 is smaller than the low 24 bits of the previous value; a wrap of a 24-bit
counter); increment the field counter `pipe + 0xaa0`, saving the old value at `+0xac0`; if the pipe's `progressive` halfword
is 0, compare the counter's low bit with FIF and add one more (logging `Resyncing device MSC`) when they differ; if the DMA
control shadow has bit 16 set, post event `0x100` with the field counter and a UST: K30 converts `12 * E` with `ust_to_nano` plus the
board's host-UST offset; K35 converts `E` the same way without the multiplication, and on a node whose type is neither 0 nor 3
passes the stored word raw. For pipe 1 while a transfer
runs, the signal-loss watchdog is cancelled and re-armed first. **On a host whose node type is neither 0 nor 3 the service
samples the host clock after two type tests and stores it in the pipe record**; the link to the event is inferred ([video-paths.md](video-paths.md) section 8).

### 5.2 CLINK events

- **CLINK_RCV_DONE:** read twelve 32-bit words at `0x803884 + 8k` (`clink_rx_message`, `k` 0 to 11), keep the low 16 bits of
  each as a big-endian byte pair into a 24-byte buffer, store 1 to `clink_rx_release` (`0x8038f4`), `sync`, post event 512 with the
  buffer. A buffer whose byte 2 is `0xa7` only adds a trace record.
- **CLINK_XMIT_DONE:** store 0 to the board's "ack outstanding" halfword and signal the sender sleeping in the VBOB send ioctl.
  No window access. Which pipe's ring carries each flag is **unknown** ([vbob.md](vbob.md)).

## 6. Sync loss and the watchdog

On the **input pipe** (video 0) the driver reads only INPUT_OFF and IN_CHANGE. There is no sync flag for the output pipe.

| Condition | Driver action |
|---|---|
| IN_CHANGE and INPUT_OFF | log `hw signal lost`; while a transfer runs it also counts as a transfer error: cancel the watchdog, log, store error words by compare-and-swap, post event 32 |
| IN_CHANGE alone | log `hw signal gained`; nothing else |
| INPUT_OFF alone | while a transfer runs, log; nothing else |
| OVERFLOW | log `hw seq lost`; no event, no register write |
| TRS_ERROR | log and ignore |

On the **output pipe** the only error bit is OVERFLOW, a transfer error (the same compare-and-swap and event 32).

**Software watchdog.** Each F_INTR on pipe 1 while a transfer runs does `untimeout` and `fast_itimeout(xtdigvid_siglost_abort, pipe,
xtdigvid_siglost_timer, plhi)`, default 175 ticks (`mtune` variable `xtdigvid_siglost_timer`). If no field interrupt arrives
in time, `xtdigvid_siglost_abort` posts event 64, stores error word 3 by compare-and-swap, and rewrites the pipe's DMA control
register from the shadow without a bit change. The unit of the tick is **unknown**. Event 64 is named SYNC_LOST by its position
among the driver's name strings (**inferred**).

The genlock lock state and the breakout box's sync detector are not reported through the ring; they come by the CLINK
channel ([vbob.md](vbob.md)).

## 7. Events the service posts

Event codes the routine passes to `xtdigvid_post_event` (software expectation): 32 (TRANSFER_ERROR, BUFFERS_ABORTED), 64 (SYNC_LOST,
inferred), 256 (named in the driver's strings as TRANSFER_COMPLETE(ust/msc); the name is **inferred**), 512 (CLINK_DATA_RCVD), and
8 (transfer complete, posted by the completion routine). The code 128 (SYNC_GAINED by its name) is never posted by this routine
(no `li a1,128` in any of the three objects); its poster is **unknown**. The library masks events: it sets the pipe's mask to
`0x200` (CLINK data only) between transfers and `0xfffffeff` (everything but the field-interrupt event `0x100`) during a transfer.

## 8. Unknown

| Item | Route |
|---|---|
| Content of ring bytes 8 to 0x7f; whether word 0 bits 31:24 are 0 | a capture of the ring |
| Whether the interrupt packet needs any register acknowledge | a transaction capture |
| Meaning of F, FIF, CURRENT_VALID_0 and _1; which pipe's ring carries each CLINK flag | the GIF configuration; a capture |
| Event 256's name; event 128's poster | the library's event table |
| That the vector word's bits 17 and 8 are per-source enables, and that bit 8 is video 0's | a transaction capture |
| Whether the board raises the XG error interrupt for an invalid map-RAM entry and also DONE or ABORTED | a capture |
