# Readings: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`

One entry per routine, filed here from the reading batches by binary.

Records the transfer routines share, inferred from how the routines below index them (the field names are ours; offsets are bytes):

- The path record is the first argument of most `mvptransfer_*` routines, one per video path. Channel number +1132, state byte +1127, type byte +1192 (0 output, 1 video input, 2 GBE capture), the two DMS fifo handles +1400 (events and captured buffers) and +1404 (buffers queued for playback), the enabled-event word +1156 and the pending-event word +1164, the error counter +1536 and its limit +1540, the control block +2984 to +3103 (mode +2985, field select +2986), and the descriptor blocks: 64 bytes each, 16 of them from the start of the record.
- A transfer record is one of 16 slots of 568 bytes starting at path +3104; the slot of a counter is `counter & 15`. Its fields include the state byte +169 (1 queued control message, 2 buffer prepared, 3 DMA started, 4 timestamped, 5 controls applied, 6 free), the descriptor block number +170, the kind word +180 (2 data buffer, 10 control message), the block handle +192 and the timestamps +152 and +160.
- Six unsigned counters in the path record walk the ring: +1504 prepared (`mvptransfer_getbuffs`), +1516 started (`mvptransfer_nextnda`), +1508 and +1512 the two control stages (`mvptransfer_nextiep`, `mvptransfer_nextcep`), +1520 timestamped (`mvptransfer_nextust`) and +1524 retired (`mvptransfer_bufferdone`).
- The controller record found through `mvpcontroller_table` holds the register block pointers and the shadow words, described in [the driver chapter](../../mace_video_out/mace-video.md#driver-access).

An entry with a role paragraph cites the addresses it rests on; the instruction-by-instruction listing is not repeated and can be regenerated from the object's disassembly with relocations.

- `gbe_too_late` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x0
  **Inferred.** Reads the GBE video timing counter word at physical 0x16010000 (`VT_0` in [the GBE page](../../gbe/README.md)) at 0x4, takes its y field (bits 23:12, shift and mask at 0x8 and 0xc) and returns 1 when it is below 1024, else 0. The `bltz` at 0x10 can never branch because the value was masked to 12 bits. Its only caller is `mvptransfer_start_dma` (call at 0x808), after it has armed a GBE capture path. The symbol table does not carry the name; the debug name table does. A capture trace of the y counter against the start of an active field would show what the threshold of 1024 corresponds to.

- `mvptransfer_too_many_errors` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x34
  **Inferred.** Counts one more error against a path: adds 1 to the path's error counter at +1536 (0x54) and to the word at +40 of the 48-byte per-channel record in `mvptransfer_stats` (channel from path +1132, 0x64). Returns 0 when the limit word at +1540 is zero (no limit, 0x6c) or the counter is still below it (0x7c). When the counter reaches the limit it sets bit 0x1000 of the path flag word at +1164 (the store at 0xa4 sits in the call's delay slot, so it lands before the call), calls `mvptransfer_stop` (0xa0) and returns 1.

- `mvptransfer_datacount` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xb4
  **Inferred.** Returns the sum of the word at +188 over the transfer records numbered from its second argument up to, not including, its third, wrapping each number into the 16 slots (a negative number wraps too). Only a record whose +180 word is 2 (a data buffer) and whose +192 word (the block handle) is nonzero is counted (0x11c and 0x128). Called twice by `mvptransfer_get_frontier_msc`.

- `mvptransfer_update_path_controls` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x15c
  **Inferred.** Copies 120 bytes from +336 of a transfer record into the path record at +2984 with `bcopy` (0x178) and returns 0. The copy is the control block that `mvpreg_syncpath_controls` later writes to the video registers; its fields at path +2985, +2986, +2993, +3042, +3044, +3045 and +3080 are read by routines in this file. Called by `mvptransfer_nextiep` for a queued control record.

- `mvptransfer_send_changed` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x190
  **Inferred.** Turns a transfer record into a "controls changed" message and queues it for the application. It sets the message words in the record (+180 = 10, +184 = 1024, +188 = 0, +192 = 0, +216 = 28), copies the two timestamp doublewords at path +1448 and +1456 into +200 and +208 (halving the second when the byte at path +1149 is nonzero, 0x1f8-0x200), rotates the four words at +316 to +328, sets +304 = 1 and the halfword at +312 = 20, and returns the result of `dms_fifo_enq` on the fifo handle at path +1400 (0x23c). Called by `mvptransfer_nextcep` for each control record it retires.

- `mvptransfer_nextiep` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x250
  **Inferred.** First stage of control-record handling. It does nothing (returns 0) unless its mode argument is 2 or equals the byte at path +2986. It then walks the transfer records from the cursor at path +1508 to the head at +1516, or only up to the record named by its third argument. A control record (+180 = 10) in state 1 (byte +169) has its 120-byte control block copied into the path by `mvptransfer_update_path_controls` and moves to state 5; a data record (+180 = 2) and any other kind are skipped. If any control block was taken it calls `mvpreg_syncpath_controls` with the path and mode (0x310) and returns that result, otherwise 0. Called from `mvptransfer_start_dma` and `mvptransfer_interrupt`.

- `mvptransfer_nextcep` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x3b8
  **Inferred.** Second stage of control-record handling, trailing `mvptransfer_nextiep`: it walks from the cursor at path +1512 up to the cursor at +1508 (or up to the record named by its third argument) under the same mode test. A control record in state 5 is announced with `mvptransfer_send_changed` and moves to state 6; data records are skipped. When any record was announced and the mode is not 2 it calls `mvpreg_syncpath_controls` (0x488) and returns its result, otherwise 0.

