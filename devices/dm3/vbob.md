# DM3 control channel to the video breakout box

Status: **first full pass, not independently reviewed.** Grades and tags are defined in the [README](README.md). No VBOB
operating code is shipped: the software set carries the box's bootloader (version 1.1) and its FPGA images, and a
`VERSION` file that names `vbob_a.bin` and `vbob_b.bin` (1.3.21) as the operating code the update scripts flash from files
that are not present. Everything below is therefore **the host side** of the protocol; what the box does with a message,
and the replies it generates, are **unknown** unless the host's own handling shows them. The box connects to the DM3 by the
two LVDS cables ([video-paths.md](video-paths.md) section 3); the guides describe the box as carrying all SDI, analogue and
genlock connectors (G3 p. 9, GV). A published procedure uses a DM3 to flash a box faster than other routes (GV 007-4636-001).

## 1. The channel

One ioctl sends, one status flag and one event receive. All software expectation (K30 read in full; K35 and K27 carry the same
window constants `0x3800`, `0x38ec`, `0x3880`, `0x38f4` and timeout 250).

**Send (ioctl `0x68647614`).** The library builds a buffer: word 0 the command number again, word at +8 the pipe (0 or 1),
bytes +12 to +35 the 24-byte message. The kernel copies 168 bytes, requires word 0 to equal the command, dispatches on
`cmd - 0x68647601`, and rejects `pipe >= 2`. Then, in order:

1. `mutex_trylock` of the **board's** CLINK-ack lock (shared by both pipes). Failure returns errno 11 (EAGAIN), log
   `clinkack lock unavailable`.
2. Write the 24 bytes as twelve 16-bit values, byte `2k` high and byte `2k+1` low, each as a 32-bit store of the
   zero-extended value to window offset `0x803804 + 8k` (`clink_tx_message`, `k` 0 to 11), `sync` after each.
3. Set the board's "ack outstanding" halfword to 1, arm a 250-tick timeout (`xtdigvid_signal_clink`), store 1 to
   `clink_tx_doorbell` (`0x8038ec`), `sync`, sleep on the board's variable.
4. **Ack:** the status-ring service sees CLINK_XMIT_DONE (flag bit 18) in either pipe's ring, clears the halfword and wakes
   the sender; the ioctl cancels the timer, unlocks, returns 0.