- `mvptransfer_start_dma` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x524
  **Inferred.** Starts the DMA for one prepared transfer record on its path; the register effects are listed in [the driver chapter](../../mace_video_out/mace-video.md#driver-access). Unless the mode argument is 3 it first runs `mvptransfer_nextiep` and, on an error result, stops the path with the 0x1000 flag set and returns that result. It derives the record's field offset (+136) from +140 or the path word at +1500, and returns 71 when the descriptor flag byte at path +1139 or +1140 is 0xff (0x5cc) or the offset is not a multiple of 8 (0x5f4). It forms the descriptor address from the physical address of the 64-byte block at path + 64 times record byte +170 (0x67c) ORed with the flag byte. For a video channel it writes the field-offset register only when it differs from the shadow and then the next-descriptor register, both under `splhi`. For a GBE capture path (path +1192 = 2) it writes `VC_3` and sets the `VC_2` enable bit instead, copying five words into `VC_4` to `VC_8` first when the data word `mvptransfer_stuff_dmadescs` is nonzero, then calls `gbe_too_late` and returns 41 when it is nonzero and either the data word at +32 is nonzero or `mvptransfer_too_many_errors` trips. A record in state 2 moves to state 3 (0x860); unless the mode is 3 it ends by running `mvptransfer_nextcep`.

- `mvptransfer_stop_dma` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x87c
  **Inferred.** Stops the DMA of a path, under `splhi` (0x890). When the path state byte at +1127 is 3 or more it sets it to 3 for the duration and to 2 on exit (0x8b8, 0x900). For a video channel it clears the low nine bits of the channel's shadow control word and writes it to the channel register (0x8e8 to 0x8f0); for a GBE capture path (+1192 = 2) it instead zeroes the four controller record words at +792 to +804 and `VC_0` to `VC_3` (0x91c to 0x93c). Returns 0. Register detail: [the driver chapter](../../mace_video_out/mace-video.md#control-status-and-next-descriptor-registers).

- `mvptransfer_alloc_next_read` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x940
  **Inferred.** Gives a transfer record a fresh buffer on a path that captures. Returns 71 when the record already has a block (+192 nonzero, 0x948) and 28 when the path has no pool (+1420 zero, 0x968) or the pool is empty (the `dms_block_alloc` result 28, 0x988). On success it stores the block handle at +192, sets +172 = 1 (driver allocated) and +180 = 2 (data buffer), and returns 0. Called by `mvptransfer_getbuffs` when `mvptransfer_get_next_write` reports 16.

- `mvptransfer_get_next_write` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x9c4
  **Inferred.** Fetches the next buffer or control message the application queued on a path. Returns 71 when the record already holds a block. Otherwise it dequeues from the fifo at path +1404 into the record (`dms_fifo_deq`, 0xa0c). On success it returns 0 for a data buffer (+180 = 2), the marker 0xc011eeee for a control message (+180 = 10), and 35 after printing "unknown dmbuf type" for any other kind (0xa7c). When the fifo is empty (result 16) it asks `dms_get_nfilled` and returns 28 on a path of type 0 or 16 on another type, clearing the record's block word in the latter case. Any other dequeue error is passed back. Called by `mvptransfer_getbuffs`.

- `mvptransfer_getbuffs` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xaa0
  **Inferred.** Prepares transfer records ahead of the DMA. It returns at once when the path state byte at +1127 is 2 or 3 (the value returned on that path is the stack word at sp+0, which this routine has not written). Otherwise it takes the slot at the cursor path +1504 and returns 71 unless its state byte is 6 (free). It fills the record from `mvptransfer_get_next_write` and, on 16, from `mvptransfer_alloc_next_read`; 28 and other errors are returned. A control message (marker 0xc011eeee) is queued as state 1 and the cursor advances. A data buffer is clipped to the block size from `dms_block_info`, converted to a count of 64 KB tiles (+128, at most the byte at path +1144, 0xbf8 to 0xc0c), and its tile list is fetched with `dms_block_get_tile_list`. Each tile word is stored as a 16-bit entry (bits 19:4) into the 64-byte descriptor block at path + 64 times the slot number (0xc6c to 0xccc); a word with bits 3:0 nonzero or bits 19:0 all zero returns 14. The unused entries are zeroed, the block is written back with `__dcache_wb` (0xd50), the record becomes state 2 and the routine returns 0 after one data buffer.

- `mvptransfer_nextnda` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xd80
  **Inferred.** Hands the DMA code the next prepared data record. It counts the prepared data records (+180 = 2, block handle nonzero) between the head at path +1516 and the fill cursor at +1504 and, while that count does not exceed its argument, calls `mvptransfer_getbuffs` for more. A `getbuffs` error bumps the path's failure counter at +1176 and stores the code at +1544, except for 28; the code 12 replaces it when the counter exceeds the global `mvptransfer_cumbuff_errorcount` (0xe60 to 0xe74). Success resets the counter, then it walks the head forward over control records and returns a pointer to the first data record, requiring its state byte to be 2 (else it stores 71 at +1544 and returns 0). Returns 0 when none is ready. Called by the interrupt paths and `mvptransfer_startup`.

- `mvptransfer_nextust` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xf54
  **Inferred.** Stamps the oldest started data record. It walks the cursor at path +1520 up to the head at +1516, skipping control records. At a data record it requires state 3 unless its third argument is nonzero (else returns 71, 0x1014 to 0x1020), copies the 16 bytes at its second argument, when non-null, into the record at +152 and +160, sets state 4, stores the path byte at +1142 into +188 and advances the cursor. Returns 0 when there is nothing to stamp.

- `mvptransfer_send_events` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x103c
  **Inferred.** Sends event messages to the application. The events sent are the bits of its second argument that are also set in the enable word at path +1156. It fills the message area at path +1576 (type word 10, +1592 = 0, +1616 = 28, the stamps from path +1448 and +1456, halved when path +1149 is nonzero), and for each selected bit stores the bit at +1584 and queues the message with `dms_fifo_enq` on the fifo at path +1400 (0x10f4). Bit 0x200 additionally fills in a frame-count message from its third argument and path +1460 (0x10c8 to 0x10e0).

- `mvptransfer_post_event` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x1150
  **Inferred.** Completes a transfer record for the application. With a nonzero third argument and event bit 0x200 enabled at path +1156 it compares the record's second timestamp (+160) with the one at path +1488 and path byte +1143, sends bit 0x200 through `mvptransfer_send_events` when the gap is positive and clears that bit in the pending word at +1164. It stores the timestamp at path +1488, copies the record's first stamp to +200, and the second, halved when path +1149 is nonzero, to +208. When the record's event word (+184) intersects the enable word it sends any pending error bits from +1164 with `mvptransfer_send_events` and clears them, builds a message of type 1001 with the timestamps (+336, +332), timestamps it with `dms_timestamp` and queues it with `dms_fifo_enq` (0x1250), returning that status; otherwise returns 0.

- `mvptransfer_bufferdone` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x12a4
  **Inferred.** Retires finished transfer records, oldest first, from the cursor at path +1524 up to the one at +1520, skipping control records. For each data record it sets the event word +184 to 2048, ends the block's DMA with `dms_block_end_dma` (0x13b0, or 0x14f0 on the second fifo for a type 0 path whose byte +1137 is 0 or when bit 0x40 of its argument is set), may call `mvpmipmap_move_mipmap` (path +3042, 0x1398), and, unless bit 0x20 of the argument is set and the buffer limit at +1432 has been reached, posts the completion with `mvptransfer_post_event`. It then detaches the block (`dms_block_detach` on the fifo at +1400, or +1404 for a driver-allocated record), stores the handle at +144, clears +192, sets state 6 and counts the buffer in the path word +1436 and the channel statistic. The result is 0 or the first error from the calls. Called only by `mvptransfer_sendbuff`.

- `mvptransfer_sendbuff` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x15bc
  **Inferred.** Decides whether the record at the retire cursor (path +1524) may be retired now. The deciding inputs are its event-bit argument (bit 0, bit 3 and mask 0x64 are tested) and the path mode byte at +2985 (0 to 4) with the field byte at +2986; the bits are ORed with the record's saved bits at +168. When the decision is to retire it calls `mvptransfer_bufferdone` with the combined bits and returns its result, for mode 3 a second time when the first call returns 0; otherwise it saves `bits & 0x64` in the record's +168 byte and returns 0. Mode 4 always retires and any other mode returns 0.

- `mvptransfer_continuing` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x17a0
  **Inferred.** Returns 1 when the buffer limit word at path +1432 is zero (0x17a4), or when the buffer count at +1436 plus its second argument, less 1 when the mode byte at +2985 is 0 (0x17ac to 0x17bc), is still below that limit (0x17c0); otherwise returns 0. It tells the interrupt paths whether the transfer should keep going.

- `mvptransfer_enablechannel` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x17d8
  **Inferred.** Does nothing for a GBE capture path (+1192 = 2). Otherwise, under `splhi`, it replaces the low nine bits of the channel's shadow control word with those of its second argument (all other bits kept) and writes the shadow and the channel register only when the value changed; an argument of -1 leaves the word as it is (0x1838 to 0x1860). Register detail: [the driver chapter](../../mace_video_out/mace-video.md#control-status-and-next-descriptor-registers).

- `mvptransfer_getustmsc` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x1884
  **Inferred.** Reads the time stamp of a path into the 16 bytes at its second argument: the unified system time in the first doubleword and a frame counter in the second. For channel 3 (path +1132 = 3, the GBE capture path) it calls `crime_getustmsc` with 0 (0x1978) and, when that fails, reads the doubleword at the MACE timer base held in `mvp_umba` (0x19c8 and [the timer block](../../mace_video_out/mace-video.md#timer-block)); a nonzero byte at path +3039 doubles the counter and ORs in 1 when the mode byte +2985 is 1 (0x1990 to 0x19a8). For channels 0 to 2 it reads the 64-bit snapshot at timer base + 8 times the channel + 0x38 (0x18cc), counts a wrap in the controller record when the high word fell (0x18f4 to 0x1908), and returns the wrap count and the last high word as the second doubleword, passing the low word through `fill_ust_highbits` and `ust_to_nano` (0x1938, 0x194c). Called by the interrupt routines and the ioctl helpers.

- `mvptransfer_screen_interrupt` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x19e0
  **Inferred.** The interrupt callback of the GBE capture path (its address is taken in `mvptransfer_setup` at 0x3da8). It counts itself in `mvpinterrupt_active` (0x1a10, 0x1b50), reads GBE `VC_3` through the pointer at controller +204 (0x1a4c: bit 2 field corrupt, bit 3 end of field, bit 4 odd/even, as in [the GBE page](../../gbe/README.md)), clears the pending word at path +1164, calls `mvptransfer_getustmsc` into path +1448 (0x1a64) and takes the field parity from the low bit of the counter at +1460 (0x1a6c). It then steps the path state machine on the byte at +1127: a path in state 3 is stopped with `mvptransfer_stop` and bit 0x100 is set in +1164 (0x1b5c to 0x1b74); states 10 and 13 are handled before the table (0x1a80 to 0x1acc) and the others go through the 14-entry table at `.rodata` +0x28, in which states 2 and 3 stop the path, state 4 (0x1c00) sets 0x80 in +1164, clears `VC_4`, sets the `VC_2` DMA enable and writes `VC_3` with the flag byte at path +1139 or +1140 chosen by the field parity (0x1c0c to 0x1c34), then moves to state 12 (0x1c44); state 12 (0x1c48) fetches the next record with `mvptransfer_nextnda` (0x1c4c) and moves to state 8 (0x1c6c); state 8 (0x1cac) starts the record kept at +1532 with `mvptransfer_start_dma` (0x1cc4); and states 0, 1, 5, 6, 7, 9 and 11 do nothing. Records are timestamped with `mvptransfer_nextust` and retired with `mvptransfer_sendbuff`. Errors stop the path and set 0x1000 in +1164. The common tail (0x1af0) copies the stamp to +1464/+1472 and sends the pending events enabled in +1156 with `mvptransfer_send_events`. The meaning of each state value is not given by a name in the object.

- `mvptransfer_fix_output` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x21cc
  **Inferred.** Re-primes the output channel's DMA from a path, under `splhi`: clears bit 0 of the output control shadow at controller +600 and writes it to `VOUT.CONTROL` (0x2214, 0x2218), zeroes `VOUT.NEXT_DESC` (0x221c), sets the bit again when it was set (0x2230, 0x2234), then writes the word at path +1160 to `VOUT.NEXT_DESC` (0x2254). The register effects are in [the driver chapter](../../mace_video_out/mace-video.md#control-status-and-next-descriptor-registers). Called from `mvptransfer_interrupt` at 0x3274.

- `mvptransfer_cleardma` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x226c
  **Inferred.** Drains the output channel's DMA, for a path of type 0 only (it returns at once otherwise), under `splhi`. It zeroes `VOUT.FLD_OFFSET` when its shadow at controller +632 is nonzero (0x22bc, 0x22c0), clears bit 0 of `VOUT.CONTROL` (0x22d0), zeroes `VOUT.NEXT_DESC` (0x22d4), sets bit 0 again (0x22e0), then clears it and reads `VOUT.STATUS` through `pciio_pio_read64`, discarding the value (0x22e8 to 0x22f4). Called from `mvptransfer_interrupt` at 0x2ca4.

- `mvptransfer_startup` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x2310
  **Inferred.** Starts the first DMA of a path: `mvptransfer_start_dma` on the given record with the complement of its mode argument and the mode (0x233c), then `mvptransfer_enablechannel` with 3 (0x2388). When the byte at path +1133 is nonzero, or `mvptransfer_nextnda` returns a second record, it starts that record too unless the mode byte +2985 is 1 or 2 (0x23a4, 0x23ac, `mvptransfer_start_dma` with mode 3 at 0x23c0). It sets the path state byte +1127 to 8 and returns 0. An error from a start stops the path, sets 0x1000 in +1164 and returns 1; so does mode 3 with no record ready (0x242c to 0x2460). Called from the interrupt path at 0x2de0.

- `mvptransfer_timeout` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x2464
  **Inferred.** Watchdog callback, taking the driver mutex around its work (`mvpmutex`, counted in `mvpmutex_locked`). When the timer id at path +1552 is nonzero it cancels it with `untimeout`, sends event bit 0x40 with `mvptransfer_send_events` (0x24c4 to 0x24cc) and clears the id. `mvptransfer_interrupt` arms it with `itimeout` (0x2600) when the byte at path +1152 is nonzero.

- `mvptransfer_interrupt` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x250c
  **Inferred.** Interrupt service for a video channel's path. It reads the channel's 64-bit status register (+8, `pciio_pio_read64` at 0x258c; reading clears the pending causes) and, unless the path is already in state 3, cancels the watchdog timer and re-arms it with `itimeout` when path +1152 is set (0x25c8 to 0x2608), then stamps the path with `mvptransfer_getustmsc` (0x2624). For the error causes in the status it adds to the per-channel record in `mvptransfer_stats`: lost sync (bit 3) at +8 with 0x40 set in the pending word +1164 (0x2ac8 to 0x2ad8), the CRIME error (bit 8) at +12, FIFO overflow (7) at +16, and vertical overflow (6), horizontal overflow (5) and buffer (4) at +20, +24 and +28 unless the global `mvpignore_framing_errors` is set; the counted causes mark the interrupt as errored (0x20). It calls `mvptransfer_too_many_errors` for a path whose byte +1150 is set (0x2794) and sends enabled events through `mvptransfer_send_events` (0x27d4). It then steps the path state machine (byte at +1127, 14 states) through the table at `.rodata` +0x60: states 0, 1, 2 and 12 fall to the common tail, and the others call `mvptransfer_cleardma` (0x2ca4), `mvptransfer_sendbuff` (0x2ce8), `mvptransfer_nextiep` (0x2d60), `mvptransfer_startup` (0x2de0), `mvptransfer_nextnda` (0x2e54, 0x3044), `mvptransfer_nextust` (0x2f08, 0x3110, 0x3158), `mvptransfer_continuing` (0x300c), `mvptransfer_nextcep` (0x30d0), `mvptransfer_fix_output` (0x3274) and `mvptransfer_start_dma` (0x32f4), and set the state byte to 5, 7, 9, 10, 11 or 13 (stores at 0x31b4, 0x2cb4, 0x2eb4, 0x33a0, 0x3524, 0x2bc4). Errors stop the path with `mvptransfer_stop` and set 0x1000 in +1164. The cause behind each state value is not named in the object.

- `mvptransfer_set_callbacks` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x367c
  **Inferred.** An empty routine: it returns at once (0x367c, `jr ra` with a `nop`) and ignores its arguments. `mvptransfer_setup` calls it with 1 (0x3d98) and `mvptransfer_stop` with 0 (0x3ed4); the interrupt callback itself is registered with `mvpinterrupt_setup`.

- `mvptransfer_setup_controls` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x3684
  **Inferred.** Turns the control block in the path record into the per-path parameters the interrupt code uses, with no hardware access. It sets the word at +1500 (512 when the byte at +2990 is nonzero, else the halfword at +2998), the frame period in microseconds at +1496 (0x9c40 = 40000 when bit 0 of +2992 is set, else 0x8235 = 33333) and a 64-bit nominal field period at +1480 (0x1298be0 or 0xe4e1c0; the interrupt routine divides the time between two stamps by it, 0x2664). It clears the stamps at +1464/+1472 and the byte +1136, sets +1149 when the byte +2988 is 0, and then fills the bytes +1133, +1134, +1137, +1139, +1140, +1143 and the word +1172 from the path type (+1192: 0 output, 1 input, 2 GBE capture) and the mode byte (+2985, 0 to 4); +1139 and +1140 are the flag bytes `mvptransfer_start_dma` ORs into the descriptor address (0xff means none, 255 at 0x3a50 and 0x3a6c), and +1144 is set later by `mvptransfer_setup`. Called from `mvptransfer_setup` at 0x3c48. The meaning of each field value is not named in the object.

- `mvptransfer_dummy_dma` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x3ab4
  **Inferred.** Builds a harmless descriptor for an output path: zeroes the 16-bit entries of the 64-byte block at path +1024 (as many as the byte at +1144), writes the block back with `__dcache_wb` (0x3b40) and stores its physical address ORed with the flag byte at +1139 into the word at +1160 (0x3af8). `mvptransfer_fix_output` later loads that word into `VOUT.NEXT_DESC`. Called by `mvptransfer_setup` for a path that is not a GBE capture path.

- `mvptransfer_setup` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x3b58
  **Inferred.** Prepares a path to run, returning 0 or an error code. It creates the path's wait variable (`sv_alloc` named "mvp_svp", stored at +1564; returns 12 when that fails, 0x3df0 to 0x3e18) and sets the state byte +1127 to 4. For a video channel it clears the shadow and register of the field offset when nonzero and clears the reset bits of the channel's configuration shadow, bit 0 for an output path and bits 1:0 for an input path (0x3bc0 to 0x3bd0, 0x3c18 to 0x3c38, 0x3e20 to 0x3e3c). It then runs `mvptransfer_setup_controls` and `mvpreg_syncpath_controls` with 2 (an error from the second is returned), sets the descriptor count at +1144 to 10 (32 for a GBE capture path), takes the buffer limit from the halfword at +2506 and the error limit from `mvptransfer_stats` +44 of the channel, zeroes the counters at +1536, +1176, +1532, +1544 and +1147, calls `mvpbuffer_clear`, builds the dummy descriptor for a non-GBE path, zeroes the 16 bytes at +1448 and, when event bit 0x40 is enabled and the driver word at data +12 is set for the attached chip, arms the watchdog (`itimeout`, id at +1552, byte +1152 = 1; 0x3e58). Finally it registers `mvptransfer_screen_interrupt` for a GBE capture path or `mvptransfer_interrupt` otherwise with `mvpinterrupt_setup` (0x3dc8; a negative result stops the path and returns 6) and enables the channel's vertical-sync interrupt with `mvptransfer_enablechannel` (value 2, 0x3de0).

- `mvptransfer_stop` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x3e88
  **Inferred.** Stops a path, under `splhi`: cancels the watchdog timer at +1552, calls the empty `mvptransfer_set_callbacks` with 0, stops the DMA with `mvptransfer_stop_dma`, unregisters the interrupt callback with `mvpinterrupt_setup` (arguments channel, 0, 0, 0), and for an input path (type 1) decrements the count at +11 of the record at path +1120 (0x3f3c to 0x3f4c). Returns 0. It is the common error exit of the transfer routines.

- `mvptransfer_shutdown_timeout` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x3f50
  **Inferred.** Timer callback for `mvptransfer_shutdown`: under the driver mutex and `splhi` it cancels the timer id at path +1560, wakes the waiter with `sv_signal` on the variable at +1564 and clears the byte +1146 (0x3fd8).

- `mvptransfer_shutdown` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4018
  **Inferred.** Brings a path down. A path in state 2 or lower is only cleaned up: the wait variable at +1564 is destroyed with `sv_destroy` and cleared (0x404c to 0x4068). A running path (state above 2) takes the driver mutex, disables DMA with `mvptransfer_enablechannel` (value 2), moves to state 3, sets +1146 and sleeps on the variable with `sv_timedwait` for 0x17d7840 (25,000,000) ticks of the timeout argument (0x40f8), is woken by the interrupt routine or `mvptransfer_shutdown_timeout`, sends any pending enabled events with `mvptransfer_send_events` (0x4164) and, when the path is still above state 2, stops it with `mvptransfer_stop` (0x4044).

- `mvptransfer_ioctl` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x41a8
  **Inferred.** Handles the two requests of the transfer ioctl: it copies in a 496-byte request (`mvpcopyin`) whose first halfword is the command and returns the copy error, or 22 for any other command. Command 401 (start): refused with 16 when the path state byte +1127 is 3 or more (0x4220); for a path of type 0 whose byte +1126 has bit 3 clear it first registers the user buffer with `mvpbuffer_register` (0x4360), and a path still without bit 3 returns 19 (0x4254, 0x4380); it then sets state 1, copies the request body (488 bytes) into the path at +2488, runs `mvptransfer_setup` and, on success, copies the 496 bytes back with `copyout` (0x42d8). Command 402 (stop): under the driver mutex calls `mvptransfer_shutdown`.

- `mvptransfer_init` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4388
  **Inferred.** Zeroes four words of `mvptransfer_stats`, at +44, +92, +140 and +188, which are word +44 of each of the first four 48-byte per-channel records. `mvptransfer_setup` reads that word as the channel's error limit (0x3cbc), so this sets the limits to zero (no limit) at start-up.

- `mvptransfer_get_ustmsc` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x43a4
  **Inferred.** Copies the last time stamp of a path (UST at +1448, MSC at +1456) to the 16 bytes at its second argument and returns 0. When the stored MSC is zero it returns -1, unless the global `mvpearly_frontiermsc` is set, in which case it takes a fresh stamp with `mvptransfer_getustmsc` (0x4458). When the byte +1149 is set it subtracts one field period from the UST when the stamp's field parity differs from the byte +2986 (0xfe9145 = 16,683,333 ns, or 0x1312d00 = 20,000,000 ns when bit 0 of +2992 is set; 0x43e0 to 0x440c) and halves the MSC (0x4414 to 0x4424). Called by `mvptransfer_get_frontier_msc` and `mvptransfer_get_ustmsc_pair`.

- `mvptransfer_get_frontier_msc` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4470
  **Inferred.** Returns in its second argument the stamp of a path adjusted by the amount of data still queued, under `splhi`. When neither the global `mvpearly_frontiermsc` nor the byte +1150 is set, or `mvptransfer_get_ustmsc` fails, it stores 0x7fffffffffffffff in both doublewords and returns 0 (0x44d0, 0x4600). Otherwise it counts the queued buffers with `dms_get_nfilled` on the fifo at +1404 plus `mvptransfer_datacount` between the stamped and prepared cursors for an output path (type 0, 0x458c to 0x45bc), or on the fifo at +1400 plus `mvptransfer_datacount` between the retired and stamped cursors for another path (0x44f4 to 0x4534), and adds (output) or subtracts (input) that count and the word already at +8 of the output to or from the stamp's MSC (0x4554 to 0x456c). The status of `dms_get_nfilled` is returned.

- `mvptransfer_get_ustmsc_pair` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4624
  **Inferred.** Under `splhi`, returns the path's time stamp from `mvptransfer_get_ustmsc` in the two doublewords at its second argument. On failure it stores 0x7fffffffffffffff in both and returns 0 (0x4670 to 0x4688); on success it copies the pair and returns 0.

- `mvp_delay_bus` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x46cc (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x46cc-0x46f0 (36 bytes).
  It occupies 36 bytes.
  The `jalr` at 0x46dc calls us_delaybus with a0=a0 at entry (arg0), a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3).
  The return at 0x46e8 has v0 = ret(us_delaybus).

- `av1_sense_sdi` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x46f0 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x46f0-0x47bc (204 bytes).
  It occupies 204 bytes.
  2 such `lw` accesses load 4 bytes from a0 (arg0 at entry) +0x10, including `lw` at 0x4730, `lw` at 0x4794.
  The `jalr` at 0x471c calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0x2, a2=0x0, a3=a3 at entry (arg3).
  The `jalr` at 0x4734 calls mvpi2c_read_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?.
  The `jalr` at 0x4780 calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0x0, a2=0x0, a3=?, a5=-0x1.
  The `jalr` at 0x4798 calls mvpi2c_read_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?.
  The `beq` branch at 0x4748 targets 0x4770, is taken when v0(=ret(mvpi2c_read_reg)) == a5(=-0x1), and falls through when v0(=ret(mvpi2c_read_reg)) != a5(=-0x1).
  The `beq` branch at 0x4750 targets 0x4774, is taken when a3(?) == 0, and falls through when a3(?) != 0.
  The `beq` branch at 0x47a4 targets 0x47b4, is taken when v0(=ret(mvpi2c_read_reg)) == v1(=-0x1), and falls through when v0(=ret(mvpi2c_read_reg)) != v1(=-0x1).
  The `beq` branch at 0x47ac targets 0x4758 and is always taken.
  The `beq` branch at 0x47b4 targets 0x475c and is always taken.
  The return at 0x4768 has v0 = one of ?, -0x1.

- `av1_sense_timing` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x47bc (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x47bc-0x48ec (304 bytes).
  It occupies 304 bytes.
  The `lw` at 0x483c loads 4 bytes from a0 (arg0 at entry) +0x10.
  The `lw` at 0x4860 loads 4 bytes from sym(mvp_umba) +0x930.
  The `jalr` at 0x480c calls .text+18160 with a0=a0 at entry (arg0), a1=a1 at entry (arg1), a2=0x0, a3=a3 at entry (arg3), a5=0x1, a6=0x4, a7=a0 at entry (arg0).
  The `jalr` at 0x4848 calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0x1f, a2=0x0, a3=sym(mvpavio_i2c_reg), a4=[a0+16], a5=0x1, a6=0x4, a7=a0 at entry (arg0).
  The `jalr` at 0x4888 calls mvpi2c_read_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?, a5=sym(mvpi2c_read_reg).
  The `jalr` at 0x48a8 calls .text+18124 with a0=0x3e8, a1=?, a2=?, a3=sym(mvp_delay_bus).
  The `beq` branch at 0x47d8 targets 0x4828, is taken when a1 == at(=0x2), and falls through when a1 != at(=0x2).
  The `beq` branch at 0x47e0 targets 0x482c, is taken when a1 == a2(=0x3), and falls through when a1 != a2(=0x3).
  The `beq` branch at 0x47e8 targets 0x48cc, is taken when a1 == a5(=0x1), and falls through when a1 != a5(=0x1).
  The `beq` branch at 0x47f0 targets 0x4804, is taken when a1 == a6(=0x4), and falls through when a1 != a6(=0x4).
  The `beq` branch at 0x4818 targets 0x48e4, is taken when v0(=ret(.text+18160)) == v1(=-0x1), and falls through when v0(=ret(.text+18160)) != v1(=-0x1).
  The `beq` branch at 0x4820 targets 0x47f8 and is always taken.
  The `beq` branch at 0x4850 targets 0x48c4, is taken when v0(=ret(mvpavio_i2c_reg)) == 0, and falls through when v0(=ret(mvpavio_i2c_reg)) != 0.
  The `blez` branch at 0x4864 targets 0x48c0, is taken when a4(=[sym(.data)+2352]) <= 0 (signed), and falls through when a4(=[sym(.data)+2352]) > 0 (signed).
  The `beq` branch at 0x489c targets 0x48d4, is taken when (a2(=ret(mvpi2c_read_reg)) & 0x40) == 0, and falls through when (a2(=ret(mvpi2c_read_reg)) & 0x40) != 0.
  The `bgtz` branch at 0x48b8 targets 0x4870, is taken when a4(?) > 0 (signed), and falls through when a4(?) <= 0 (signed).
  The `beq` branch at 0x48c4 targets 0x47f8 and is always taken.
  The `beq` branch at 0x48cc targets 0x47fc and is always taken.
  The `beq` branch at 0x48dc targets 0x48c4 and is always taken.
  The `beq` branch at 0x48e4 targets 0x47f8 and is always taken.
  The return at 0x47fc has v0 = one of ?, 0x6.

- `mvpav1_wiggle_ccen` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x48ec (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x48ec-0x4a24 (312 bytes).
  It occupies 312 bytes.
  5 such `lw` accesses load 4 bytes from a0 (arg0 at entry) +0x10, including `lw` at 0x495c, `lw` at 0x4978, `lw` at 0x49c4.
  The `jalr` at 0x493c calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0xe, a2=0x0, a3=a3 at entry (arg3).
  The `jalr` at 0x4958 calls mvpi2c_read_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?.
  The `jalr` at 0x497c calls mvpi2c_write_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?, a4=0x1, a5=sym(mvpi2c_write_reg).
  The `jalr` at 0x49a4 calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0x6d, a2=0x0, a3=a3 at entry (arg3), a6=sym(mvpavio_i2c_reg).
  The `jalr` at 0x49c0 calls mvpi2c_read_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?, a7=sym(mvpi2c_read_reg).
  The `jalr` at 0x49e8 calls mvpi2c_write_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?, a4=0x0.
  The `jalr` at 0x4a14 calls mvpi2c_write_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?, a4=0x0.
  The `beq` branch at 0x4904 targets 0x498c, is taken when a1 == at(=0x1), and falls through when a1 != at(=0x1).
  The `beq` branch at 0x490c targets 0x4924, is taken when a1 == v0(=0x2), and falls through when a1 != v0(=0x2).
  The `beq` branch at 0x4984 targets 0x4914 and is always taken.
  The `beq` branch at 0x4a1c targets 0x4914 and is always taken.
  The return at 0x491c has v0 = one of 0x2, ret(mvpi2c_write_reg).

- `av1_select_analog_input` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4a24 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x4a24-0x4b70 (332 bytes).
  It occupies 332 bytes.
  The `lbu` at 0x4a34 loads 1 byte from sym(mvp_umba) +0x25f.
  4 such `lw` accesses load 4 bytes from a0 (arg0 at entry) +0x10, including `lw` at 0x4ab0, `lw` at 0x4acc, `lw` at 0x4b34.
  The `sb` at 0x4b6c stores 1 byte to sym(mvp_umba) +0x25f.
  The `jalr` at 0x4a80 calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0x2, a2=0x0, a3=a3 at entry (arg3).
  The `jalr` at 0x4a9c calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0x9, a2=0x0, a3=?.
  The `jalr` at 0x4ab8 calls mvpi2c_read_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?.
  The `jalr` at 0x4ad4 calls mvpi2c_read_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?.
  The `jalr` at 0x4b38 calls mvpi2c_write_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?, a4=0x0, a5=(ret(mvpi2c_read_reg) | 0x80), a6=0x3.
  The `jalr` at 0x4b5c calls mvpi2c_write_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?, a4=0x0.
  The `bne` branch at 0x4a4c targets 0x4a70, is taken when a1 != at(=[sym(.data)+607]:1), and falls through when a1 == at(=[sym(.data)+607]:1).
  The `beq` branch at 0x4aec targets 0x4b0c, is taken when s2(=a1) == v1(=0x2), and falls through when s2(=a1) != v1(=0x2).
  The `beq` branch at 0x4af4 targets 0x4b04, is taken when s2(=a1) == a6(=0x3), and falls through when s2(=a1) != a6(=0x3).
  The `beq` branch at 0x4afc targets 0x4a58 and is always taken.
  The `beq` branch at 0x4b04 targets 0x4b20 and is always taken.
  The `beq` branch at 0x4b68 targets 0x4a54 and is always taken.
  The return at 0x4a68 has v0 = one of -0x2, 0x0, 0x1.

- `av1_select_input` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4b70 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x4b70-0x4bcc (92 bytes).
  It occupies 92 bytes.
  The `jalr` at 0x4bbc calls .text+18980 with a0=a0 at entry (arg0), a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3), a4=0x1.
  The `beq` branch at 0x4b80 targets 0x4bb4, is taken when a1 == at(=0x2), and falls through when a1 != at(=0x2).
  The `beq` branch at 0x4b88 targets 0x4bb8, is taken when a1 == v0(=0x3), and falls through when a1 != v0(=0x3).
  The `beq` branch at 0x4b90 targets 0x4ba8, is taken when a1 == a4(=0x1), and falls through when a1 != a4(=0x1).
  The `beq` branch at 0x4bac targets 0x4b9c and is always taken.
  The `beq` branch at 0x4bc4 targets 0x4b98 and is always taken.
  The return at 0x4ba0 has v0 = one of ?, 0x0.

- `av1_select_output` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4bcc (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x4bcc-0x4cb0 (228 bytes).
  It occupies 228 bytes.
  The `lbu` at 0x4bdc loads 1 byte from sym(mvp_umba) +0x6bf.
  2 such `lw` accesses load 4 bytes from a0 (arg0 at entry) +0x10, including `lw` at 0x4c28, `lw` at 0x4c70.
  The `sb` at 0x4c88 stores 1 byte to sym(mvp_umba) +0x6bf.
  The `jalr` at 0x4c08 calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0x3a, a2=0x0, a3=a3 at entry (arg3).
  The `jalr` at 0x4c24 calls mvpi2c_read_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?.
  The `jalr` at 0x4c6c calls mvpi2c_write_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?, a4=0x0, a7=one of 0x1f, 0x80.
  The `jalr` at 0x4c84 calls mvpav1_wiggle_ccen with a0=a0 at entry (arg0), a1=0x1, a2=?, a3=?.
  The `beq` branch at 0x4bf0 targets 0x4c8c, is taken when a1 == at(=[sym(.data)+1727]:1), and falls through when a1 != at(=[sym(.data)+1727]:1).
  The `beq` branch at 0x4c38 targets 0x4c50, is taken when s1(=a1) == ra(=0x1), and falls through when s1(=a1) != ra(=0x1).
  The `beq` branch at 0x4c40 targets 0x4ca8, is taken when s1(=a1) == a0(=0x2), and falls through when s1(=a1) != a0(=0x2).
  The `beq` branch at 0x4c48 targets 0x4c94 and is always taken.
  The `beq` branch at 0x4ca8 targets 0x4c58 and is always taken.
  The return at 0x4ca0 has v0 = one of -0x2, 0x0.

- `av1_select_genlock` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4cb0 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x4cb0-0x4e40 (400 bytes).
  It occupies 400 bytes.
  The `lbu` at 0x4cdc loads 1 byte from sym(mvp_umba) +0x6c0.
  4 such `lw` accesses load 4 bytes from a0 (arg0 at entry) +0x10, including `lw` at 0x4d54, `lw` at 0x4d70, `lw` at 0x4dc8.
  The `lbu` at 0x4d90 loads 1 byte from sym(mvp_umba) +0x6be.
  The `lbu` at 0x4da4 loads 1 byte from ([sym(.data)+1726]:1 + ret(mvpavio_i2c_reg)) +0x9.
  The `sb` at 0x4e14 stores 1 byte to sym(mvp_umba) +0x6c0.
  The `jalr` at 0x4cf4 calls mvpav1_wiggle_ccen with a0=a0 at entry (arg0), a1=a2 at entry (arg2), a2=a2 at entry (arg2), a3=a3 at entry (arg3), a5=0x2.
  The `jalr` at 0x4d24 calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0x61, a2=0x0, a3=a3 at entry (arg3), a5=0x2.
  The `jalr` at 0x4d40 calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0x70, a2=0x0, a3=?.
  The `jalr` at 0x4d5c calls mvpi2c_read_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?.
  The `jalr` at 0x4d78 calls mvpi2c_read_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?.
  The `jalr` at 0x4dcc calls mvpi2c_write_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?, a4=0x0, a5=sym(mvpi2c_write_reg), a7=ret(mvpavio_i2c_reg).
  The `jalr` at 0x4df0 calls mvpi2c_write_reg with a0=[a0+16], a1=sym(.data)+40, a2=ret(mvpavio_i2c_reg), a3=?, a4=0x0, a6=sym(mvpi2c_write_reg).
  The `jalr` at 0x4e04 calls mvpav1_wiggle_ccen with a0=a0 at entry (arg0), a1=0x1, a2=?, a3=?, a4=sym(mvpav1_wiggle_ccen).
  The `jalr` at 0x4e30 calls mvpav1_wiggle_ccen with a0=a0 at entry (arg0), a1=0x2, a2=a2 at entry (arg2), a3=a3 at entry (arg3), a5=0x2, a6=sym(mvpav1_wiggle_ccen).
  The `beq` branch at 0x4cd8 targets 0x4e28, is taken when a2 == a5(=0x2), and falls through when a2 != a5(=0x2).
  The `bne` branch at 0x4ce0 targets 0x4d18, is taken when a1 != v0(=[sym(.data)+1728]:1), and falls through when a1 == v0(=[sym(.data)+1728]:1).
  The `beq` branch at 0x4ce8 targets 0x4cfc, is taken when a2 == 0, and falls through when a2 != 0.
  The `beq` branch at 0x4d94 targets 0x4e18, is taken when s2(=a1) == a1(=0x2), and falls through when s2(=a1) != a1(=0x2).
  The `beq` branch at 0x4e10 targets 0x4d00 and is always taken.
  The `beq` branch at 0x4e20 targets 0x4db4 and is always taken.
  The `beq` branch at 0x4e38 targets 0x4d00 and is always taken.
  The return at 0x4d10 has v0 = one of 0x0, 0x1.

- `av1_change_timing` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4e40 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x4e40-0x4fe0 (416 bytes).
  It occupies 416 bytes.
  The `sw` at 0x4ec8 stores 4 bytes to ?.
  4 such `lbu` accesses load 1 byte from sym(mvp_umba) +0x3e, including `lbu` at 0x4ed8, `lbu` at 0x4eec, `lbu` at 0x4f80.
  The `lh` at 0x4edc loads 2 bytes from sym(mvp_umba) +0x3c.
  2 such `lh` accesses load 2 bytes from sym(mvp_umba) +0x34, including `lh` at 0x4ef8, `lh` at 0x4f20.
  The `sb` at 0x4efc stores 1 byte to sym(mvp_umba) +0x3e.
  The `lw` at 0x4f1c loads 4 bytes from sym(mvp_umba) +0x934.
  The `lbu` at 0x4f7c loads 1 byte from sym(mvp_umba) +0x25f.
  2 such `lbu` accesses load 1 byte from (ret(mvpavio_i2c_reg) + [sym(.data)+62]:1) +0x9, including `lbu` at 0x4f94, `lbu` at 0x4f9c.
  The `sb` at 0x4fcc stores 1 byte to (ret(mvpavio_i2c_reg) + [sym(.data)+62]:1) +0x9.
  The `sb` at 0x4fdc stores 1 byte to ([sym(.data)+62]:1 + ret(mvpavio_i2c_reg)) +0x9.
  The `jalr` at 0x4f18 calls mvpi2c_init_regs with a0=a0 at entry (arg0), a1=sym(.data)+40, a2=[sym(.data)+2356], a3=?.
  The `jalr` at 0x4f38 calls mvpav1_wiggle_ccen with a0=a0 at entry (arg0), a1=0x1, a2=?, a3=?.
  The `jalr` at 0x4f58 calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0x2, a2=0x0, a3=sym(mvpavio_i2c_reg), a6=sym(.data)+40, a7=sym(mvpaudio_input_timing).
  The `jalr` at 0x4f74 calls mvpavio_i2c_reg with a0=sym(.data)+40, a1=0x9, a2=0x0, a3=?, a4=sym(mvpavio_i2c_reg).
  The `beq` branch at 0x4e68 targets 0x4eac, is taken when a1 == at(=0xa), and falls through when a1 != at(=0xa).
  The `beq` branch at 0x4e7c targets 0x4ea4, is taken when a1 == v1(=0x2), and falls through when a1 != v1(=0x2).
  The `beq` branch at 0x4e84 targets 0x4ea4, is taken when a1 == t0(=0x3), and falls through when a1 != t0(=0x3).
  The `beq` branch at 0x4ea4 targets 0x4ebc and is always taken.
  The `beq` branch at 0x4ebc targets 0x4e8c, is taken when s0(=sym(.data)+40) == 0, and falls through when s0(=sym(.data)+40) != 0.
  The `beq` branch at 0x4ec4 targets 0x4edc, is taken when v0(?) == t1(=0x1), and falls through when v0(?) != t1(=0x1).
  The `bne` branch at 0x4ecc targets 0x4e8c, is taken when v0(?) != 0, and falls through when v0(?) == 0.
  The `beq` branch at 0x4ed4 targets 0x4ef0 and is always taken.
  The `beq` branch at 0x4ee4 targets 0x4e8c, is taken when (t8(=sym(av1_change_timing)) & 0x4) == 0, and falls through when (t8(=sym(av1_change_timing)) & 0x4) != 0.
  The `beq` branch at 0x4ef0 targets 0x4e8c, is taken when v0(?) == t9(=[sym(.data)+62]:1), and falls through when v0(?) != t9(=[sym(.data)+62]:1).
  The `beq` branch at 0x4f00 targets 0x4f48, is taken when ra(=sym(av1_select_genlock)) == at(=0x1bc7), and falls through when ra(=sym(av1_select_genlock)) != at(=0x1bc7).
  The `bne` branch at 0x4f28 targets 0x4e8c, is taken when v1(=sym(av1_select_genlock)) != a0(=0x1c11), and falls through when v1(=sym(av1_select_genlock)) == a0(=0x1c11).
  The `beq` branch at 0x4f40 targets 0x4e90 and is always taken.
  The `beq` branch at 0x4f98 targets 0x4fbc, is taken when a5(=[sym(.data)+607]:1) == a7(=0x2), and falls through when a5(=[sym(.data)+607]:1) != a7(=0x2).
  The `beq` branch at 0x4fa4 targets 0x4fb4, is taken when a5(=[sym(.data)+607]:1) == a3(=0x3), and falls through when a5(=[sym(.data)+607]:1) != a3(=0x3).
  The `beq` branch at 0x4fac targets 0x4e90 and is always taken.
  The `beq` branch at 0x4fb4 targets 0x4fcc and is always taken.
  The `beq` branch at 0x4fd8 targets 0x4f08 and is always taken.
  The return at 0x4e9c has v0 = one of -0x2, 0x0.

- `av1_set_control` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4fe0 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x4fe0-0x4fe8 (8 bytes).
  It occupies 8 bytes.
  The return at 0x4fe0 has v0 = 0x0.

- `av1_get_control` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4fe8 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x4fe8-0x4ff0 (8 bytes).
  It occupies 8 bytes.
  The return at 0x4fe8 has v0 = 0x0.

- `mvpav1_probe` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x4ff0 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x4ff0-0x5038 (72 bytes).
  It occupies 72 bytes.
  The `sb` at 0x5020 stores 1 byte to sym(mvp_umba) +0x25e.
  The `sb` at 0x5024 stores 1 byte to sym(mvp_umba) +0x6be.
  The `jalr` at 0x5000 calls mvpavio_preset_timing with a0=a0 at entry (arg0), a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3).
  The `beq` branch at 0x5018 targets 0x5028, is taken when v0(=ret(mvpavio_preset_timing)) == a5(=-0x1), and falls through when v0(=ret(mvpavio_preset_timing)) != a5(=-0x1).
  The return at 0x5030 has v0 = sym(.data)+40.

- `av1_setup` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5038 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5038-0x557c (1348 bytes).
  It occupies 1348 bytes.
  The `lw` at 0x5064 loads 4 bytes from a1 (arg1 at entry) +0x10.
  3 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x5b, including `sb` at 0x50a0, `sb` at 0x5448, `sb` at 0x54ac.
  2 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x5a, including `sb` at 0x50a4, `sb` at 0x5450.
  19 such `sb` accesses store 1 byte to ?, including `sb` at 0x513c, `sb` at 0x5140, `sb` at 0x5144.
  5 such `lbu` accesses load 1 byte from ?, including `lbu` at 0x5148, `lbu` at 0x51d4, `lbu` at 0x525c.
  2 such `lw` accesses load 4 bytes from a1 (arg1 at entry) +0x4, including `lw` at 0x5168, `lw` at 0x5330.
  The `sb` at 0x51b0 stores 1 byte to a0 (arg0 at entry) +0x79.
  The `sb` at 0x51b8 stores 1 byte to a0 (arg0 at entry) +0x78.
  The `lbu` at 0x51bc loads 1 byte from a1 (arg1 at entry) +0xb.
  The `sb` at 0x51cc stores 1 byte to a0 (arg0 at entry) +0x7b.
  3 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x84, including `sb` at 0x5268, `sb` at 0x54a0, `sb` at 0x54fc.
  6 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x61, including `sb` at 0x52a0, `sb` at 0x53ac, `sb` at 0x54d4.
  3 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x6c, including `sb` at 0x52ac, `sb` at 0x53b4, `sb` at 0x5564.
  3 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x6e, including `sb` at 0x52cc, `sb` at 0x540c, `sb` at 0x5428.
  4 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x6f, including `sb` at 0x52d4, `sb` at 0x5420, `sb` at 0x543c.
  The `sb` at 0x52e0 stores 1 byte to a0 (arg0 at entry) +0xc.
  The `lbu` at 0x52e4 loads 1 byte from a0 (arg0 at entry) +0x6e.
  The `sb` at 0x52ec stores 1 byte to a0 (arg0 at entry) +0x58.
  The `sb` at 0x52f8 stores 1 byte to a0 (arg0 at entry) +0x59.
  The `sb` at 0x5300 stores 1 byte to a0 (arg0 at entry) +0x65.
  The `sb` at 0x5304 stores 1 byte to a0 (arg0 at entry) +0x64.
  The `sb` at 0x5308 stores 1 byte to a0 (arg0 at entry) +0x60.
  The `sb` at 0x530c stores 1 byte to a0 (arg0 at entry) +0x63.
  The `sb` at 0x5314 stores 1 byte to a0 (arg0 at entry) +0x62.
  The `lbu` at 0x5324 loads 1 byte from a0 (arg0 at entry) +0x62.
  The `lbu` at 0x5328 loads 1 byte from a0 (arg0 at entry) +0x61.
  The `lbu` at 0x5390 loads 1 byte from a0 (arg0 at entry) +0x87.
  2 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x66, including `sb` at 0x53c4, `sb` at 0x5478.
  2 such `lbu` accesses load 1 byte from a0 (arg0 at entry) +0x6c, including `lbu` at 0x5404, `lbu` at 0x5424.
  2 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x6d, including `sb` at 0x5414, `sb` at 0x5438.
  The `lbu` at 0x5444 loads 1 byte from a0 (arg0 at entry) +0x6f.
  The `lbu` at 0x54b8 loads 1 byte from a0 (arg0 at entry) +0x83.
  The `lbu` at 0x550c loads 1 byte from a0 (arg0 at entry) +0x7f.
  The `lbu` at 0x5538 loads 1 byte from a0 (arg0 at entry) +0x7b.
  The `jalr` at 0x506c calls mvpi2c_read_reg with a0=[a1+16], a1=sym(.data)+1704, a2=-0x2, a3=a3 at entry (arg3).
  The `jalr` at 0x50b0 calls mvpavio_preset_timing with a0=0x80, a1=?, a2=sym(mvpavio_preset_timing), a3=?.
  The `jalr` at 0x50cc calls mvpavio_preset_input with a0=?, a1=?, a2=?, a3=sym(mvpavio_preset_input).
  The `jalr` at 0x50e8 calls mvpavio_preset_output with a0=?, a1=?, a2=?, a3=?, a5=sym(mvpavio_preset_output).
  The `jalr` at 0x5104 calls mvpavio_preset_genlock with a0=?, a1=?, a2=?, a3=?, a7=sym(mvpavio_preset_genlock).
  The `jalr` at 0x516c calls mvperrprintf with a0=0x7, a1=sym(.rodata)+160, a2=[a1+4], a3=?, a4=sym(.rodata)+160.
  The `jalr` at 0x5204 calls .text+19312 with a0=a1 at entry (arg1), a1=?, a2=sym(av1_select_input), a3=?.
  The `jalr` at 0x5228 calls .text+18124 with a0=0xf4240, a1=?, a2=sym(av1_sense_timing), a3=sym(mvp_delay_bus).
  The `jalr` at 0x523c calls .text+18364 with a0=a1 at entry (arg1), a1=?, a2=sym(av1_sense_timing), a3=?.
  The `jalr` at 0x5334 calls mvperrprintf with a0=0x7, a1=sym(.rodata)+160, a2=[a1+4], a3=[a0+97]:1, a4=[a0+98]:1, a6=one of 0x1, 0x2.
  The `jalr` at 0x5344 calls mvpavio_setupoutput with a0=a0 at entry (arg0), a1=?, a2=?, a3=?.
  The `jalr` at 0x5358 calls mvpav1_wiggle_ccen with a0=a1 at entry (arg1), a1=0x1, a2=?, a3=?.
  The `jalr` at 0x5488 calls .text+18160 with a0=a1 at entry (arg1), a1=0x1, a2=?, a3=?.
  The `beq` branch at 0x5084 targets 0x54ac, is taken when v0(=ret(mvpi2c_read_reg)) == s0(=-0x1), and falls through when v0(=ret(mvpi2c_read_reg)) != s0(=-0x1).
  The `beq` branch at 0x5094 targets 0x5448, is taken when v1(?) == a0(=0x80), and falls through when v1(?) != a0(=0x80).
  The `beq` branch at 0x50b8 targets 0x5454, is taken when v0(=ret(mvpavio_preset_timing)) == s0(=-0x1), and falls through when v0(=ret(mvpavio_preset_timing)) != s0(=-0x1).
  The `beq` branch at 0x50d4 targets 0x545c, is taken when v0(=ret(mvpavio_preset_input)) == s0(=-0x1), and falls through when v0(=ret(mvpavio_preset_input)) != s0(=-0x1).
  The `beq` branch at 0x50f0 targets 0x5464, is taken when v0(=ret(mvpavio_preset_output)) == s0(=-0x1), and falls through when v0(=ret(mvpavio_preset_output)) != s0(=-0x1).
  The `beq` branch at 0x510c targets 0x546c, is taken when v0(=ret(mvpavio_preset_genlock)) == s0(=-0x1), and falls through when v0(=ret(mvpavio_preset_genlock)) != s0(=-0x1).
  The `beq` branch at 0x5134 targets 0x5184 and is always taken.
  The `beq` branch at 0x514c targets 0x5174, is taken when a5(?) == 0, and falls through when a5(?) != 0.
  The `bltz` branch at 0x5154 targets 0x5160, is taken when s4(?) < 0 (signed), and falls through when s4(?) >= 0 (signed).
  The `beq` branch at 0x517c targets 0x5280, is taken when s0(?) >= 0xa (signed), and falls through when s0(?) < 0xa (signed).
  The `beq` branch at 0x5188 targets 0x51d8, is taken when s0(?) == s8(=0x3), and falls through when s0(?) != s8(=0x3).
  The `beq` branch at 0x5198 targets 0x51f0, is taken when s0(?) == t9(=0x2), and falls through when s0(?) != t9(=0x2).
  The `beq` branch at 0x51a0 targets 0x5260, is taken when s0(?) == s5(=0x4), and falls through when s0(?) != s5(=0x4).
  The `bne` branch at 0x51a8 targets 0x513c, is taken when s0(?) != ra(=0x1), and falls through when s0(?) == ra(=0x1).
  The `beq` branch at 0x51c4 targets 0x51d0, is taken when (at(=[a1+11]:1) & 0x40) == 0, and falls through when (at(=[a1+11]:1) & 0x40) != 0.
  The `beq` branch at 0x51d0 targets 0x514c and is always taken.
  The `bltz` branch at 0x51d8 targets 0x51f8, is taken when s4(?) < 0 (signed), and falls through when s4(?) >= 0 (signed).
  The `beq` branch at 0x51e8 targets 0x514c and is always taken.
  The `bgez` branch at 0x51f0 targets 0x51e0, is taken when s4(?) >= 0 (signed), and falls through when s4(?) < 0 (signed).
  The `bltz` branch at 0x520c targets 0x54ec, is taken when v0(=ret(.text+19312)) < 0 (signed), and falls through when v0(=ret(.text+19312)) >= 0 (signed).
  The `blez` branch at 0x5214 targets 0x5234, is taken when v0(=ret(.text+19312)) <= 0 (signed), and falls through when v0(=ret(.text+19312)) > 0 (signed).
  The `bltz` branch at 0x5244 targets 0x54e0, is taken when v0(=ret(.text+18364)) < 0 (signed), and falls through when v0(=ret(.text+18364)) >= 0 (signed).
  The `beq` branch at 0x5258 targets 0x514c and is always taken.
  The `bltz` branch at 0x5260 targets 0x5484, is taken when s4(?) < 0 (signed), and falls through when s4(?) >= 0 (signed).
  The `beq` branch at 0x5278 targets 0x514c and is always taken.
  The `beq` branch at 0x5288 targets 0x5390, is taken when a5(?) == a6(=-0x1), and falls through when a5(?) != a6(=-0x1).
  The `beq` branch at 0x529c targets 0x53b0, is taken when a7(?) == t0(=-0x1), and falls through when a7(?) != t0(=-0x1).
  The `beq` branch at 0x52b8 targets 0x53c8, is taken when a2(?) == a3(=-0x1), and falls through when a2(?) != a3(=-0x1).
  The `beq` branch at 0x52c8 targets 0x547c, is taken when a4(?) == 0, and falls through when a4(?) != 0.
  The `beq` branch at 0x5310 targets 0x5474, is taken when v0(?) == 0, and falls through when v0(?) != 0.
  The `beq` branch at 0x531c targets 0x53c0, is taken when v0(?) == t0(=0xf), and falls through when v0(?) != t0(=0xf).
  The `beq` branch at 0x53a0 targets 0x54b8, is taken when (t3(=[a0+135]:1) & 0x2) == 0, and falls through when (t3(=[a0+135]:1) & 0x2) != 0.
  The `bne` branch at 0x53a8 targets 0x52a4, is taken when t8(?) != t9(=-0x1), and falls through when t8(?) == t9(=-0x1).
  The `beq` branch at 0x53b8 targets 0x52b0 and is always taken.
  The `beq` branch at 0x53c0 targets 0x5320 and is always taken.
  The `beq` branch at 0x53d4 targets 0x5424, is taken when at(=0x2) == a0(?), and falls through when at(=0x2) != a0(?).
  The `beq` branch at 0x53dc targets 0x5424, is taken when s8(=0x3) == a0(?), and falls through when s8(=0x3) != a0(?).
  The `beq` branch at 0x53e4 targets 0x5424, is taken when v0(=0x5) == a0(?), and falls through when v0(=0x5) != a0(?).
  The `beq` branch at 0x53ec targets 0x5404, is taken when v1(=0x1) == a0(?), and falls through when v1(=0x1) != a0(?).
  The `beq` branch at 0x53f4 targets 0x5404, is taken when s5(=0x4) == a0(?), and falls through when s5(=0x4) != a0(?).
  The `bne` branch at 0x53fc targets 0x5430, is taken when a2(=0x6) != a0(?), and falls through when a2(=0x6) == a0(?).
  The `bne` branch at 0x5408 targets 0x5438, is taken when a3(=0x1) != a1(=[a0+108]:1), and falls through when a3(=0x1) == a1(=[a0+108]:1).
  The `beq` branch at 0x541c targets 0x5440 and is always taken.
  The `beq` branch at 0x5430 targets 0x5414, is taken when a7(=0x1) == a1(?), and falls through when a7(=0x1) != a1(?).
  The `beq` branch at 0x5440 targets 0x52e4 and is always taken.
  The `beq` branch at 0x544c targets 0x50a8 and is always taken.
  The `beq` branch at 0x5454 targets 0x50c4 and is always taken.
  The `beq` branch at 0x545c targets 0x50e0 and is always taken.
  The `beq` branch at 0x5464 targets 0x50fc and is always taken.
  The `beq` branch at 0x546c targets 0x5118 and is always taken.
  The `beq` branch at 0x5474 targets 0x5320 and is always taken.
  The `beq` branch at 0x547c targets 0x52dc and is always taken.
  The `beq` branch at 0x5498 targets 0x54fc, is taken when v0(=ret(.text+18160)) == t9(=-0x1), and falls through when v0(=ret(.text+18160)) != t9(=-0x1).
  The `beq` branch at 0x54a4 targets 0x5270 and is always taken.
  The `beq` branch at 0x54b0 targets 0x5364 and is always taken.
  The `beq` branch at 0x54c8 targets 0x550c, is taken when (at(=[a0+131]:1) & 0x2) == 0, and falls through when (at(=[a0+131]:1) & 0x2) != 0.
  The `bne` branch at 0x54d0 targets 0x52a4, is taken when v0(?) != v1(=-0x1), and falls through when v0(?) == v1(=-0x1).
  The `beq` branch at 0x54d8 targets 0x53b4 and is always taken.
  The `beq` branch at 0x54e4 targets 0x5258 and is always taken.
  The `beq` branch at 0x54f4 targets 0x5258 and is always taken.
  The `beq` branch at 0x5504 targets 0x5270 and is always taken.
  The `beq` branch at 0x5514 targets 0x5538, is taken when (a2(=[a0+127]:1) & 0x2) == 0, and falls through when (a2(=[a0+127]:1) & 0x2) != 0.
  The `bne` branch at 0x5528 targets 0x52a4, is taken when a3(?) != a4(=-0x1), and falls through when a3(?) == a4(=-0x1).
  The `beq` branch at 0x5530 targets 0x53b4 and is always taken.
  The `beq` branch at 0x5540 targets 0x5570, is taken when (a6(=[a0+123]:1) & 0x2) == 0, and falls through when (a6(=[a0+123]:1) & 0x2) != 0.
  The `bne` branch at 0x555c targets 0x52a4, is taken when t0(?) != t1(=-0x1), and falls through when t0(?) == t1(=-0x1).
  The `beq` branch at 0x5568 targets 0x52b0 and is always taken.
  The `beq` branch at 0x5574 targets 0x5554 and is always taken.
  The return at 0x5388 has v0 = 0x0.

- `av2_sense_timing` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x557c (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x557c-0x561c (160 bytes).
  It occupies 160 bytes.
  The `lw` at 0x5584 loads 4 bytes from a0 (arg0 at entry) +0x10.
  The `jalr` at 0x55a0 calls mvpi2c_read_reg with a0=[a0+16], a1=sym(.data)+2408, a2=-0x2, a3=sym(mvpi2c_read_reg).
  The `beq` branch at 0x55c4 targets 0x55f4, is taken when s0(=a1) == a7(=0x5), and falls through when s0(=a1) != a7(=0x5).
  The `beq` branch at 0x55cc targets 0x55e4, is taken when s0(=a1) == a3(=0x6), and falls through when s0(=a1) != a3(=0x6).
  The `beq` branch at 0x55e4 targets 0x5604, is taken when a4(?) == 0, and falls through when a4(?) != 0.
  The `beq` branch at 0x55ec targets 0x55d8 and is always taken.
  The `beq` branch at 0x55f4 targets 0x5610, is taken when a5(?) == 0, and falls through when a5(?) != 0.
  The `beq` branch at 0x55fc targets 0x55d8 and is always taken.
  The `beq` branch at 0x5608 targets 0x55d8 and is always taken.
  The `beq` branch at 0x5614 targets 0x55d8 and is always taken.
  The return at 0x55dc has v0 = one of -0x1, ?.

- `av2_select_input` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x561c (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x561c-0x5648 (44 bytes).
  It occupies 44 bytes.
  The `beq` branch at 0x5620 targets 0x5640, is taken when a1 == at(=0x5), and falls through when a1 != at(=0x5).
  The `beq` branch at 0x5628 targets 0x5638, is taken when a1 == v0(=0x6), and falls through when a1 != v0(=0x6).
  The return at 0x5630 has v0 = -0x1.
  The return at 0x5638 has v0 = 0x0.
  The return at 0x5640 has v0 = 0x0.

- `av2_select_output` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5648 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5648-0x5660 (24 bytes).
  It occupies 24 bytes.
  The `beq` branch at 0x564c targets 0x5658, is taken when a1 == at(=0x1), and falls through when a1 != at(=0x1).
  The return at 0x5658 has v0 = one of -0x2, 0x0.

- `av2_select_genlock` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5660 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5660-0x5668 (8 bytes).
  It occupies 8 bytes.
  The return at 0x5660 has v0 = 0x0.

- `av2_change_timing` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5668 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5668-0x5670 (8 bytes).
  It occupies 8 bytes.
  The return at 0x5668 has v0 = 0x0.

- `av2_set_control` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5670 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5670-0x5678 (8 bytes).
  It occupies 8 bytes.
  The return at 0x5670 has v0 = 0x0.

- `av2_get_control` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5678 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5678-0x5680 (8 bytes).
  It occupies 8 bytes.
  The return at 0x5678 has v0 = 0x0.

- `mvpav2_probe` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5680 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5680-0x568c (12 bytes).
  It occupies 12 bytes.
  The return at 0x5684 has v0 = sym(.data)+2440.

- `av2_setup` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x568c (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x568c-0x5a58 (972 bytes).
  It occupies 972 bytes.
  The `lbu` at 0x56b0 loads 1 byte from sym(mvp_umba) +0x981.
  2 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x5b, including `sb` at 0x56dc, `sb` at 0x5944.
  The `sb` at 0x56e4 stores 1 byte to a0 (arg0 at entry) +0x5a.
  11 such `sb` accesses store 1 byte to ?, including `sb` at 0x5794, `sb` at 0x5798, `sb` at 0x579c.
  3 such `lw` accesses load 4 bytes from a1 (arg1 at entry) +0x4, including `lw` at 0x5808, `lw` at 0x58d8, `lw` at 0x59d8.
  4 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x61, including `sb` at 0x583c, `sb` at 0x5930, `sb` at 0x5a20.
  4 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x6c, including `sb` at 0x5844, `sb` at 0x5934, `sb` at 0x5a28.
  3 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x6e, including `sb` at 0x585c, `sb` at 0x59f8, `sb` at 0x5a38.
  4 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x6f, including `sb` at 0x5864, `sb` at 0x596c, `sb` at 0x59a4.
  The `sb` at 0x586c stores 1 byte to a0 (arg0 at entry) +0xc.
  The `lbu` at 0x5870 loads 1 byte from a0 (arg0 at entry) +0x6e.
  The `sb` at 0x5878 stores 1 byte to a0 (arg0 at entry) +0x58.
  The `lbu` at 0x5880 loads 1 byte from ?.
  The `sb` at 0x5884 stores 1 byte to a0 (arg0 at entry) +0x59.
  The `sb` at 0x588c stores 1 byte to a0 (arg0 at entry) +0x65.
  The `sb` at 0x5890 stores 1 byte to a0 (arg0 at entry) +0x64.
  The `sb` at 0x5894 stores 1 byte to a0 (arg0 at entry) +0x60.
  The `sb` at 0x5898 stores 1 byte to a0 (arg0 at entry) +0x63.
  The `sb` at 0x58a0 stores 1 byte to a0 (arg0 at entry) +0x62.
  The `lbu` at 0x58b0 loads 1 byte from a0 (arg0 at entry) +0x62.
  The `lbu` at 0x58c4 loads 1 byte from a0 (arg0 at entry) +0x61.
  The `lbu` at 0x591c loads 1 byte from a0 (arg0 at entry) +0x8b.
  2 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x66, including `sb` at 0x594c, `sb` at 0x599c.
  2 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x6d, including `sb` at 0x5968, `sb` at 0x59fc.
  The `lbu` at 0x5974 loads 1 byte from a0 (arg0 at entry) +0x6f.
  2 such `lbu` accesses load 1 byte from a0 (arg0 at entry) +0x6c, including `lbu` at 0x59ec, `lbu` at 0x5a2c.
  The `lbu` at 0x5a0c loads 1 byte from a0 (arg0 at entry) +0x8f.
  The `jalr` at 0x56e8 calls mvpavio_preset_timing with a0=a0 at entry (arg0), a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3).
  The `jalr` at 0x5704 calls mvpavio_preset_input with a0=sym(mvpavio_preset_input), a1=?, a2=?, a3=?.
  The `jalr` at 0x5720 calls mvpavio_preset_output with a0=?, a1=?, a2=sym(mvpavio_preset_output), a3=?, a4=-0x1.
  The `jalr` at 0x5738 calls mvpavio_preset_genlock with a0=?, a1=?, a2=?, a3=sym(mvpavio_preset_genlock).
  The `jalr` at 0x5804 calls mvperrprintf with a0=0x7, a1=sym(.rodata)+3128, a2=[a1+4], a3=?.
  The `jalr` at 0x58d4 calls mvperrprintf with a0=0x7, a1=sym(.rodata)+3128, a2=[a1+4], a3=[a0+97]:1, a4=[a0+98]:1, a5=one of 0x8, 0xf, a6=sym(mvperrprintf).
  The `jalr` at 0x58e4 calls mvpavio_setupoutput with a0=a0 at entry (arg0), a1=?, a2=sym(mvpavio_setupoutput), a3=?.
  The `jalr` at 0x59dc calls mvperrprintf with a0=0x7, a1=sym(.rodata)+3128, a2=[a1+4], a3=?, a5=sym(mvperrprintf).
  The `beq` branch at 0x56cc targets 0x5940, is taken when s3(=-0x1) == at(=[sym(.data)+2433]:1), and falls through when s3(=-0x1) != at(=[sym(.data)+2433]:1).
  The `beq` branch at 0x56f0 targets 0x5978, is taken when v0(=ret(mvpavio_preset_timing)) == s3(=-0x1), and falls through when v0(=ret(mvpavio_preset_timing)) != s3(=-0x1).
  The `beq` branch at 0x570c targets 0x5980, is taken when v0(=ret(mvpavio_preset_input)) == s3(=-0x1), and falls through when v0(=ret(mvpavio_preset_input)) != s3(=-0x1).
  The `beq` branch at 0x5728 targets 0x5988, is taken when v0(=ret(mvpavio_preset_output)) == s3(=-0x1), and falls through when v0(=ret(mvpavio_preset_output)) != s3(=-0x1).
  The `beq` branch at 0x5740 targets 0x5990, is taken when v0(=ret(mvpavio_preset_genlock)) == s3(=-0x1), and falls through when v0(=ret(mvpavio_preset_genlock)) != s3(=-0x1).
  The `beq` branch at 0x578c targets 0x57b0 and is always taken.
  The `beq` branch at 0x57a8 targets 0x5828, is taken when s1(?) >= 0xa (signed), and falls through when s1(?) < 0xa (signed).
  The `beq` branch at 0x57b0 targets 0x57c8, is taken when s1(?) == s6(=0x5), and falls through when s1(?) != s6(=0x5).
  The `bne` branch at 0x57b8 targets 0x5794, is taken when s1(?) != s4(=0x6), and falls through when s1(?) == s4(=0x6).
  The `beq` branch at 0x57c0 targets 0x57d0 and is always taken.
  The `bltz` branch at 0x57d0 targets 0x5814, is taken when s5(?) < 0 (signed), and falls through when s5(?) >= 0 (signed).
  The `beq` branch at 0x580c targets 0x57a0 and is always taken.
  The `beq` branch at 0x5814 targets 0x59a8, is taken when a0(?) == 0, and falls through when a0(?) != 0.
  The `beq` branch at 0x5820 targets 0x57a0 and is always taken.
  The `beq` branch at 0x582c targets 0x591c, is taken when a3(?) == s3(=-0x1), and falls through when a3(?) != s3(=-0x1).
  The `beq` branch at 0x5838 targets 0x5934, is taken when s8(?) == s3(=-0x1), and falls through when s8(?) != s3(=-0x1).
  The `beq` branch at 0x584c targets 0x5950, is taken when a1(?) == s3(=-0x1), and falls through when a1(?) != s3(=-0x1).
  The `beq` branch at 0x5858 targets 0x59a0, is taken when a2(?) == 0, and falls through when a2(?) != 0.
  The `beq` branch at 0x589c targets 0x5998, is taken when v0(?) == 0, and falls through when v0(?) != 0.
  The `beq` branch at 0x58a8 targets 0x5948, is taken when v0(?) == a5(=0xf), and falls through when v0(?) != a5(=0xf).
  The `beq` branch at 0x5924 targets 0x5a0c, is taken when (a3(=[a0+139]:1) & 0x2) == 0, and falls through when (a3(=[a0+139]:1) & 0x2) != 0.
  The `bne` branch at 0x592c targets 0x5840, is taken when s8(?) != s3(=-0x1), and falls through when s8(?) == s3(=-0x1).
  The `beq` branch at 0x5938 targets 0x5848 and is always taken.
  The `beq` branch at 0x5940 targets 0x58f4 and is always taken.
  The `beq` branch at 0x5948 targets 0x58ac and is always taken.
  The `beq` branch at 0x5950 targets 0x5a2c, is taken when s6(=0x5) == a0(?), and falls through when s6(=0x5) != a0(?).
  The `beq` branch at 0x5958 targets 0x59ec, is taken when s4(=0x6) == a0(?), and falls through when s4(=0x6) != a0(?).
  The `beq` branch at 0x5960 targets 0x59fc, is taken when a4(=0x1) == a3(?), and falls through when a4(=0x1) != a3(?).
  The `beq` branch at 0x5970 targets 0x5870 and is always taken.
  The `beq` branch at 0x5978 targets 0x56fc and is always taken.
  The `beq` branch at 0x5980 targets 0x5718 and is always taken.
  The `beq` branch at 0x5988 targets 0x5730 and is always taken.
  The `beq` branch at 0x5990 targets 0x574c and is always taken.
  The `beq` branch at 0x5998 targets 0x58ac and is always taken.
  The `beq` branch at 0x59a0 targets 0x586c and is always taken.
  The `beq` branch at 0x59e4 targets 0x57a0 and is always taken.
  The `bne` branch at 0x59f4 targets 0x5968, is taken when a4(=0x1) != a3(=[a0+108]:1), and falls through when a4(=0x1) == a3(=[a0+108]:1).
  The `beq` branch at 0x5a04 targets 0x5970 and is always taken.
  The `beq` branch at 0x5a14 targets 0x5a3c, is taken when (a7(=[a0+143]:1) & 0x2) == 0, and falls through when (a7(=[a0+143]:1) & 0x2) != 0.
  The `bne` branch at 0x5a1c targets 0x5840, is taken when s8(?) != s3(=-0x1), and falls through when s8(?) == s3(=-0x1).
  The `beq` branch at 0x5a24 targets 0x5938 and is always taken.
  The `beq` branch at 0x5a34 targets 0x5960 and is always taken.
  The `bne` branch at 0x5a40 targets 0x5840, is taken when s8(?) != s3(=-0x1), and falls through when s8(?) == s3(=-0x1).
  The `beq` branch at 0x5a50 targets 0x5848 and is always taken.
  The return at 0x5914 has v0 = 0x0.

- `mvpavio_setup` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5a58 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5a58-0x5a90 (56 bytes).
  It occupies 56 bytes.
  The `lw` at 0x5a74 loads 4 bytes from a1 (arg1 at entry) +0x14.
  The `lw` at 0x5a78 loads 4 bytes from [a1+20] +0x0.
  The `jalr` at 0x5a7c calls (unknown callee) with a0=a0 at entry (arg0), a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3), a4=-0x1.
  The `bne` branch at 0x5a60 targets 0x5a74, is taken when a1 != 0, and falls through when a1 == 0.
  The `beq` branch at 0x5a88 targets 0x5a68 and is always taken.
  The return at 0x5a6c has v0 = one of -0x1, ret(?).

- `mvpavio_select_input` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5a90 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5a90-0x5acc (60 bytes).
  It occupies 60 bytes.
  The `lw` at 0x5a90 loads 4 bytes from a0 (arg0 at entry) +0x14.
  The `lw` at 0x5ab0 loads 4 bytes from [a0+20] +0x14.
  The `lw` at 0x5ab4 loads 4 bytes from [[a0+20]+20] +0x4.
  The `jalr` at 0x5ab8 calls (unknown callee) with a0=[a0+20], a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3), a4=-0x1.
  The `bne` branch at 0x5a9c targets 0x5ab0, is taken when v0(=[a0+20]) != 0, and falls through when v0(=[a0+20]) == 0.
  The `beq` branch at 0x5ac4 targets 0x5aa4 and is always taken.
  The return at 0x5aa8 has v0 = one of -0x1, ret(?).

- `mvpavio_select_genlock` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5acc (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5acc-0x5b08 (60 bytes).
  It occupies 60 bytes.
  The `lw` at 0x5acc loads 4 bytes from a0 (arg0 at entry) +0x14.
  The `lw` at 0x5aec loads 4 bytes from [a0+20] +0x14.
  The `lw` at 0x5af0 loads 4 bytes from [[a0+20]+20] +0xc.
  The `jalr` at 0x5af4 calls (unknown callee) with a0=[a0+20], a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3), a5=-0x1.
  The `bne` branch at 0x5ad8 targets 0x5aec, is taken when v0(=[a0+20]) != 0, and falls through when v0(=[a0+20]) == 0.
  The `beq` branch at 0x5b00 targets 0x5ae0 and is always taken.
  The return at 0x5ae4 has v0 = one of -0x1, ret(?).

- `mvpavio_select_output` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5b08 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5b08-0x5b44 (60 bytes).
  It occupies 60 bytes.
  The `lw` at 0x5b08 loads 4 bytes from a0 (arg0 at entry) +0x14.
  The `lw` at 0x5b28 loads 4 bytes from [a0+20] +0x14.
  The `lw` at 0x5b2c loads 4 bytes from [[a0+20]+20] +0x8.
  The `jalr` at 0x5b30 calls (unknown callee) with a0=[a0+20], a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3), a4=-0x1.
  The `bne` branch at 0x5b14 targets 0x5b28, is taken when v0(=[a0+20]) != 0, and falls through when v0(=[a0+20]) == 0.
  The `beq` branch at 0x5b3c targets 0x5b1c and is always taken.
  The return at 0x5b20 has v0 = one of -0x1, ret(?).

- `mvpavio_sense_timing` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5b44 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5b44-0x5b80 (60 bytes).
  It occupies 60 bytes.
  The `lw` at 0x5b44 loads 4 bytes from a0 (arg0 at entry) +0x14.
  The `lw` at 0x5b64 loads 4 bytes from [a0+20] +0x14.
  The `lw` at 0x5b68 loads 4 bytes from [[a0+20]+20] +0x10.
  The `jalr` at 0x5b6c calls (unknown callee) with a0=[a0+20], a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3).
  The `bne` branch at 0x5b4c targets 0x5b64, is taken when v0(=[a0+20]) != 0, and falls through when v0(=[a0+20]) == 0.
  The `beq` branch at 0x5b78 targets 0x5b58 and is always taken.
  The return at 0x5b5c has v0 = one of 0x0, ret(?).

- `mvpavio_change_timing` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5b80 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5b80-0x5bbc (60 bytes).
  It occupies 60 bytes.
  The `lw` at 0x5b80 loads 4 bytes from a0 (arg0 at entry) +0x14.
  The `lw` at 0x5ba0 loads 4 bytes from [a0+20] +0x14.
  The `lw` at 0x5ba4 loads 4 bytes from [[a0+20]+20] +0x14.
  The `jalr` at 0x5ba8 calls (unknown callee) with a0=[a0+20], a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3), a5=-0x1.
  The `bne` branch at 0x5b8c targets 0x5ba0, is taken when v0(=[a0+20]) != 0, and falls through when v0(=[a0+20]) == 0.
  The `beq` branch at 0x5bb4 targets 0x5b94 and is always taken.
  The return at 0x5b98 has v0 = one of -0x1, ret(?).

- `showvalue` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5bbc (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5bbc-0x5cac (240 bytes).
  It occupies 240 bytes.
  The `lw` at 0x5bd0 loads 4 bytes from sym(mvp_umba) +0x9d0.
  The `sb` at 0x5bdc stores 1 byte to sym(mvptransfer_stats) +0xd8.
  The `sb` at 0x5be4 stores 1 byte to sym(mvptransfer_stats) +0xd9.
  2 such `lbu` accesses load 1 byte from table(sym(.rodata)+4320) +0x0, including `lbu` at 0x5bf4, `lbu` at 0x5c0c.
  The `sb` at 0x5c00 stores 1 byte to sym(mvptransfer_stats) +0xda.
  The `sb` at 0x5c18 stores 1 byte to sym(mvptransfer_stats) +0xdc.
  The `sb` at 0x5c24 stores 1 byte to sym(mvptransfer_stats) +0xdb.
  2 such `sb` accesses store 1 byte to sym(mvptransfer_stats) +0xbf, including `sb` at 0x5c40, `sb` at 0x5c8c.
  The `lbu` at 0x5c64 loads 1 byte from a0 (arg0 at entry) +0xc.
  2 such `sb` accesses store 1 byte to sym(mvptransfer_stats) +0xc0, including `sb` at 0x5c90, `sb` at 0x5ca8.
  The `sb` at 0x5c9c stores 1 byte to sym(mvptransfer_stats) +0xc1.
  The `beq` branch at 0x5c20 targets 0x5c50 and is always taken.
  The `beq` branch at 0x5c34 targets 0x5c40, is taken when (a5(?) & a1) == 0, and falls through when (a5(?) & a1) != 0.
  The `beq` branch at 0x5c48 targets 0x5c9c, is taken when t0(?) == 0, and falls through when t0(?) != 0.
  The `beq` branch at 0x5c50 targets 0x5c90, is taken when a4(?) == t2(=0x4), and falls through when a4(?) != t2(=0x4).
  The `beq` branch at 0x5c5c targets 0x5c28, is taken when a0 == 0, and falls through when a0 != 0.
  The `bne` branch at 0x5c6c targets 0x5c28, is taken when (a5(?) & v1(=[a0+12]:1)) != 0, and falls through when (a5(?) & v1(=[a0+12]:1)) == 0.
  The `beq` branch at 0x5c7c targets 0x5c88, is taken when a2(?) == 0, and falls through when a2(?) != 0.
  The `beq` branch at 0x5c88 targets 0x5c44 and is always taken.
  The `beq` branch at 0x5c94 targets 0x5c54 and is always taken.
  The return at 0x5ca4 has v0 = sym(mvpi2c_default_avb).

- `mvpavio_i2c_chip` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5cac (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5cac-0x5d30 (132 bytes).
  It occupies 132 bytes.
  The `lw` at 0x5cc0 loads 4 bytes from sym(mvptransfer_stats) +0xc0.
  The `lbu` at 0x5ccc loads 1 byte from [sym(mvpi2c_default_avb)] +0xa.
  The `lw` at 0x5cdc loads 4 bytes from ?.
  The `lh` at 0x5ce0 loads 2 bytes from ?.
  The `lbu` at 0x5cf0 loads 1 byte from ?.
  The `jalr` at 0x5d18 calls qprintf with a0=sym(.rodata)+3312, a1=a1 at entry (arg1), a2=sym(qprintf), a3=a3 at entry (arg3).
  The `beq` branch at 0x5cb4 targets 0x5d04, is taken when a1 == 0, and falls through when a1 != 0.
  The `beq` branch at 0x5cc4 targets 0x5d04, is taken when a4(=[sym(mvpi2c_default_avb)]) == 0, and falls through when a4(=[sym(mvpi2c_default_avb)]) != 0.
  The `blez` branch at 0x5cd0 targets 0x5d04, is taken when a7(=[[sym(mvpi2c_default_avb)]+10]:1) <= 0 (signed), and falls through when a7(=[[sym(mvpi2c_default_avb)]+10]:1) > 0 (signed).
  The `beq` branch at 0x5ce8 targets 0x5d28, is taken when at(?) == a1, and falls through when at(?) != a1.
  The `beq` branch at 0x5cf4 targets 0x5d28, is taken when v1(?) == t0(?), and falls through when v1(?) != t0(?).
  The `bne` branch at 0x5cfc targets 0x5cdc, is taken when a6(?) != 0, and falls through when a6(?) == 0.
  The `beq` branch at 0x5d04 targets 0x5d20, is taken when a2 == 0, and falls through when a2 != 0.
  The return at 0x5d28 has v0 = one of ?, 0x0.

- `mvpavio_setupoutput` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5d30 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5d30-0x5e30 (256 bytes).
  It occupies 256 bytes.
  2 such `lbu` accesses load 1 byte from a0 (arg0 at entry) +0x62, including `lbu` at 0x5d4c, `lbu` at 0x5de0.
  6 such `sb` accesses store 1 byte to ?, including `sb` at 0x5d50, `sb` at 0x5d58, `sb` at 0x5d60.
  2 such `lbu` accesses load 1 byte from a0 (arg0 at entry) +0x63, including `lbu` at 0x5d54, `lbu` at 0x5de8.
  2 such `lbu` accesses load 1 byte from a0 (arg0 at entry) +0x60, including `lbu` at 0x5d5c, `lbu` at 0x5df0.
  2 such `lbu` accesses load 1 byte from a0 (arg0 at entry) +0x9c, including `lbu` at 0x5dc4, `lbu` at 0x5e04.
  2 such `sb` accesses store 1 byte to a0 (arg0 at entry) +0x98, including `sb` at 0x5ddc, `sb` at 0x5e1c.
  The `beq` branch at 0x5d44 targets 0x5d74 and is always taken.
  The `beq` branch at 0x5d6c targets 0x5dfc, is taken when a2(?) >= 0xb (signed), and falls through when a2(?) < 0xb (signed).
  The `beq` branch at 0x5d74 targets 0x5de0, is taken when a2(?) == a4(=0x7), and falls through when a2(?) != a4(=0x7).
  The `beq` branch at 0x5d7c targets 0x5de0, is taken when a2(?) == a5(=0x8), and falls through when a2(?) != a5(=0x8).
  The `beq` branch at 0x5d84 targets 0x5de0, is taken when a2(?) == a6(=0xa), and falls through when a2(?) != a6(=0xa).
  The `beq` branch at 0x5d8c targets 0x5e04, is taken when a2(?) == a7(=0x9), and falls through when a2(?) != a7(=0x9).
  The `beq` branch at 0x5d9c targets 0x5dfc, is taken when a2(?) >= 0xb (signed), and falls through when a2(?) < 0xb (signed).
  The `beq` branch at 0x5da4 targets 0x5d4c, is taken when a2(?) == a4(=0x7), and falls through when a2(?) != a4(=0x7).
  The `beq` branch at 0x5dac targets 0x5d4c, is taken when a2(?) == a5(=0x8), and falls through when a2(?) != a5(=0x8).
  The `beq` branch at 0x5db4 targets 0x5d4c, is taken when a2(?) == a6(=0xa), and falls through when a2(?) != a6(=0xa).
  The `bne` branch at 0x5dbc targets 0x5d64, is taken when a2(?) != a7(=0x9), and falls through when a2(?) == a7(=0x9).
  The `beq` branch at 0x5dcc targets 0x5e28, is taken when (t1(=[a0+156]:1) & 0x1) == 0, and falls through when (t1(=[a0+156]:1) & 0x1) != 0.
  The `beq` branch at 0x5dd8 targets 0x5d64 and is always taken.
  The `beq` branch at 0x5df4 targets 0x5d94 and is always taken.
  The `beq` branch at 0x5e0c targets 0x5e20, is taken when (t9(=[a0+156]:1) & 0x1) == 0, and falls through when (t9(=[a0+156]:1) & 0x1) != 0.
  The `beq` branch at 0x5e18 targets 0x5d94 and is always taken.
  The `beq` branch at 0x5e20 targets 0x5e18 and is always taken.
  The `beq` branch at 0x5e28 targets 0x5dd8 and is always taken.
  The return at 0x5dfc has v0 = ?.

- `mvpavio_preset_status` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5e30 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5e30-0x5edc (172 bytes).
  It occupies 172 bytes.
  The `lw` at 0x5e78 loads 4 bytes from sym(mvp_umba) +0x9d4.
  The `jalr` at 0x5e4c calls is_specified with a0=sym(arg_videostatus), a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3).
  The `jalr` at 0x5e7c calls mvperrprintf with a0=0x7, a1=sym(.rodata)+4344, a2=sym(.rodata)+3312, a3=sym(arg_videostatus).
  The `jalr` at 0x5e90 calls strcasecmp with a0=sym(arg_videostatus), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x5ea8 calls strcasecmp with a0=sym(arg_videostatus), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `beq` branch at 0x5e54 targets 0x5eb4, is taken when v0(=ret(is_specified)) == 0, and falls through when v0(=ret(is_specified)) != 0.
  The `beq` branch at 0x5e98 targets 0x5ecc, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x5eb0 targets 0x5ed4, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x5ecc targets 0x5eb8 and is always taken.
  The `beq` branch at 0x5ed4 targets 0x5eb8 and is always taken.
  The return at 0x5ec4 has v0 = one of -0x1, 0x1.

- `mvpavio_preset_timing` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5edc (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5edc-0x5fa8 (204 bytes).
  It occupies 204 bytes.
  The `lw` at 0x5f24 loads 4 bytes from sym(mvp_umba) +0x9d4.
  The `jalr` at 0x5ef8 calls is_specified with a0=sym(arg_videotiming), a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3).
  The `jalr` at 0x5f28 calls mvperrprintf with a0=0x7, a1=sym(.rodata)+4344, a2=sym(.rodata)+3312, a3=sym(arg_videotiming).
  The `jalr` at 0x5f3c calls strcasecmp with a0=sym(arg_videotiming), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x5f54 calls strcasecmp with a0=sym(arg_videotiming), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x5f98 calls cmn_err with a0=0x6, a1=sym(.rodata)+3312, a2=sym(arg_videotiming), a3=?.
  The `beq` branch at 0x5f00 targets 0x5f78, is taken when v0(=ret(is_specified)) == 0, and falls through when v0(=ret(is_specified)) != 0.
  The `beq` branch at 0x5f44 targets 0x5f80, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `bne` branch at 0x5f5c targets 0x5f88, is taken when v0(=ret(strcasecmp)) != 0, and falls through when v0(=ret(strcasecmp)) == 0.
  The `beq` branch at 0x5f78 targets 0x5f64 and is always taken.
  The `beq` branch at 0x5f80 targets 0x5f64 and is always taken.
  The `beq` branch at 0x5fa0 targets 0x5f64 and is always taken.
  The return at 0x5f70 has v0 = one of -0x1, 0x2, 0x3.

- `mvpavio_preset_input` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x5fa8 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x5fa8-0x60ec (324 bytes).
  It occupies 324 bytes.
  The `lw` at 0x5ff4 loads 4 bytes from sym(mvp_umba) +0x9d4.
  The `jalr` at 0x5fc4 calls is_specified with a0=sym(arg_videoinput), a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3).
  The `jalr` at 0x5ff8 calls mvperrprintf with a0=0x7, a1=sym(.rodata)+4344, a2=sym(.rodata)+3312, a3=sym(arg_videoinput).
  The `jalr` at 0x600c calls strcasecmp with a0=sym(arg_videoinput), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x601c calls strcasecmp with a0=sym(arg_videoinput), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x602c calls strcasecmp with a0=sym(arg_videoinput), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x603c calls strcasecmp with a0=sym(arg_videoinput), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x604c calls strcasecmp with a0=sym(arg_videoinput), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x605c calls strcasecmp with a0=sym(arg_videoinput), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x606c calls strcasecmp with a0=sym(arg_videoinput), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x60dc calls cmn_err with a0=0x6, a1=sym(.rodata)+3312, a2=sym(arg_videoinput), a3=?.
  The `beq` branch at 0x5fd0 targets 0x6084, is taken when v0(=ret(is_specified)) == 0, and falls through when v0(=ret(is_specified)) != 0.
  The `beq` branch at 0x6014 targets 0x60a0, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x6024 targets 0x60a8, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x6034 targets 0x60b0, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x6044 targets 0x60b8, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x6054 targets 0x60c0, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x6064 targets 0x60c8, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `bne` branch at 0x6074 targets 0x60d0, is taken when v0(=ret(strcasecmp)) != 0, and falls through when v0(=ret(strcasecmp)) == 0.
  The `beq` branch at 0x607c targets 0x6088 and is always taken.
  The `beq` branch at 0x60a0 targets 0x6088 and is always taken.
  The `beq` branch at 0x60a8 targets 0x6088 and is always taken.
  The `beq` branch at 0x60b0 targets 0x6088 and is always taken.
  The `beq` branch at 0x60b8 targets 0x6088 and is always taken.
  The `beq` branch at 0x60c0 targets 0x6088 and is always taken.
  The `beq` branch at 0x60c8 targets 0x6088 and is always taken.
  The `beq` branch at 0x60e4 targets 0x6088 and is always taken.
  The return at 0x6098 has v0 = one of 0x6, -0x1, 0x2, 0x3, 0x4, 0x1, 0x7, 0x5.

- `mvpavio_preset_output` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x60ec (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x60ec-0x61d0 (228 bytes).
  It occupies 228 bytes.
  The `lw` at 0x6138 loads 4 bytes from sym(mvp_umba) +0x9d4.
  The `jalr` at 0x6108 calls is_specified with a0=sym(arg_videooutput), a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3).
  The `jalr` at 0x613c calls mvperrprintf with a0=0x7, a1=sym(.rodata)+4344, a2=sym(.rodata)+3312, a3=sym(arg_videooutput).
  The `jalr` at 0x6150 calls strcasecmp with a0=sym(arg_videooutput), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x6160 calls strcasecmp with a0=sym(arg_videooutput), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x6170 calls strcasecmp with a0=sym(arg_videooutput), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x61c0 calls cmn_err with a0=0x6, a1=sym(.rodata)+3312, a2=sym(arg_videooutput), a3=?.
  The `beq` branch at 0x6114 targets 0x619c, is taken when v0(=ret(is_specified)) == 0, and falls through when v0(=ret(is_specified)) != 0.
  The `beq` branch at 0x6158 targets 0x61a4, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x6168 targets 0x61ac, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `bne` branch at 0x6178 targets 0x61b4, is taken when v0(=ret(strcasecmp)) != 0, and falls through when v0(=ret(strcasecmp)) == 0.
  The `beq` branch at 0x619c targets 0x6184 and is always taken.
  The `beq` branch at 0x61a4 targets 0x6184 and is always taken.
  The `beq` branch at 0x61ac targets 0x6184 and is always taken.
  The `beq` branch at 0x61c8 targets 0x6184 and is always taken.
  The return at 0x6194 has v0 = one of -0x1, 0x0, 0x1, 0x2.

- `mvpavio_preset_genlock` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x61d0 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x61d0-0x62fc (300 bytes).
  It occupies 300 bytes.
  The `lw` at 0x621c loads 4 bytes from sym(mvp_umba) +0x9d4.
  The `jalr` at 0x61ec calls is_specified with a0=sym(arg_videogenlock), a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3).
  The `jalr` at 0x6220 calls mvperrprintf with a0=0x7, a1=sym(.rodata)+4344, a2=sym(.rodata)+3312, a3=sym(arg_videogenlock).
  The `jalr` at 0x6234 calls strcasecmp with a0=sym(arg_videogenlock), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x6244 calls strcasecmp with a0=sym(arg_videogenlock), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x6254 calls strcasecmp with a0=sym(arg_videogenlock), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x6264 calls strcasecmp with a0=sym(arg_videogenlock), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x6274 calls strcasecmp with a0=sym(arg_videogenlock), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x6284 calls strcasecmp with a0=sym(arg_videogenlock), a1=sym(.rodata)+3312, a2=?, a3=?.
  The `jalr` at 0x62ec calls cmn_err with a0=0x6, a1=sym(.rodata)+3312, a2=sym(arg_videogenlock), a3=?.
  The `beq` branch at 0x61f8 targets 0x62b0, is taken when v0(=ret(is_specified)) == 0, and falls through when v0(=ret(is_specified)) != 0.
  The `beq` branch at 0x623c targets 0x62b8, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x624c targets 0x62c0, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x625c targets 0x62c8, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x626c targets 0x62d0, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `beq` branch at 0x627c targets 0x62d8, is taken when v0(=ret(strcasecmp)) == 0, and falls through when v0(=ret(strcasecmp)) != 0.
  The `bne` branch at 0x628c targets 0x62e0, is taken when v0(=ret(strcasecmp)) != 0, and falls through when v0(=ret(strcasecmp)) == 0.
  The `beq` branch at 0x62b0 targets 0x6298 and is always taken.
  The `beq` branch at 0x62b8 targets 0x6298 and is always taken.
  The `beq` branch at 0x62c0 targets 0x6298 and is always taken.
  The `beq` branch at 0x62c8 targets 0x6298 and is always taken.
  The `beq` branch at 0x62d0 targets 0x6298 and is always taken.
  The `beq` branch at 0x62d8 targets 0x6298 and is always taken.
  The `beq` branch at 0x62f4 targets 0x6298 and is always taken.
  The return at 0x62a8 has v0 = one of 0x3, -0x1, 0x0, 0x1, 0x2.