5. **Timeout with the halfword still set:** unlock; store 0 to the ring-pointer word (`0x800074` for pipe 0, `0x800064` for pipe 1,
   chosen by the ioctl's pipe word), zero that pipe's 2 KiB ring and tail; return errno 11.

The library retries one send once on errno 11; a second failure, or any other errno, prints `I/O ERROR communicating with VBOB: `
and returns -1. About 250 ticks per attempt (2.5 s at 100 Hz, **inferred**), so a missing ack costs about two timeouts.

**Receive.** CLINK_RCV_DONE (flag bit 19) in a ring entry: the service reads twelve words at `0x803884 + 8k`, keeps the low 16
bits of each, stores 1 to `0x8038f4`, and posts event 512 with the 24 bytes. When the pipe's event mask lacks 512 it logs
`ignore clink data` and stores 1 to `0x8038f4` again. The library reads events with ioctl `0x68647605`.

**Which pipe's events a handle sees.** Opening a path sets that pipe's event mask to `0x200` and starts one event thread on that
pipe's node; a transfer start widens the mask to `0xfffffeff` and every exit narrows it back. A bare **jack** open has no pipe
node and no thread, so it can send but never receives a reply. So a handle sees only frames the board delivers on its own
pipe's ring. Which ring the board uses for a given frame is **unknown**.

## 2. Message frame

Zero-filled 24 bytes (names are **inferred**):

| Byte | Content |
|---|---|
| 0 | count of bytes that follow (last used index) |
| 1 | pipe selector: 0 output side, 1 input side; always equal to the ioctl's pipe word on send; a value above 1 is rejected |
| 2 | register id; bit 7 set means write (also set on unsolicited frames and replies) |
| 3.. | data |

The library never reads bytes 0 or 1 of a received frame. Reply matching: **a reply is not matched to its request**: any frame
that is not a notification lands in a 24-byte mailbox; the library's transaction waits on it with a 3 s `select` and prints
`Vbob timeout.......` on timeout. Callers treat reply byte 0 equal to 0 as failure.

## 3. Message kinds

Register ids are byte 2 without bit 7. "n" is byte 0. Path indices are those of [video-paths.md](video-paths.md) section 2.

| # | Reg | Dir | Function | n | Body | Reply |
|---|---|---|---|---|---|---|
| 1 | 0x20 | W | set TV standard | 4 | [3] = 1; [4] = 2 if the argument is non-zero else 1 (which standard is which is **unknown**) | ack |
| 2 | 0x21 | W | set genlock source | 3 | [3] one nibble, section 6 | ack |
| 3 | 0x22 | W | set timing | 18 | timing record, section 4 | ack |
| 4 | 0x24 | W | set routing (input paths) | 4 | [3] destination port, [4] source port | ack |
| 5 | 0x25 | W | set routing (output paths) | 4 | as 0x24 | ack |
| 6 | 0x25 | R | special routing | 3 | [3] route code | reply [0] != 0, [4] consumed |
| 7 | 0x26 | W | set sync-state notification | 3 | [3] = 0x80 if the argument is non-zero else 0 | ack |
| 8 | 0x26 | R | get sync state | 2 | none | section 5 |
| 9 | 0x27 | W | set input-signal notification | 3 | [1] = 1; [3] = 0x80 or 0 | ack |
| 10 | 0x27 | R | get input signal | 2 | [1] = 1 on an input handle, 0 on an output handle | section 5 |
| 11 | 0x28 | W | set output default | 3 | [3] = low nibble (argument != 1) \| high nibble (jack-control value != 1) | ack |
| 12 | 0x40 | R | get info | 2 | [1] = a pipe number | 24 bytes, not parsed by the library |
| 13 | 0x47 | W | reinitialise | 7 | [3..7] = ASCII `RESET` | ack |

Kinds 7 and 9 write the same register ids (0xa6, 0xa7 with bit 7) that the box later sends back unsolicited; they are
**inferred** to enable sync-change and input-signal notifications.

## 4. The timing record (kind 3)

Built from the library's timing row ([video-paths.md](video-paths.md) section 4) and the path parameters. Software expectation.

| Byte | Value |
|---|---|
| 0, 1, 2 | 0x12 (count 18), 0 (pipe), 0xa2 (register 0x22 with write) |
| 3 | 6 for a standard-definition timing (525 or 625), else 5 |
| 4, 5 | samples per line, big-endian |
| 6, 7 | active width |
| 8, 9 | lines per frame |
| 10, 11 | the path's active lines of field 1 |
| 12, 13 | lines per frame if the row is progressive, else the first line of field 2 |
| 14, 15 | 0 if progressive, else the path's active lines of field 2 |
| 16 | first active line of field 1 minus the first line of field 1 |
| 17 | the same for field 2 (0 if progressive) |
| 18 | clock code: 4 if the row's sampling rate equals the constant 74.18 (the table stores 74.18 for every 59.94-family HD row, an exact compare), 5 if 74.25, else 1 (the 27 MHz standard-definition rows) |

Code 4 is **inferred** to mean 74.25/1.001 MHz. With a custom format the row is ML 10's with members replaced.

## 5. Asynchronous frames and replies

The receive parser treats register ids `0xa6` and `0xa7` specially, only when **byte 3 bit 7 is set**; everything else goes to
the mailbox. Bytes 0 and 1 of those frames are **unknown**.

- **0xa6, byte 3 bit 7 (genlock sync change).** Acted on only by a pipe-0 handle and ignored when the handle's genlock source is
  INTERNAL. SD output (path 4): detected timing from byte 5, locked = byte 3 bit 0. HD output (path 1): timing from byte 4,
  locked = byte 3 bit 1. Locked sets the handle's lock mark to 1; otherwise 0 with an error status. If SYNC_LOST is subscribed,
  a transfer runs and the mark is 0: post `0x40302` with payloads `0x307012` (the detected timing) and `0xf08012` (the error
  status). Else if SYNC_GAINED is subscribed and the mark is 1: post `0x40301`, status 0, and increment the mark to 2 so a lock
  is reported once.
- **0xa7, byte 3 bit 7 (input-signal change).** Path 3 (SD input) reads byte 6, or byte 7 when `_XTDIGVID_SWAP_LINKS` is set;
  path 0 (HD input) reads byte 4, or 5. Convert with the wire table and compare with the path's video timing; equal (or the path
  timing is 1080 25PsF and the signal ML 23, a clause that can never be true) means present. A custom format accepts any detected
  timing other than NONE. A change posts `0x40304` (SIGNAL_PRESENT) or `0x40305` (SIGNAL_LOST) with payload `0x304012`.

**Wire timing codes** (software expectation, `vbobToMLtiming`):

| Wire | Name | ML | Wire | Name | ML |
|---|---|---|---|---|---|
| 0 | INTERNAL | 1 unknown | 9 | HD1080p2997 | 13 |
| 1 | NOT_PRESENT | 0 none | 10 | HD1080p30 | 12 |
| 2 | UNKNOWN | 1 | 11 | HD1080p2398 | 16 |
| 3 | NTSC | 2 (525) | 12 | HD1080p24 | 15 |
| 4 | PAL | 3 (625) | 13 | HD1080i4795 | 18 (2398PsF) |
| 5 | HD720p5994 | 27 | 14 | HD1080i48 | 17 (24PsF) |
| 6 | HD720p60 | 26 | 15 | HD1080p25 | 14 |
| 7 | HD1080i5994 | 10 | 16 | HD1080i50 | 11 |
| 8 | HD1080i60 | 9 | 17 | HD1035i5994 | 25 |

Codes 18 and above map to unknown. No wire code maps to 1080 25PsF; the VBOB cannot tell 25PsF from 50i (G3 p. 72).

**Sync-state reply (kind 8).** Byte 3: bit 0 SD locked, bit 1 HD locked, bit 2 SD illegal combination, bit 3 HD illegal
combination (names **inferred**). Bytes 4 and 5: detected-timing codes of the HD and SD genlock detectors (HD output reads
byte 4, SD output byte 5). The library's `XTDIGVID_GENLOCK_STATE` getter tests bit 0 for both paths 1 and 4 where the
notification and start-of-transfer checks test bit 1 for HD: **inferred** a copy-and-paste defect in the library. The error status
is `getSyncErrorStatus`: ML NONE gives 1 (no signal); ML UNKNOWN gives 2; else 3 (illegal combination) if the side's bit is
set, else 0. Status 4 (timing mismatch) comes from the notification and start checks when the box reports lock but the
handle's reference timing is neither AUTODETECT nor the detected timing (an HD handle asking for 25PsF is satisfied by a detected 50i).

**Input-signal reply (kind 10).** Six detected-timing codes at bytes 4 to 9. The library picks one per (path, genlock source):

| Path | Digital jack A | Digital jack B | Analog |
|---|---|---|---|
| 1 (HD output) | byte 4 | byte 5 | byte 8 |
| 4 (SD output) | byte 6 | byte 7 | byte 9 |

Any other pair returns status 4. The input paths use the same slots for their own notifications (HD input byte 4 or 5, SD input
6 or 7). Reading the slots as per-side detectors is **inferred**. The special-routing reply (kind 6): byte 0 must be non-zero;
byte 4 is stored as the library's route state. The info reply (kind 12) is returned raw and nothing parses it.

## 6. Genlock source and routing

- **Genlock source (kind 2).** The wire code is INTERNAL 0, JACK_A 1, JACK_B 2, ANALOG 3; an unknown value prints a message and sends 0.
  The library sends `8 | code` in **one nibble of byte 3 per message**: the high nibble when the handle is an HD path (`isStdDef`
  is 0), the low nibble when SD. The other nibble is 0 and the message does not read-modify-write. Bit 3 of a sent nibble is
  always set; a zero nibble is **inferred** to mean "leave unchanged". The message goes out only when the requested source
  differs from the current one. The library's genlock-source control values are JACK_A 0, JACK_B 1, ANALOG 2, INTERNAL 3.