- `mvpavio_setnoav` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x62fc (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x62fc-0x6388 (140 bytes).
  It occupies 140 bytes.
  The `sb` at 0x631c stores 1 byte to a0 (arg0 at entry) +0x61.
  The `sb` at 0x6320 stores 1 byte to a0 (arg0 at entry) +0x58.
  The `sb` at 0x6324 stores 1 byte to a0 (arg0 at entry) +0x6c.
  The `sb` at 0x6328 stores 1 byte to a0 (arg0 at entry) +0x6f.
  The `sb` at 0x6330 stores 1 byte to a0 (arg0 at entry) +0x6e.
  The `sb` at 0x6338 stores 1 byte to a0 (arg0 at entry) +0x6d.
  The `sb` at 0x633c stores 1 byte to a0 (arg0 at entry) +0x66.
  The `sb` at 0x6340 stores 1 byte to a0 (arg0 at entry) +0x59.
  The `sb` at 0x6348 stores 1 byte to a0 (arg0 at entry) +0x65.
  The `sb` at 0x634c stores 1 byte to a0 (arg0 at entry) +0x64.
  The `sb` at 0x6358 stores 1 byte to a0 (arg0 at entry) +0x60.
  The `sb` at 0x6360 stores 1 byte to a0 (arg0 at entry) +0x63.
  The `sb` at 0x636c stores 1 byte to a0 (arg0 at entry) +0x62.
  The `jalr` at 0x6310 calls mvpavio_preset_timing with a0=a0 at entry (arg0), a1=a1 at entry (arg1), a2=a2 at entry (arg2), a3=a3 at entry (arg3).
  The `jalr` at 0x6368 calls mvpavio_setupoutput with a0=a0 at entry (arg0), a1=sym(mvpavio_setupoutput), a2=0x4, a3=?.
  The `beq` branch at 0x6334 targets 0x6380, is taken when v0(=ret(mvpavio_preset_timing)) == v1(=-0x1), and falls through when v0(=ret(mvpavio_preset_timing)) != v1(=-0x1).
  The `beq` branch at 0x6380 targets 0x633c and is always taken.
  The return at 0x6378 has v0 = ret(mvpavio_setupoutput).

- `mvpavio_i2c_reg` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x6388 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x6388-0x63fc (116 bytes).
  It occupies 116 bytes.
  The `lbu` at 0x6394 loads 1 byte from a0 (arg0 at entry) +0xf.
  The `lbu` at 0x6398 loads 1 byte from a0 (arg0 at entry) +0x10.
  The `lw` at 0x63a4 loads 4 bytes from a0 (arg0 at entry) +0x1c.
  The `lbu` at 0x63ac loads 1 byte from ?.
  The `lw` at 0x63d0 loads 4 bytes from a0 (arg0 at entry) +0x8.
  The `lw` at 0x63d8 loads 4 bytes from a0 (arg0 at entry) +0x4.
  The `lh` at 0x63e0 loads 2 bytes from a0 (arg0 at entry) +0xc.
  The `jalr` at 0x63e4 calls qprintf with a0=sym(.rodata)+3736, a1=a1 at entry (arg1), a2=[a0+12]:2, a3=[a0+4], a4=[a0+8], a5=sym(qprintf), a7=[a0+16]:1.
  The `beq` branch at 0x638c targets 0x63f0, is taken when a0 == 0, and falls through when a0 != 0.
  The `bne` branch at 0x63a0 targets 0x63c4, is taken when a7(=[a0+16]:1) < a5(=[a0+15]:1) (signed), and falls through when a7(=[a0+16]:1) >= a5(=[a0+15]:1) (signed).
  The `beq` branch at 0x63b4 targets 0x63f4, is taken when a1 == v1(?), and falls through when a1 != v1(?).
  The `beq` branch at 0x63bc targets 0x63a8, is taken when a6(?) == 0, and falls through when a6(?) != 0.
  The `beq` branch at 0x63c4 targets 0x63f0, is taken when a2 == 0, and falls through when a2 != 0.
  The return at 0x63f4 has v0 = one of ?, 0x0.

- `mvpavio_unki2c_chipreg` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x63fc (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x63fc-0x6440 (68 bytes).
  It occupies 68 bytes.
  The `sb` at 0x6408 stores 1 byte to sym(mvptransfer_stats) +0xd5.
  The `sb` at 0x640c stores 1 byte to sym(mvptransfer_stats) +0xd2.
  The `sb` at 0x6410 stores 1 byte to sym(mvptransfer_stats) +0xd1.
  The `sb` at 0x6418 stores 1 byte to sym(mvptransfer_stats) +0xd0.
  The `sb` at 0x6424 stores 1 byte to sym(mvptransfer_stats) +0xd4.
  The `sw` at 0x642c stores 4 bytes to sym(mvptransfer_stats) +0xcc.
  The `sw` at 0x643c stores 4 bytes to sym(mvptransfer_stats) +0xc8.
  The return at 0x6438 has v0 = sym(mvpi2c_default_avb).

- `mvpavio_i2c_get` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x6440 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x6440-0x65b8 (376 bytes).
  It occupies 376 bytes.
  The `lw` at 0x64f4 loads 4 bytes from a0 (arg0 at entry) +0x10.
  The `lh` at 0x6520 loads 2 bytes from ret(mvpavio_i2c_chip) +0xc.
  2 such `lw` accesses load 4 bytes from ret(mvpavio_i2c_chip) +0x8, including `lw` at 0x6528, `lw` at 0x6578.
  The `lw` at 0x653c loads 4 bytes from ret(mvpavio_i2c_chip) +0x0.
  The `lw` at 0x6550 loads 4 bytes from [ret(mvpavio_i2c_chip)] +0x10.
  The `lbu` at 0x6570 loads 1 byte from ?.
  2 such `lw` accesses load 4 bytes from ?, including `lw` at 0x6584, `lw` at 0x658c.
  The `jalr` at 0x6468 calls mvpavio_i2c_chip with a0=a0 at entry (arg0), a1=a1 at entry (arg1), a2=a3 at entry (arg3), a3=a3 at entry (arg3).
  The `jalr` at 0x6490 calls mvpavio_i2c_reg with a0=ret(mvpavio_i2c_chip), a1=a2 at entry (arg2), a2=a3 at entry (arg3), a3=?.
  The `jalr` at 0x64f0 calls mvpi2c_read_reg with a0=[a0+16], a1=ret(mvpavio_i2c_chip), a2=-0x2, a3=sym(mvpi2c_read_reg).
  The `jalr` at 0x650c calls .text+23484 with a0=0x0, a1=?, a2=?, a3=?, a4=sym(showvalue).
  The `jalr` at 0x652c calls qprintf with a0=sym(.rodata)+3808, a1=[ret(mvpavio_i2c_chip)+12]:2, a2=[ret(mvpavio_i2c_chip)+8], a3=ret(.text+23484), a4=sym(qprintf).
  The `jalr` at 0x654c calls mvpi2c_read_reg with a0=[[ret(mvpavio_i2c_chip)]+16], a1=ret(mvpavio_i2c_chip), a2=?, a3=sym(mvpi2c_read_reg).
  The `jalr` at 0x6568 calls .text+23484 with a0=?, a1=?, a2=?, a3=?, a4=sym(showvalue).
  The `jalr` at 0x6590 calls qprintf with a0=sym(.rodata)+3832, a1=?, a2=[ret(mvpavio_i2c_chip)+8], a3=?, a5=ret(.text+23484), a6=sym(qprintf).
  The `jalr` at 0x65a8 calls .text+25596 with a0=a2 at entry (arg2), a1=?, a2=?, a3=?, a7=sym(mvpavio_unki2c_chipreg).
  The `beq` branch at 0x6478 targets 0x64dc, is taken when s1(=a2) == v0(=-0x2), and falls through when s1(=a2) != v0(=-0x2).
  The `beq` branch at 0x6498 targets 0x65a0, is taken when v0(=ret(mvpavio_i2c_reg)) == 0, and falls through when v0(=ret(mvpavio_i2c_reg)) != 0.
  The `beq` branch at 0x64a0 targets 0x64d4, is taken when s0(=ret(mvpavio_i2c_chip)) == 0, and falls through when s0(=ret(mvpavio_i2c_chip)) != 0.
  The `bne` branch at 0x64a8 targets 0x653c, is taken when s2(?) != 0, and falls through when s2(?) == 0.
  The `beq` branch at 0x64d4 targets 0x64b4 and is always taken.
  The `beq` branch at 0x64f8 targets 0x6534, is taken when s3(=a3) == 0, and falls through when s3(=a3) != 0.
  The `beq` branch at 0x6534 targets 0x64b4 and is always taken.
  The `beq` branch at 0x6554 targets 0x64b4, is taken when s3(=a3) == 0, and falls through when s3(=a3) != 0.
  The `beq` branch at 0x6598 targets 0x64b4 and is always taken.
  The `beq` branch at 0x65b0 targets 0x64a0 and is always taken.
  The return at 0x64cc has v0 = ?.

- `mvpavio_i2c_put` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x65b8 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x65b8-0x66b0 (248 bytes).
  It occupies 248 bytes.
  The `lbu` at 0x6634 loads 1 byte from ret(mvpavio_i2c_reg) +0x8.
  The `lw` at 0x663c loads 4 bytes from ret(mvpavio_i2c_chip) +0x8.
  The `lw` at 0x6648 loads 4 bytes from ret(mvpavio_i2c_reg) +0x0.
  The `lw` at 0x6650 loads 4 bytes from ret(mvpavio_i2c_reg) +0x4.
  The `lw` at 0x667c loads 4 bytes from a0 (arg0 at entry) +0x10.
  The `jalr` at 0x65e8 calls mvpavio_i2c_chip with a0=a0 at entry (arg0), a1=a1 at entry (arg1), a2=a4 at entry (arg4), a3=a3 at entry (arg3).
  The `jalr` at 0x6604 calls mvpavio_i2c_reg with a0=ret(mvpavio_i2c_chip), a1=a2 at entry (arg2), a2=a4 at entry (arg4), a3=?.
  The `jalr` at 0x662c calls .text+23484 with a0=ret(mvpavio_i2c_reg), a1=a3 at entry (arg3), a2=?, a3=?.
  The `jalr` at 0x6654 calls qprintf with a0=sym(.rodata)+3832, a1=[ret(mvpavio_i2c_reg)+8]:1, a2=[ret(mvpavio_i2c_chip)+8], a3=[ret(mvpavio_i2c_reg)], a4=[ret(mvpavio_i2c_reg)+4], a5=ret(.text+23484), a6=sym(qprintf).
  The `jalr` at 0x6678 calls mvpi2c_write_reg with a0=[a0+16], a1=ret(mvpavio_i2c_chip), a2=ret(mvpavio_i2c_reg), a3=?, a4=0x1, a5=sym(mvpi2c_write_reg).
  The `beq` branch at 0x660c targets 0x6688, is taken when s1(=ret(mvpavio_i2c_chip)) == 0, and falls through when s1(=ret(mvpavio_i2c_chip)) != 0.
  The `beq` branch at 0x6614 targets 0x6688, is taken when v0(=ret(mvpavio_i2c_reg)) == 0, and falls through when v0(=ret(mvpavio_i2c_reg)) != 0.
  The `beq` branch at 0x661c targets 0x665c, is taken when s2(=a4) == 0, and falls through when s2(=a4) != 0.
  The `bltz` branch at 0x6680 targets 0x66a8, is taken when v0(=ret(mvpi2c_write_reg)) < 0 (signed), and falls through when v0(=ret(mvpi2c_write_reg)) >= 0 (signed).
  The `beq` branch at 0x66a8 targets 0x6690 and is always taken.
  The return at 0x66a0 has v0 = one of 0x0, ret(mvpi2c_write_reg).

- `mvpavio_i2c_change` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x66b0 (n32).
  Evidence grade: inferred.
  Exact binary: `IP32/usr/cpu/sysgen/IP32boot/mvp.o`.
  Range: 0x66b0-0x679c (236 bytes).
  It occupies 236 bytes.
  2 such `lbu` accesses load 1 byte from ret(mvpavio_i2c_chip) +0x16, including `lbu` at 0x671c, `lbu` at 0x676c.
  The `lw` at 0x6728 loads 4 bytes from sym(mvp_umba) +0x9c8.
  The `lbu` at 0x6740 loads 1 byte from ret(mvpavio_i2c_reg) +0x8.
  The `lw` at 0x674c loads 4 bytes from ret(mvpavio_i2c_chip) +0x8.
  The `lw` at 0x6758 loads 4 bytes from ret(mvpavio_i2c_reg) +0x0.
  The `lw` at 0x6760 loads 4 bytes from ret(mvpavio_i2c_reg) +0x4.
  The `sb` at 0x6774 stores 1 byte to ([ret(mvpavio_i2c_chip)+22]:1 + ret(mvpavio_i2c_reg)) +0x9.
  The `lw` at 0x6798 loads 4 bytes from sym(mvp_umba) +0x9cc.
  The `jalr` at 0x66dc calls mvpavio_i2c_chip with a0=a0 at entry (arg0), a1=a1 at entry (arg1), a2=a4 at entry (arg4), a3=a3 at entry (arg3).
  The `jalr` at 0x66f8 calls mvpavio_i2c_reg with a0=ret(mvpavio_i2c_chip), a1=a2 at entry (arg2), a2=a4 at entry (arg4), a3=?.
  The `jalr` at 0x6738 calls .text+23484 with a0=ret(mvpavio_i2c_reg), a1=a3 at entry (arg3), a2=sym(showvalue), a3=?.
  The `jalr` at 0x6764 calls qprintf with a0=sym(.rodata)+3864, a1=[ret(mvpavio_i2c_reg)+8]:1, a2=[ret(mvpavio_i2c_chip)+8], a3=[ret(mvpavio_i2c_reg)], a4=[ret(mvpavio_i2c_reg)+4], a6=ret(.text+23484), a7=sym(qprintf).
  The `beq` branch at 0x6704 targets 0x6778, is taken when s0(=ret(mvpavio_i2c_chip)) == 0, and falls through when s0(=ret(mvpavio_i2c_chip)) != 0.
  The `beq` branch at 0x670c targets 0x6778, is taken when v0(=ret(mvpavio_i2c_reg)) == 0, and falls through when v0(=ret(mvpavio_i2c_reg)) != 0.
  The `beq` branch at 0x6714 targets 0x676c, is taken when s2(=a4) == 0, and falls through when s2(=a4) != 0.
  The `beq` branch at 0x6724 targets 0x6794, is taken when v1(=[ret(mvpavio_i2c_chip)+22]:1) == 0, and falls through when v1(=[ret(mvpavio_i2c_chip)+22]:1) != 0.
  The `beq` branch at 0x6794 targets 0x672c and is always taken.
  The return at 0x678c has v0 = one of ret(mvpavio_i2c_reg), ?.

- `mvpavio_reset` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x679c
  **Inferred.** Looks up a front-end chip object with `mvpavio_i2c_chip` (call at 0x67b8, third argument 1) and returns its result unchanged when that is null (branch at 0x67c8). Otherwise, when its own third argument is nonzero, it prints the chip's name, address and rate with `qprintf` (call at 0x6808; the sixth argument is one of two driver data words, chosen by the byte at chip +0x16, tests at 0x67dc and 0x67e0), then calls `mvpi2c_init_regs` with the chip and a third argument of 1 (0x6820) and returns its result. The reset is the reload of the chip's initial register table that `mvpi2c_init_regs` performs. Unknown: the use of the byte at chip +0x16; `mvpavio_i2c_mode` stores its mode values into it, so those mode values would settle it.

- `mvpavio_i2c_mode` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x6840
  **Inferred.** Finds the chip object with `mvpavio_i2c_chip` (call at 0x6868) and returns when there is none (0x6870). With mode 0, or mode 1 on a chip whose flags halfword (chip +0x14) has bit 2 set (0x68c4, 0x68cc), it ORs the mode into the byte at chip +0x16, stores it (0x68e4) and, when the result is nonzero, calls `mvpavio_reset` (0x68fc). Any other mode value, and mode 1 without bit 2, only print a message when the last argument is nonzero (`qprintf` at 0x68a8 and 0x692c). Unknown: what the mode values mean; the routine that calls this one with a mode (the front-end ioctl or setup path) would settle it.

- `mvpavio_resetbus` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x693c
  **Inferred.** Resets the two-wire bus: calls `mvpi2c_reset` with the bus register pointer from the first argument +0x10 (call at 0x694c) and clears the driver data word at data 0x9c0 (store at 0x6964, in the return's delay slot). `mvpi2c_reset` is the routine that writes the bus configuration register (MACE offset 0x330000). `mvpi2c_reset`'s result is discarded; v0 at the return (0x6960) holds the upper half of the data word's address, so the return value is not a status.

- `mvpavio_probechip` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x6968
  **Inferred.** Checks whether one front-end chip answers. The halfword at chip +0x12 is the register to read: -1 skips the read and records 0xff at chip +0x19 (0x6a04 to 0x6a10); -2 calls `mvpi2c_read_reg` with the register argument -2, the form of that routine that sends no register number (0x6a20); any other value is read through `mvpavio_i2c_reg` (0x69a4) and `mvpi2c_read_reg` (0x69d4). The byte read goes to chip +0x19 (stores at 0x69e4, 0x6a10, 0x6a30). The routine returns 1 unless that read gave -1 (xor at 0x69e0, `sltu` at 0x69e8), which is `mvpi2c_read_reg`'s failure value.

- `mvpavio_probechips` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x6a3c
  **Inferred.** Probes the chips of one front-end board. For each of the board's chips (count in the byte at board +0xa, pointers from +0x18) it calls `mvpavio_probechip` (0x6b0c); a chip that answers gets bit 0x80 in its flags halfword (0x6b24 to 0x6b28), and the chip's flags masked with 0x60 choose one of three constant pairs stored to bytes +0x5c to +0x5f of the second argument (0x6b54, 0x6b5c, 0x6c14, 0x6c1c, 0x6b90, 0x6b98). With at least one answering it sets bit 0x80 of board byte +0xb (0x6b80), calls `mvpi2c_fastmode` (0x6ba8), logs through `mvperrprintf` (0x6bc0) and stores the board pointer in the driver global at .bss +0xc0 (0x6bdc), returning it; with none it returns null (0x6c70). Unknown: what the three constant pairs select; their readers (the `mvpav1_*` and `mvpav2_*` front-end routines, through the bytes at +0x5c to +0x5f of the second argument) would settle it.

- `mvpavio_probe` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x6c74
  **Inferred.** Finds the front-end board. It calls `mvpav1_probe` (0x6c8c); when that returns a board it resets the bus on the board's register pointer (+0x10) with `mvpi2c_reset` (0x6ca4) and runs `mvpavio_probechips` on it (0x6cb8); the first board whose chips answer is returned (0x6d1c). Otherwise it does the same with `mvpav2_probe` (0x6cd8 to 0x6d0c). When neither answers it logs through `mvperrprintf` (0x6d3c), clears the driver global at .bss +0xc0 (0x6d50) and returns null. Unknown: what distinguishes the two board variants; the bodies of `mvpav1_probe` and `mvpav2_probe` would settle it.

- `mvpavio_init` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x6d54
  **Inferred.** Initialises the front end. It calls `mvpavio_probe` (0x6d6c). With no board it clears the controller word at +0x14 (0x6eb4), calls the helper at 0x62fc and returns 0x13 (0x6ebc). With a board it makes as many passes over the board's chips as the data word at 0x9c4 says (1 in the object's data section) and, for each chip whose flag bit 0x80 is set (0x6e14), logs it (level 7, 0x6de0) and loads its register table with `mvpi2c_init_regs`, third argument 1 (0x6df0). It then stores the board pointer at controller +0x14 (0x6e80), calls `mvpavio_setup` (0x6e7c) and returns 0.

- `mvpbuffer_close` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x6ec0
  **Inferred.** Closes a path's buffer state. Calls `mvptransfer_shutdown` (0x6ed4), raises the level with `splhi` (0x6ee4) and calls `mvpbuffer_clear` (0x6ef8). When the path word at +0x58c is set (0x6f00) it detaches the DMA pool at path +0x578 with `dms_pool_detach` (0x6f14) and, on success, clears +0x58c (0x6f2c); it also clears the path byte at +0x466 (0x6f4c) and restores the level with `splx` (0x6f48). Returns the detach result or 0.

- `mvpbuffer_attach` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x6f64
  **Inferred.** Attaches a DMA pool to a path: when the pool handle at path +0x578 is set it calls `dms_pool_attach` (0x6f84) and, on success, `dms_pool_cache_policy` (0x6fb8, with 0 and 1) and stores the word at path +0x58c (0x6fbc). Returns the attach result.

- `mvpbuffer_init` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x6fc8
  **Inferred.** Zeroes eight words of a path's buffer bookkeeping: path +0x600, +0x59c, +0x5f4, +0x5f0, +0x5e8, +0x5e4, +0x5ec and +0x5e0 (stores 0x6fc8 to 0x6fe8). Unknown: what the words count; the readers of path +0x5e0 to +0x600 in the transfer routines would settle it.

- `mvpbuffer_clear` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x6fec
  **Inferred.** Releases the path's buffer entries. It walks the entries from the cursor at path +0x5f4 up to the count at +0x5e0 (loop 0x7034 to 0x7078 and 0x70f4; each entry is 568 bytes from path +0xc20, index = cursor & 15). An entry in state 2 (word at entry +0xcd4) has its DMA ended with `dms_block_end_dma` (0x70c0) and its block detached with `dms_block_detach` (0x70d4); any other entry just gets state byte 6 (0x7064). The DMA handle and mode follow the path byte at +0x4a8: nonzero uses the handle at path +0x578 with mode 1 (0x7020, 0x7024), zero the handle at +0x57c with mode 2 (0x7104, 0x7110). Then it calls `mvpbuffer_init` (0x7088) and returns its result.

- `mvpbuffer_register` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x7114
  **Inferred.** Registers the user's buffer with a path. It tests the path flag byte at +0x466 (0x7114, 0x7234), the word at +0x4a0 (0x7140) and the byte at +0x4a8 (0x7154) and returns an error code (0xd, 0x3d or 0x47 at 0x7138) when they do not fit. It clears the 16 buffer entries (0x2380 bytes at path +0xc20, `bzero` at 0x7194) and the first 0x440 bytes of the path (0x71a8), writes those back from the data cache with `__dcache_wb` (0x71bc), fills up to 16 entries in a loop (0x71d0 to 0x7208), calls `mvpbuffer_init` (0x7218) and records the buffer words at path +0x590, +0x594 and +0x5a0 (0x722c to 0x723c). Unknown: the entry fields; the readers of the entries at path +0xc20 in the transfer routines would settle it.

- `mvpbuffer_ioctl` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x725c
  **Inferred.** Buffer ioctl. Copies a 0x10-byte request in with `mvpcopyin` (0x7280). Command 0x12d calls `mvpbuffer_register` (0x7300) and, when that succeeds and the path byte at +0x4a8 is set, `mvpbuffer_attach` (0x7338); command 0x12e calls `mvpbuffer_close` (0x72e0). It copies the 0x10 bytes back with `copyout` (0x72cc) and returns the result.

- `mvpprobe` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x7348
  **Inferred.** Reads the 64-bit word at 0xbf200058 (MACE offset 0x200058, the output channel's hardware-configuration register) through `pciio_pio_read64` (call at 0x735c) and returns bits 35:32 of it, the chip revision code the specification names there: `dsrl32` by 0 at 0x736c, mask 0xf at 0x7374. Because of the mask it can never return -1; `mvpdriverinit` compares the result with -1 anyway (0x9f50).

- `mvpcontrol_init` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x7378
  **Inferred.** Brings the controller up: `mvpavio_init` on the controller held in `mvpcontroller_table` (call at 0x739c), then `mvpreg_init` (0x73ac), sets controller byte +0x6d to 1 (0x73c8), calls `mvpinterrupt_init` (0x73c4) and returns the result of `mvptransfer_init` (0x73d8).

- `mvpcontrol_unload` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x73f0
  **Inferred.** Takes the controller down: `mvpreg_unload` on the controller in `mvpcontroller_table` (0x740c), then returns the result of `mvpinterrupt_unload` (0x741c).

- `mvpcontrol_setup_output` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x7434
  **Inferred.** Reprograms the output path from the mode byte at controller +0x6c. A controller byte +0x9c of 0x11 is rewritten to 1 first (0x7524). Mode 2 selects the output with `mvpavio_select_output` (0x7574, argument 2); mode 1 selects input +0x61 with `mvpavio_select_input` (0x758c) and output 1 (0x75a4) and remembers the choice; mode 0 selects output 1 (0x75c0). Then, when controller byte +0xc is zero, it calls `mvpreg_setup_timing` (0x753c, argument 2) and returns the result of `mvpreg_setpassthru` (0x7554). Otherwise, under `splhi` (0x7494), it rewrites the output configuration word held at controller +0x268 and in the output channel's register at +0x10 (stores 0x74cc, 0x74d0): bits 2:1 and 4:3 (the port E and F source fields of VOUT.CONFIG, see the mace_video_out unit) are cleared and set to 1 (genlock pass-through) when the mode chose the input and to 2 (the YUV stream) otherwise (0x74b4 to 0x751c). It finishes with `mvpavio_select_genlock` (0x74f4) and returns its result.

- `mvpcontrol_check_output` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x75d0
  **Inferred.** Decides whether the output path needs reprogramming. Under `splhi` (0x75e0) it scans the 64 slots of `mvppath_table` (loop 0x7604 to 0x7640) for a slot that exists, has bit 2 of its flag byte +0x466 set, a state word at +0x4a0 of at least 3 and channel byte +0x46c equal to 2 (the output channel). When none qualifies it calls `mvpcontrol_setup_output` on the controller (0x767c); otherwise it only restores the level. Callers: `mvppath_close`, `mvpcontrol_item_set` (0x797c) and `mvpcontrol_video_set` (0x7e4c), that is, after a path goes away or a setting changes.

- `mvpcontrol_resetustmsc` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x768c
  **Inferred.** Does nothing: the 8-byte body is `jr ra` and its delay-slot `nop` (0x768c, 0x7690). The name says the hook was meant to reset the UST/MSC counters; no code in this object resets them through it.

- `mvpcontrol_send_changed` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x7694
  **Inferred.** Queues a 'controls changed' message on the paths. It first fills the message block at the first argument +0x628 (type word 10 at +0x62c, the mask argument at +0x630, 0 at +0x638, 28 at +0x650, 1 at +0x6a8; stores 0x7694 to 0x76b0). Then under `splhi` (0x76f0) it loops over the 64 slots of `mvppath_table` (bound at 0x7740) and, for each slot that passes the tests at 0x7754 to 0x7788 (open flag, bit 2 of byte +0x466, the mask against the slot word +0x484 and the slot's index range), queues the block on the slot's FIFO (handle at slot +0x578) with `dms_fifo_enq` (0x7730, 0x77a4). Returns after `splx` (0x77ec).

- `mvpcontrol_item_set` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x7824
  **Inferred.** Sets one control item. Called as (path, controller, request). It returns 0x47 when the path word at +0x4a4 is below 3 (0x7848), stores a halfword 20 at path +0x6b0 (0x785c) and dispatches on the item id at request +0x18 minus 50102 through a 16-entry jump table at .rodata +4380 (bound at 0x7880, jump at 0x788c). Most handlers store the request word +0x1c as one byte of the controller's 72-byte settings record (controller +0x58 to +0x9f, the record that `mvpcontrol_ioctl` commands 4 and 5 copy whole): entry 0 +0x61, entries 1 and 2 +0x62, 3 +0x58, 5 +0x64 (set to 8 instead while the driver word `mvpframelock_enable` is zero), 6 +0x59, 8 +0x6d, 10 +0x69, 13 the halfword +0x72, 14 +0x6a and +0x6b. Entry 9 is the error return 0x47. Entries 0, 4, 7, 11, 12 and 15 do more: 4 and 7 store request byte +0x1f to +0x6e and +0x6f and set byte +0xc to 1, 0 can also set +0x6e (when byte +0xc is zero and +0x6c is 1) and +0x66, 11 stores request byte +0x1f to +0x6c and sets +0x6d to 0 or 1, 12 takes the words at request +0x4, +0x8 and +0xc and calls `mvpcontrol_send_changed`, and 15 maps values 0 to 3 to controller bytes +0x70 and +0x9 and then rewrites VOUT.VHW_CFG bit 18 (the general-purpose output) from bit 0 of byte +0x70 (0x7934 to 0x795c). The common tail calls `mvpreg_syncdevice_controls` (0x78a4), returns 5 when it fails, calls `mvpcontrol_check_output` (0x797c), copies request words +0x4, +0x8 and +0xc to path +0x6b8, +0x6bc and +0x6c0 (0x7988 to 0x79a8) and calls `mvpcontrol_send_changed` with mask 0x400 (0x79b0). Returns 0, 5, 0xd or 0x47. What each settings byte selects is unknown; the MACE video page lists the output fields they feed, and the bytes' use inside `mvpreg_syncdevice_controls` and `mvpreg_setpassthru` would settle it.

- `mvpcontrol_item_get` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x7bd0
  **Inferred.** Reads one control item: dispatches on the item id at request +0x18 minus 50102 through a 17-entry jump table at .rodata +4444 (bound 0x11 at 0x7bfc, jump at 0x7c0c). It is the reverse of `mvpcontrol_item_set`: each entry loads the same settings byte from the controller (+0x61, +0x62, +0x58, +0x6e, +0x64, +0x59, +0x6f, +0x6d, +0x69, +0x6c, the halfword +0x72, +0x6a and +0x6b into request +0x1c and +0x20) and stores it as the word at request +0x1c. Entry 15 derives its value from controller bytes +0xa and +0xb under `splhi` and entry 16 reads +0x66. Entries 9 and 12 and any id outside the table return 0x47 (0x7c1c).

- `mvpcontrol_video_set` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x7d5c
  **Inferred.** Sets the video item on a path. It needs the path word at +0x4a4 to be at least 3 (0x7d7c), stores a halfword at path +0x6b0 and copies request words +0x4, +0x8 and +0xc to path +0x6b8, +0x6bc and +0x6c0 (0x7d84 to 0x7d9c). For item id 0xc3b7 (0x7db0) with an index byte at request +0x24 other than 10 (0x7dfc) it calls `mvpavio_change_timing` on the controller (0x7dec) and stores the request's word +0x1c as the byte at controller +0x74 plus 4 times the index (0x7de4); it then copies controller byte +0xc to +0x90 and +0x94 (0x7e34, 0x7e40) and calls `mvpcontrol_check_output` (0x7e4c). The call at 0x7e14 is `mvpcontrol_send_changed` with mask 0x400. Returns 0, 0xd or 0x47.

- `mvpcontrol_video_get` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x7e5c
  **Inferred.** Reads the video item: for item id 0xc3b7 (0x7e64) it loads the byte at controller +0x74 plus 4 times request byte +0x24 and stores it as the word at request +0x1c (0x7e80, 0x7e8c), returning 0; any other id returns 0x47 (0x7e6c).

- `mvpcontrol_i2c_set` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x7e90
  **Inferred.** Writes front-end chip registers for the user. Called as (path, controller, request). With the path word at +0x4a4 at least 3 (0x7ed8) it loops over up to five 8-byte entries starting at request +0x28 (bound 5 at 0x7f74); an entry whose first halfword (the chip or register selector) is zero ends the list (0x7ef4). For each entry it reads the chip register with `mvpavio_i2c_get` on the board pointer at controller +0x14 (selector, second halfword; call 0x7f0c), replaces the bits the entry's third halfword masks with its fourth (the new value is the fourth halfword OR the old value with the mask bits cleared) and writes it back with `mvpavio_i2c_put` (0x7f4c); a negative result stops the loop and is returned (0x7f1c, 0x7f60). Unless request byte +0x24 is 0xff (0x7f84) it then stores 20 at path +0x6b0, copies request words +0x4, +0x8 and +0xc to path +0x6b8, +0x6bc and +0x6c0 (0x7f9c to 0x7fb8) and calls `mvpcontrol_send_changed` with mask 0x400 (0x7fc0). Returns 0, 0xd (path word below 3) or the failing result.

- `mvpcontrol_i2c_get` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8010
  **Inferred.** Reads front-end chip registers for the user. Loops over up to five 8-byte entries starting at request +0x28 (bound 5 at 0x806c); an entry whose first halfword (the chip or register selector) is zero ends the list (0x8040). For each entry it calls `mvpavio_i2c_get` with the board pointer at controller +0x14, the selector and the second halfword (0x8050) and stores the result ANDed with the third halfword (a mask) as the entry's fourth halfword (0x8070). The result's sign is not tested. Returns 0.

- `mvpcontrol_path_set` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8094
  **Inferred.** Copies a 0x78-byte record from the request (+0x18) into the path at +0xba8 with `bcopy` (0x80b0) and returns 0. That record holds the bytes `mvpreg_syncpath_controls` reads at path +0xbe4 and +0xbe5.

- `mvpcontrol_ioctl` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x80c8
  **Inferred.** Control ioctl. Copies a 0x90-byte request in with `mvpcopyin` (0x80f0), checks the path's allocated bit (+0x466), bit 2 of its flag byte (+0x466, 0x811c) and the controller pointer at +0x460 (0x8124), then dispatches on the command number minus 501 through an 11-entry jump table at .rodata +4512 (bound 11 at 0x8138, jump at 0x8150). The entries are: 0 `mvpcontrol_item_set` (0x8184), 1 `mvpcontrol_item_get` (0x8300), 2 `mvpcontrol_path_set` (0x82f0), 3 copy the 0x78-byte path controls record at path +0xba8 out (0x8194), 4 copy the 72-byte settings record in to controller +0x58 and call `mvpreg_syncdevice_controls` (0x8320 to 0x8348; path word +0x4a4 must be 3 or more), 5 copy that record out (0x82c0), 6 `mvpcontrol_i2c_set` (0x8298), 7 `mvpcontrol_i2c_get` (0x8278), 8 `mvpcontrol_video_set` (0x8258), 9 `mvpcontrol_video_get` (0x8238) and 10 `crime_video_info` (0x81dc, with the result repacked into the reply). When an entry succeeds the routine copies 0x90 bytes back to the caller with `copyout` (0x81c4, 0x81b8). Failures return 0x16, 0xd or 0x47.

- `mvperrprintf` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x836c
  **Inferred.** Level-filtered print. A level below 9 jumps through a 9-entry table at .rodata +4560 (compare at 0x83a0, jump at 0x83ac) that is not resolved by the disassembly; level 9 or above calls `icmn_err` with level 1 (0x83c0). The callers in this object use levels 2 to 8.

- `mvpass_break` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8438
  **Inferred.** Does nothing: the 8-byte body is `jr ra` and its delay-slot `nop` (0x8438, 0x843c). Its one use is `mvpass_fail`, which calls it at 0x8478 after printing the failed assertion through `mvperrprintf` (0x8468), so it is a place to set a breakpoint.

- `mvpass_fail` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8440
  **Inferred.** Prints an assertion failure: calls `mvperrprintf` with level 6 and the caller's first three arguments (0x8468) and then `mvpass_break` (0x8478).

- `mvpdebug_init` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x848c
  **Inferred.** Reads a boot argument. When `is_specified` finds `arg_showconfig` (0x84a0) it converts its value with `atoi` (0x84bc) and stores it in the driver word at data 0x9d8 (0x84d0), which is the `showconfig` level that `mvpdriverinit` tests. Returns 0.

- `mvpdebug_unload` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x84e4
  **Inferred.** Does nothing: the 8-byte body is `jr ra` and its delay-slot `nop` (0x84e4, 0x84e8); the next routine starts at 0x84ec.

- `mvpi2c_printerror` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x84ec
  **Inferred.** Prints the driver's last bus error: `qprintf` with the format at .rodata +4648 and the word at .bss +0xf8 (the error code `mvpi2c_read_reg` and `mvpi2c_write_reg` store there) as its first two arguments (0x850c).

- `mvpi2c_register_av` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8520
  **Inferred.** Checks that a front-end board slot is free: when the count at data 0xa18 is below 2 it prints through `mvperrprintf` (0x8558) and returns -1 (0x853c); otherwise it returns 0. It stores nothing itself.

- `mvpi2c_config` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x856c
  **Inferred.** Read-modify-write of the two-wire bus configuration register (MACE offset 0x330000). It reads the register with `pciio_pio_read64` (0x8590) and writes the result back as a doubleword (0x8628). For each of bits 0 to 3 that the mask argument selects (tests at 0x85b4, 0x85d0, 0x85e4, 0x8604) the bit takes the matching bit of the value argument; bits 4 and 5, the read-only line levels, are not touched. Returns 0. The bit names are the specification's (mace_i2c `config`: reset, fast mode, data pin override, clock pin override).

- `mvpi2c_read_config` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8638
  **Inferred.** Passes its arguments to `pciio_pio_read64` (0x8648) and returns 0, discarding the value. Nothing in this object calls it.

- `mvpi2c_reset` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8660
  **Inferred.** Resets the two-wire bus engine, given the register block pointer. Returns 0 at once when the driver word at data 0x9fc is nonzero (0x8678). Otherwise it writes 1 (configuration bit 0, reset) as a doubleword (0x8690), waits `us_delay` for the chip's rate halfword (chip +0xc, 5 without a chip) times two driver factors (data 0xa00 and 0xa04; 2 and 0x19 in the object's data section; call at 0x86d4), then writes 2 (fast mode, bit 1) when bit 3 of the chip byte +0xb is set and 0 otherwise (0x8704). Returns 0.

- `mvpi2c_fastmode` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8718
  **Inferred.** Selects the bus rate for a chip whose register pointer is at chip +0x10. When fast mode is not requested, or the driver word `mvpi2c_fastmode_disable` is nonzero, it writes 0 (100 kHz) to the configuration register (0x8730), clears bit 3 of chip byte +0xb and sets the rate halfword at chip +0xc to 5; otherwise it writes 2 (bit 1, 400 kHz) (0x8754), sets bit 3 of the byte and the halfword to 1.

- `mvpi2c_check` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8770
  **Inferred.** Error recovery after a failed bus step. When the pointer at data 0x9f0 is nonzero it stores the word at data 0x9f4 through it (0x8794 to 0x879c; 0xbffffff0 and 0xbabecafe in the object's data section), which looks like a marker write for a bus analyser or debugger (inferred from the constants; nothing here reads it back). It stores the step code in data 0x9e4 (0x87a8, 0x87fc), resets the bus with `mvpi2c_reset` (0x87b4) and, if the reset fails, prints (0x87d4) and returns 5; otherwise it reads the control register (`pciio_pio_read64` at 0x8804, value discarded) and returns 0. The step codes passed in are 1 from `_mvpi2c_wait_for_ack`, 2 from `_mvpi2c_wait_for_xfer_done`, and 3 and 4 from `_mvpi2c_force_bus_idle`.

- `_mvpi2c_wait_for_xfer_done` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8814
  **Inferred.** Waits for a transfer to finish. Reads the control register (register block +0x10) and returns 0 as soon as bit 4 (transfer busy; `dsll32` by 27 at 0x886c) is clear. Otherwise it waits `us_delay` for the chip's rate halfword (times two driver factors) and reads again, up to 200 times (counter at 0x882c, 0x88d8). After 200 reads it returns 0x13 when there is no chip object (0x88e4); else it calls `mvpi2c_check` with code 2 (0x890c) and returns 0xb when that is nonzero, or counts the timeout in .bss +0xfc (0x8928 to 0x8938), logs on the tenth and returns 5.

- `_mvpi2c_wait_for_ack` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x895c
  **Inferred.** Waits for the addressed device to acknowledge. It reads the control register; when its third argument is nonzero and bit 4 (transfer busy) is set it first calls `_mvpi2c_wait_for_xfer_done` (0x8aa8), returns that result if nonzero and reads the register again. If the driver word at data 0x9ec is zero it then returns 0 without testing the acknowledge (0x89c0). Otherwise it polls up to 200 times for bit 5 (acknowledge missing; `dsll32` by 26 at 0x89c8 and 0x8a24) to clear, waiting between reads, and returns 0 when it does. After 200 reads it returns 0x13 with no chip object, or calls `mvpi2c_check` with code 1 (0x8a7c) and returns 0xb when that gives 0, 5 otherwise. It never returns -1.

- `_mvpi2c_force_bus_idle` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8ae0
  **Inferred.** Gets the bus idle before a transfer. It reads the control register (0x8b14); when bit 0 reads 0 (idle) it returns 0 without writing. Otherwise it writes the control argument with bit 0 cleared (`and` with -2, store at 0x8b44; `mvpi2c_read_reg` passes 5, so 4 is written), waits, and polls the control register up to 200 times for bit 0 to read idle (0x8bcc, 0x8bd0). If it never does, it calls `mvpi2c_check` with code 3 (0x8c0c) and returns 0xb or 5. Once idle it reads the register again and tests bit 7 (bus error, 0x8c58): when set it calls `mvpi2c_check` with code 4 (0x8c9c) and returns 0xb or 5, otherwise 0.

- `mvpi2c_read_reg` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8cbc
  **Inferred.** Reads one register of a front-end chip over the two-wire bus, holding `mvpmutex` (0x8cec; released 0x8d68). With a register number it runs the combined sequence through the bus registers (control at +0x10, data at +0x18): `_mvpi2c_force_bus_idle` with control 5 (0x8d38), the chip address byte (chip +0xe) to the data register (0x8df8) and `_mvpi2c_wait_for_ack`, control 1 (0x8e4c) and the register number (request +0x8) to the data register (0x8e64) with an acknowledge wait, then `_mvpi2c_force_bus_idle` again (0x8f0c), the chip address with bit 0 set (0x8f48), control 3 (0x8f78), `_mvpi2c_wait_for_xfer_done`, a read of the data register (0x8eac) and control 0 (0x8eb8). With register number -2 it skips the register-number phase and goes straight to the address-with-bit-0 read (0x8e10). A byte with bits outside the chip's mask (+0xc) is reported (0x8ed4 to 0x8eec). The byte is returned; a failing step stores its code in .bss +0xf8 and the routine returns -1. Control values 1, 3 and 5 decode with the mace_i2c control register (bit 1 direction, bit 2 hold).

- `_mvpi2c_write_adrs` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x8f90
  **Inferred.** Sends the chip address byte: calls `_mvpi2c_force_bus_idle` with control 4 (0x8fe0), stores the address byte (chip +0xe) to the data register (0x9030) and waits with `_mvpi2c_wait_for_ack` (0x902c); a second pass (0x9068) repeats the wait with the transfer wait flag, and a code of 0xb restarts (0x8ff0, 0x903c). Returns the last wait code.

- `mvpi2c_write_reg` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x9098
  **Inferred.** Writes one register of a front-end chip, holding `mvpmutex` and counting the lock in `mvpmutex_locked` under `splhi` (0x9114 to 0x91a8). Chip and request flag bits (0x9134, 0x9220) select the write form; it sends the address with `_mvpi2c_write_adrs` (0x925c), stores the register number and data bytes to the data register (control stores 0x92a8, 0x92b4) and waits for the acknowledge (0x92b0). Failures print through `mvperrprintf` (0x9158, 0x9208). Returns the last wait code. Unknown: what the flag bits mean; the callers' use of the chip flags (the front-end `mvpav*` routines) would settle it.

- `mvpi2c_init_regs` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x92ec
  **Inferred.** Loads a chip's initial register table over the bus. It walks the table at chip +0x1c (count at chip +0x10), writing consecutive registers in one transfer when the chip allows it (control stores 0x93b4, 0x94d4, 0x9560; `_mvpi2c_wait_for_ack` at 0x94f0), and single registers with `mvpi2c_write_reg` (0x959c). The driver word `mvpi2c_autoincr_disable` (0x9344) switches the multi-register form off. Failures print through `mvperrprintf` (0x94a0, 0x954c, 0x9578); the routine returns the last error code or 0. Unknown: the table's entry layout; the front-end chip tables that `mvpavio_init` passes would settle it.

- `mvpdummy_spl` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x95b4
  **Inferred.** Returns 0 (0x95b4), so a caller that saves the previous level in its result raises none. Called from `mvptransfer_setup` and `mvptransfer_interrupt`; `mvpdummy_splx` is its pair.

- `mvpdummy_splx` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x95bc
  **Inferred.** Does nothing: the body is the return at 0x95bc. Called from `mvpinterrupt`; `mvpdummy_spl` is its pair.

- `mvpinterrupt_clear` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x95c4
  **Inferred.** Silences one video channel. It reads the channel's register pointer from the controller (+0xc0 plus 4 times the channel number, 0x95e0), loads the channel's shadow of the control register from its state record (+0xd8 plus 0xc0 times the channel, 0x95e4), reads the status doubleword at +0x8 (0x95ec; the read clears the pending causes and the value is discarded), clears the low nine bits of the shadow (`and` with -512, 0x95f0), stores it back to the state record and to the channel's control register (0x95f4, 0x95fc). The low nine bits are the DMA enable and the eight interrupt enables.

- `mvpinterrupt` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x9600
  **Inferred.** Handler for the three video channels. It locks the mutex in the block of `mvpinterrupt_spurious` (call at 0x9644), then loops: reads CRIME's interrupt status (`ld` at +0x10 of the base held in data 0xa20, 0xb4000000; 0x96a0) and stops when bits 2:0 are all clear (0x96b4). Per pass it tests bit 2, then bit 0, then bit 1 and calls that channel's callback (argument at controller +0xa0 plus 4 times the channel, callback at +0xb0 plus 4 times the channel; calls at 0x9710, 0x9684, 0x973c) with the channel number 2, 0 or 1; a channel with no callback is silenced with `mvpinterrupt_clear` (0x9808, 0x96e8, 0x981c). When none of the channels it handled is the one the vector was registered for, it counts a spurious interrupt for that channel (0x9758 to 0x9798). It keeps counts in statistics words and the nest count at data 0xa1c and unlocks at 0x97d8. CRIME interrupt inputs 0 to 2 are video input 1, input 2 and the output channel (the MACE video page).

- `mvpinterrupt_setup` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x982c
  **Inferred.** Registers or removes a callback for one video channel, under `splhi` (0x9864). With a nonzero enable argument it stores the callback at controller +0xb0 plus 4 times the channel number and its argument at +0xa0 plus 4 times the channel (0x9878, 0x987c). With a zero enable it clears the argument slot only when it equals the caller's (0x98e0, 0x98ec). For channel 3 it also calls `crime_retrace_callback` with the callback and argument (0x98b0) or with zeros (0x9914). Returns 0.

- `mvpinterrupt_init` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x9924
  **Inferred.** Hooks the video channels to CRIME. Initialises the mutex in the `mvpinterrupt_spurious` block (0x9958), zeroes the statistics word at .bss +0x110 (0x9978) and, for channels 0, 1 and 2, clears the callback slot with `mvpinterrupt_setup` (0x9990) and registers `mvpinterrupt` with `setcrimevector` (0x99b4; vector = channel, second argument 1, handler argument = channel). Each pass also reads CRIME's interrupt mask (`ld` at +0x18 of the base in data 0xa20, 0x99d4) and discards it.

- `mvpinterrupt_unload` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x9a14
  **Inferred.** Undoes `mvpinterrupt_init`: for channels 0, 1 and 2 it removes the handler with `unsetcrimevector` (0x9a48), reads CRIME's interrupt mask (+0x18 of data 0xa20, `ld` at 0x9a68, value discarded), destroys the mutex (0x9aa0) and clears .bss +0x110 (0x9ac8).

- `mvpinit` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x9acc
  **Inferred.** Driver init entry. Calls `mvpdriverinit` (call at 0x9adc, address in `at`) with 0xbf100000 (MACE offset 0x100000, video input channel 1) as its first argument and the caller's other three, then calls `mvperrprintf` with level 8 (0x9af4) and returns 0. Only the first input channel's base is passed here; the other channel bases are stored by `mvpreg_init` (0xbdb4 to 0xbdd8).

- `mvpopen` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x9b0c
  **Inferred.** Open entry. Returns 0x13 when the minor bits of the device word (mask 0x3ffff) are nonzero (0x9b28), else calls `mvpgetpath` (0x9b44) for a free path slot; on success it stores the slot number in the low 18 bits of the device word (0x9b58 to 0x9b84) and returns 0, otherwise it returns `mvpgetpath`'s error.

- `mvpclose` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x9b88
  **Inferred.** Close entry. Under `mvpmutex` (0x9ba8) and `splhi` (0x9bc4) it takes the slot number from the device word (mask 0x3ffff), calls `mvppath_close` on that slot's path from the table at .bss +0x120 (0x9bf8) and then `mvpreleasepath` for the slot (0x9c0c); restores the level and unlocks (0x9c1c, 0x9c34). Returns 0.

- `mvpioctl` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x9c60
  **Inferred.** Ioctl entry. After a check that the controller exists (0x9cc0) it tests that the command's group word is 0x6d767000 ('mvp') (0x9ccc) and dispatches on the group number 1 to 6: 1 `mvpiostatus` (0x9d80), 2 `mvppath_ioctl` (0x9db4), 3 `mvpbuffer_ioctl` (0x9de4), 4 `mvptransfer_ioctl` (0x9e14), 5 `mvpcontrol_ioctl` (0x9e48), 6 `mvpsystem_ioctl` (0x9d54). The path passed on is the one in the table at `mvplock` +8 selected by the slot. Other values return 0x16 or 0x13 (return at 0x9d18).

- `mvpaddtoinvent` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x9e58
  **Inferred.** Adds the video board to the hardware inventory: looks for an existing entry with `find_inventory` (class 0xc, type 6, 0x9e94) and replaces it with `replace_in_inventory` (0x9ec0) or adds one with `add_to_inventory` (0x9ee4), passing the three arguments through as the entry's data. Returns the call's result.

- `mvpdriverinit` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0x9f04
  **Inferred.** Probes and sets up the video device for a register base. It runs `mvpdebug_init` (0x9f18) and `mvpprobe` (0x9f44); a probe result of -1 ends the routine. A base the controller table already holds is reported when `showconfig` is set and skipped (0x9f80 to 0x9fe0); a count of two controllers (data 0xa34) is refused the same way (0x9fa4). Otherwise it allocates a 0x498-byte controller with `kmem_alloc` and zeroes it (0xa070, 0xa0c8), stores its pointer in `mvpcontroller_table` (0xa0e0), the probe result at controller +0x67 (0xa0e4) and the controller count at +0x4 (0xa0ec), clears the 256-byte path table the first time (0xa1dc), calls `mvpcontrol_init` (0xa0fc), packs the bytes at controller +0x5a to +0x5f, the data word at 0xa2c and the revision into one word stored at +0x10 (0xa190), calls `mvpaddtoinvent` (0xa18c) and sets `mvpinitialized` on the first success (0xa1ac). Returns a value that is the last call's result (0x9f34).

- `mvpcopyin` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xa1ec
  **Inferred.** `copyin` wrapper that also checks a size: it copies the request from user space (0xa200) and, when that succeeds, compares the halfword at request +0x2 with the expected size (0xa228). Returns 0, 0x7 or 0xe.

- `mvpgetpath` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xa240
  **Inferred.** Allocates a path slot. Under `splhi` (0xa25c) it searches the 64-entry table at .bss +0x120 for an empty slot (loop 0xa27c to 0xa290; a full table returns 0x1c, 0xa2a8), allocates 0x2fa0 bytes with `kmem_contig_alloc` (0xa2d4; 4096-byte alignment, flags 0x101), zeroes them (0xa2f0), stores the pointer in the slot (0xa304), sets the path flag byte +0x466 to 1 (0xa310), the halfword +0x468 to the slot index (0xa324) and +0x460 to the controller pointer (0xa328), and returns the slot index through the second argument (0xa334).

- `mvpreleasepath` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xa338
  **Inferred.** Frees a path: `kmem_contig_free` of the 0x2fa0-byte block held in the slot (0xa360) and clears the slot (0xa370).

- `mvpiostatus` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xa380
  **Inferred.** Handles the status command. Copies a 0x20-byte request in (0xa3b4), stores the request's word +0x4 as a halfword at path +0x46a (0xa3f0), builds a 0x20-byte reply (type word 4 at +0x8, request fields, path bytes +0x466 and +0x467) and copies it out (0xa430). Returns 0, or 0xe when the copy-out fails (0xa440).

- `mvpunload` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xa450
  **Inferred.** Unload entry. Under `splhi` (0xa470) it scans the 64 path slots from the top (0xa47c to 0xa4f8) and returns 0x10 as soon as it finds a slot whose flag byte at +0x466 is nonzero (0xa4b8, 0xa4d0); an empty slot is skipped and a slot with a zero flag byte is released with `mvpreleasepath` (0xa498). With none in use it unloads each controller with `mvpcontrol_unload` (0xa52c), frees the controller memory (`kmem_free`, 0x498 bytes, 0xa538), clears the pointer and logs (level 8, 0xa574). Returns 0.

- `mvppath_attach` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xa584
  **Inferred.** Attaches the path's two DMS FIFOs. It opens the first with `dms_open` on path +0x578 (0xa5d4) and attaches it with `dms_fifo_attach` (0xa5f4); a failure closes it (0xa60c). It then opens a second at path +0x57c (0xa62c) and attaches it (0xa670); a failure there detaches and closes the first (0xa698, 0xa6a8) and the second (0xa688). On success it sets the cache policy of the second (0xa6d0) and stores path words +0x580, +0x584 and +0x588 and byte +0x466 (0xa6d4 to 0xa6f4). Returns the failing call's code or 0.

- `mvppath_close` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xa6f8
  **Inferred.** Closes a path. It calls `mvpbuffer_close` (0xa70c) and, under `splhi` (0xa71c), when bit 1 of the flag byte +0x466 is set (0xa728) detaches the two DMS FIFOs (`dms_fifo_detach`, 0xa73c, 0xa7ec), closes them (`dms_close`, 0xa828, 0xa844) and clears path words +0x57c, +0x578, +0x584 and +0x588 (0xa764 to 0xa770); a failing call returns its code. It clears bits 1 and 2 of the flag byte (0xa784, 0xa78c) and restores the level. When the state word at +0x4a0 is at least 3 and +0x4a4 exceeds 2 it reports the freed resource to the other paths with `mvppath_send_available` (0xa7c8; mask 0x20 or'd with 0x100000), then calls `mvpcontrol_check_output` (0xa7d8).

- `mvppath_send_events` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xa85c
  **Inferred.** Queues one event message per set bit of (path word +0x484 and the mask argument) (0xa86c, 0xa884, loop 0xa8dc to 0xa8f0). Each message is built in the block at path +0x628 (type 10 at +0x62c, the bit at +0x630, 0 at +0x638; 0xa8a8 to 0xa8b0) and queued on the path's FIFO (handle at +0x578) with `dms_fifo_enq` (0xa8b8). Returns the last enqueue result or 0.

- `mvppath_send_available` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xa918
  **Inferred.** Tells the open paths that a resource has been freed. Under `splhi` (0xa958) it scans the path slots (byte tests at 0xa990 and 0xa9ac against byte +0x4ab) and calls `mvppath_send_events` for the paths that qualify (0xaac8; a second call with mask 0x10000 at 0xab90), then restores the level (0xab4c). Unknown: the selection rule; the readers of the byte at path +0x4ab would settle it.

- `mvppath_add_preempt` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xaba8
  **Inferred.** Appends an entry to the path's preempt list: the count at path +0x7b0 is read (0xaba8) and, when it is positive, three words are stored at the list slot (0xabdc, 0xabe0, 0xac00) and the count is incremented (0xabe8). Returns 1 when it stored. Unknown: the use of the three stored words; the code that later reads the preempt list at path +0x7b0 would settle it.

- `mvppath_free_memnode` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xac0c
  **Inferred.** Searches the current path's resource list for a node that the new setup could take over: it reads the path's channel/memory fields (0xac0c to 0xae00; 21 byte loads) and calls `mvppath_add_preempt` with a size argument of 8 (0xae9c) or 12 (0xaf64) for each node it would have to preempt; returns -1 (0xae20) when it cannot. Unknown: the selection rule; the path resource fields read at 0xac0c to 0xae00 would settle it.

- `mvppath_check_conflicts` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xb01c
  **Inferred.** Checks a requested path setup against the open paths: for each of the other paths on the same controller it compares the requested resource bytes (+0xc, +0xe, +0xf of the request) with the path's own (path +0x46c, +0x4ab and the words at +0x4a0 and +0x4a4) and, when the channel is in use, calls `mvppath_add_preempt` with 8 (0xb0e8) or 0x80000 (0xb134) or `mvppath_free_memnode` (0xb230). Returns 0 or -1 (0xb208). Unknown: the conflict rules; a table of the path resource bytes (+0x46c, +0x4ab, +0x4a0, +0x4a4) across the callers would settle it.

- `mvppath_setup` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xb268
  **Inferred.** Applies a path setup request. It clears 0x204 bytes at path +0x7b0 (the preempt list, 0xb290), copies the 0xdc-byte request record to path +0x49c (0xb2f8), runs `mvppath_check_conflicts` (0xb4a8) and, under `splhi` (0xb2a0, 0xb344), updates the path state byte (+0x466) and the resources, sends events with `mvppath_send_events` (0xb374) and `mvppath_send_available` (0xb460, mask 0x20, 0x100000 or 0x100020) and shuts the transfer engine down with `mvptransfer_shutdown` (0xb3c0). It writes the result words back into the request (+0x0, +0x4, +0x8, 0xb2f0, 0xb4ec, 0xb4f0). Returns 0 or 0xd.

- `mvppath_ioctl` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xb4fc
  **Inferred.** Path ioctl. Copies a 0xe8-byte request in with `mvpcopyin` (0xb524), dispatches on the command through a jump table at .rodata +5524 (load at 0xb574, jump at 0xb578) and copies the 0xe8 bytes back with `copyout` (0xb590). The jump table's handlers are not resolved by the disassembly; `mvppath_setup` is a likely one. Returns 0x16 or the copy-in result.

- `mvpreg_initmace` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xb6a8
  **Inferred.** Writes the MACE video registers' defaults for one block, under `splhi`. The second argument chooses the block: 0 or 1 an input channel, 2 the output channel, 3 the GBE capture block, anything else nothing. For a channel it stores constants from the driver's data tables (two sets, picked by bit 0 of the third argument) to the channel's registers and to their copies in the controller: input channel +0x30, +0x48, +0x38, +0x50, +0x28, +0x40, +0x58, +0x20 and, unless the fourth argument is nonzero, +0x10 (stores 0xb750 to 0xb7b8); output channel +0x30, +0x40, +0x38, +0x48, +0x28, +0x20 and, unless the fourth argument is nonzero, +0x50 and +0x10 (0xb83c to 0xb8a4). Case 3 stores zero to the nine GBE capture words at +0x80000 to +0x80020 of the pointer at controller +0xcc (0xb7cc to 0xb810) and to nine controller words. The register meanings are in the mace_video_in and mace_video_out units; the constants are listed on the MACE video page.

- `mvpreg_setup_timing` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xb8c0
  **Inferred.** Calls `mvpreg_initmace` with its own first three arguments and 1 as the fourth (0xb8d0), so a timing change does not rewrite the configuration register. Returns its result.

- `mvpreg_cdto_wait` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xb8e4
  **Inferred.** Waits for the number of ticks in the driver word `mvpcdto_wait_time` with `delay` (0xb8f8) and returns 1. It is called after the genlock selection changes: from `mvpreg_setpassthru` (0xbbf4), `mvpreg_syncpath_controls` (0xc3bc) and `mvpreg_syncdevice_controls` (0xc8d0).

- `mvpreg_setpassthru` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xb910
  **Inferred.** Sets the output channel's source and the input select. Under `splhi` (0xb978) and from the input index byte at controller +0x61 (0xb920), it builds the output configuration word (VOUT.CONFIG, format 4:2:2 YUV 8 bit, genlock reset released, start-of-field counts, port E and F sources, genlock source from the input index through the table at .rodata +5556, jump at 0xba48) and the hardware-configuration word (VOUT.VHW_CFG), stores each to the controller shadow (+0x258, +0x2b0, +0x268) and the output channel's registers only when it changed (0xbb30 to 0xbb5c), calls `mvpavio_select_input` (0xb9d8), `mvpavio_change_timing` (0xb9f0, 0xbb80), `mvpavio_select_output` (0xbbc8) and `mvpavio_select_genlock` (0xbba8, 0xbc18) and waits with `mvpreg_cdto_wait` (0xbbf4). The bit fields and the table are described under "The writers of VHW_CFG" on the MACE video page.

- `mvpreg_init` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xbdb0
  **Inferred.** Stores the register block pointers in the controller (first argument): 0xbf100000 at +0xc0 (video input 1), 0xbf180000 at +0xc4 (input 2), 0xbf200000 at +0xc8 (output), 0xb6080000 at +0xcc (GBE offset 0x80000, the capture block) and 0xbf330000 at +0xd0 (MACE offset 0x330000, the two-wire bus block); stores 0xbdb4 to 0xbdd8. It calls `mvpavio_preset_status` (0xbdec, passing the two input bases); a result other than -1 ends in `mvpreg_setpassthru` with arguments 1 and 1 (0xbe14), whose result is returned. On -1 it first runs `mvpreg_initmace` for cases 0 to 3 in turn (0xbe4c; third argument controller byte +0x62, fourth 0).

- `mvpreg_unload` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xbe6c
  **Inferred.** Does nothing: the 8-byte body is `jr ra` and its delay-slot `nop` (0xbe6c, 0xbe70). Its one use is `mvpcontrol_unload`, which loads its address at 0x73f4 and calls it at 0x740c with the controller table pointer.

- `mvpreg_syncpath_controls` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xbe74
  **Inferred.** Writes a path's settings to the video registers, under `splhi` (0xbeac, restored 0xc054, 0xc240, 0xc354). The channel register block is the pointer at controller +0xc0+4n, n being the path byte +0x46c. For each of the registers at +0x28, +0x30, +0x38, +0x40 and +0x48 of that block (0xc12c to 0xc1ac) it stores a value built from the path words at +0xbe8, +0xbec, +0xbf0, +0xbf8 and +0xc00; it also stores +0x50 from path +0xc08 (0xc1c8, only when the argument is above 0 and the value differs from the controller's shadow), +0x10 (0xc200, 0xc4ac) and +0x20 (0xc234), and VOUT.VHW_CFG at +0x58 (0xc220, shadow controller +0x2b0). Against the output block (controller +0xc8) it stores +0x28 to +0x48 (0xbfa4 to 0xc024, shadows at controller +0x280 to +0x2a0), +0x10 (0xc038, 0xc41c; shadow +0x268) and +0x20 (0xc348), and writes three words of the GBE capture block (controller +0xcc, offsets 0 to 8; 0xc2a8, 0xc2c4, 0xc2e4). It then calls `mvpavio_select_input`, `mvpavio_change_timing`, `mvpavio_select_output` and `mvpavio_select_genlock` and `mvpreg_cdto_wait` (0xc3bc) when the genlock changed. Returns 0. Unknown: what each path word stands for; the `config` bit fields are on the MACE video page.

- `mvpreg_gettiming` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xc564
  **Inferred.** Returns one byte of a timing record chosen by a selector: selector 0 gives the byte at +0x44; selectors 2 and 3 read the record's byte +3 (1 or 2) and give +0x24 or +0x30 for selector 2 and +0x2c or +0x34 for selector 3 (0xc58c to 0xc5f0). Any other combination returns an undefined value. `mvpreg_syncdevice_controls` calls it with the timing record at controller +0x58 and the controller bytes +0x64 and +0x66 (0xc6d4, 0xc7f0). Unknown: what the selector values stand for; the MACE video page lists the odd framelock start-of-field count as open, and this lookup is its candidate source.

- `mvpreg_syncdevice_controls` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xc5f4
  **Inferred.** Updates the output registers from the device settings, under `splhi` (0xc63c; restored 0xc76c, 0xc870, 0xc8c0). It takes the framelock and E/F source fields, the notch bit, the genlock source and delay from the settings, gets a timing byte from `mvpreg_gettiming` (0xc6d4, 0xc7f0), and stores VOUT.CONFIG (written twice when a genlock field changed, genlock reset low then high), VOUT.GEN_DLY and VOUT.VHW_CFG only when they differ from the controller's shadows (stores 0xc6b0, 0xc760 and the VHW_CFG pair on the MACE video page). It selects the genlock with `mvpavio_select_genlock` (0xc890, 0xc8e8) and waits with `mvpreg_cdto_wait` (0xc8d0). Returns 0.

- `mvp_pio_read64` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xc9b4
  **Inferred.** A 64-bit read wrapper, defined here as the weak symbol `pciio_pio_read64` as well. It raises the level with `spl7` (0xc9cc), waits `us_delay` for the word at data 0xb28 (5 in the object's data section; call at 0xc9e8), loads the doubleword at the address argument (0xc9fc), waits for the word at data 0xb2c (also 5; call at 0xca04) and restores the level with `splx` (0xca18). The strong `pciio_pio_read64` in the kernel's `pcimh.o` does the same with the delays in `ip32_pio_predelay` and `ip32_pio_postdelay`; which copy this object's `pciio_pio_read64` calls link to is unknown (the link order of the kernel build would settle it). Every MACE register read in this object goes through that name.

- `mvpsystem_ioctl` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xca34
  **Inferred.** System ioctl. Copies a 196-byte (0xc4) request in with `mvpcopyin` (0xca5c) and dispatches on the halfword at request +0 (compares at 0xca7c to 0xca8c): 601 copies the 192-byte `mvptransfer_stats` block (4 channel records of 48 bytes) into request +4 with `bcopy` (0xcb34); 602 clears it with `bzero` (0xcb54) and zeroes the word at +44 of each record (loop 0xcb68 to 0xcb78); 603 zeroes the word at +44 of each record (0xcad0 to 0xcaf8) when bit 0 of path byte +0x479 is set and otherwise zeroes the path word at +0x604 (0xcb8c). Any other value returns 0x16 (0xca94). On success the request is copied back with `copyout` (0xcb10). What the word at +44 counts is unknown; the readers of `mvptransfer_stats` in the transfer routines would settle it.

- `move_mipmap` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xcb90
  **Inferred.** Copies pixel data between a mipmap's levels with `bcopy` (0xcd68, 0xcda0), for the sizes and offsets in its arguments. Unknown: the copy loop and the level layout; the body of `move_mipmap` beyond the two `bcopy` calls would settle it.

- `mvpmipmap_move_mipmap` in `IP32/usr/cpu/sysgen/IP32boot/mvp.o` at 0xce2c
  **Inferred.** Moves a path's mipmap between buffers. It maps three tile lists with `tile_mapin` (0xceac, 0xcec8, 0xcee4; list pointers from the arrays indexed by path bytes +0xbdf to +0xbe2, flag 0x11), calls `move_mipmap` directly once per case (0xcf04, 0xcf78, 0xcff4, 0xd078; the size records are at data 3208 to 3232) and unmaps with `tile_mapout` (0xcf18 to 0xcf28, 0xcf8c, 0xd008, 0xd010, 0xd08c, 0xd094). Returns 0x16 or the result of the last call (0xce8c). Unknown: the case selection; the branch conditions before 0xcf04, 0xcf78, 0xcff4 and 0xd078 would settle it.