- **Reference check at transfer start (output pipe).** If the handle's source is not INTERNAL and its lock mark is 0, the library
  reads the sync state (kind 8): lock bit clear stays unlocked with the status above; lock set with timing AUTODETECT or a
  matching timing marks it locked; lock set with another timing is TIMING_MISMATCH. Unlocked aborts the start with `Failed to
  genlock at start transfer`.
- **Routing (kinds 4, 5).** Two messages per call, register 0x24 for input paths (pipe 1) and 0x25 for output paths (pipe 0); in
  each, byte 3 is the destination port code and byte 4 the source port code:

| Path | Messages (source to destination) | Register |
|---|---|---|
| 0 HD input | 1 to 5, 2 to 6 | 0x24 |
| 2 HD graphics input | 7 to 5, 8 to 6 | 0x24 |
| 3 SD input | 3 to 5, 4 to 6 | 0x24 |
| 5 SD graphics input | 7 to 5, 8 to 6 | 0x24 |
| 1 HD output | 5 to 1, 6 to 2 | 0x25 |
| 4 SD output | 5 to 3, 6 to 4 | 0x25 |

  After an input route's second message the library sleeps 350 ms. Port codes are **inferred**: 1 and 2 the two HD serial jacks,
  3 and 4 the two SD serial jacks, 5 and 6 the two links to the board, 7 and 8 graphics-side feeds, 9 and 10 internal test
  sources (selected by environment variables `_XTDIGVID_TEST_INPUT` and `_XTDIGVID_TEST_OUTPUT`; `_XTDIGVID_SWAP_LINKS` exchanges
  the two codes of a route; none is used in normal operation). The physical jacks are labelled `HD out 1/2`, `HD in 1/2`,
  `SD out 1/2`, `SD in 1/2` (the shipped diagnostic script's loop test), with the LVDS connectors P1 and P2.
- **Valid references.** The SD output jack's reference list is AUTODETECT, 525, 625; the HD output jack's list has 525, 625 and
  every HD timing (software expectation, library tables). Whether the box enforces the guide's rule that 525 and 625 are only valid
  on the HD genlock input ([video-paths.md](video-paths.md) section 7) is **unknown**.

## 7. What a VBOB peer must supply

Software expectation unless marked.

1. Accept the transmit words (twelve halfwords at `0x803804 + 8k`) and the doorbell `0x8038ec`; raise CLINK_XMIT_DONE on either
   pipe's ring within about 250 ticks of each doorbell. One send is outstanding at a time. Whether the ack comes from the CLINK
   transmitter or the box is **unknown**.
2. For get messages (kinds 6, 8, 10, 12) place a 24-byte frame in the receive words (twelve halfwords at `0x803884 + 8k`), set
   CLINK_RCV_DONE on the ring of a pipe with an open path whose mask includes 512, and wait for the host's store of 1 to `0x8038f4`
   before the next frame (**inferred**). Reply byte 0 must be non-zero. Any frame answers any outstanding get, so unrequested
   frames can corrupt one in flight. A frame on a pipe with no open path is released and dropped.
3. Notifications (byte 2 = 0xa6 or 0xa7, byte 3 bit 7 set) are consumed by the receive thread: 0xa6 only by a pipe-0 handle,
   0xa7 only meaningful to an input path's.
4. Set messages need only the ack.
5. To run with no box at all the library supports `_XTDIGVID_NO_VBOB_SUPPORT` (CLINK pattern generator as an on-board clock).

## 8. Not read

`vbob_flash`, `vbob_update1`, `vbob_update2` and the bootloader's flash protocol (over the same ioctl); the callers of kinds 1, 7
and 9 (which ML control drives which message and what the arguments mean); the kind 6 selector table; the K35 and K27 handler
bodies (constants only); the box's operating code, which is not shipped. The first three and the callers are in shipped objects and scripts and would be settled by reading them (software only); they bear on which control sends which message, not on the wire contract above.
