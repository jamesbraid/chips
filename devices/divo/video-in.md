# DIVO video in: how the host starts a capture and what the board sends back

Status: **draft, not independently reviewed.** Companion to the [DIVO scoping datasheet](README.md) and the [LINC register map](linc-register-map.md); `B2` is the 2.4 software defined there. It answers the five questions the QEMU manual page lists as unknown for video in. Nothing here comes from a real board, so nothing is rated observed.

Grades: **established** (read in full from a shipped binary: the board firmware's own code and its debug type records, or the host code where a single access is all there is), **software expectation** (SE: the shipped host driver or the video library does exactly this; it shows what the host sends and expects, not what the board does), **inferred** (a reasoned reading, reasoning given), **unknown** (what would settle it is on [the question page](../../questions/divo-video-in.md)).

## Sources and exposure

| Tag | Object (B2 unless noted) | sha256 |
|---|---|---|
| K | `usr/cpu/sysgen/IP27boot/divo.a`, the DMA, interrupt, initialisation and ioctl members | `48c7a193…3af3` |
| V | `usr/lib32/dmedia/video/DIVO.so` (n32, linked at `0x5ffc0000`, function names present, no symbol table) | `0d506518…eb02` |
| F | `usr/dmedia/ucode/DIVO/divofw` (the board firmware, MIPS-II, unstripped, with a full debug table) | `b05f9901a95f6670df7799eb13def736a4347dc7c029f7befe93ac6baf78c577` |
| U | `usr/dmedia/bin/DIVO/divo_vidtomem`, `divo_memtovid` (the vendor's capture and playout test programs; strings only, to confirm they use the video library) | `c7e42d61…1e47` for `divo_vidtomem` |
| M | SGI *DIVO XIO Board Owner's Guide*, 007-3524-004 (chapters 1 and 2) | |

No IRIX source was read for this page. All reading is of shipped binaries, by objdump and Ghidra export (decompiler output used for navigation; every address-bearing claim below was checked in the disassembly unless it says otherwise). F carries its own debug table, which names its packet and mailbox record layouts; those names are the board's own and are used here for the layouts only. F addresses are virtual addresses in its single load segment; V addresses are virtual addresses of the linked plug-in; K entries give the function and its offset in its member.

## 1. Answers

| # | Question | Answer | Grade |
|---|---|---|---|
| 1 | Opcodes and control words of a capture | The same words as playout: control words `0x00`..`0x02` (width, lines, row dwords), `0x04`, `0x06` (capture type), `0x13` (start and stop), buffers as `0x21` and `0x24`, abort `0x26`, packer loads `0x23`/`0x25`/`0x27`. Capture type (word 6) is `1` (interleaved frame) or `4` (one field); the library maps its own value 0 to `4` and refuses 2 and 3. The reset default is `4` on the input pipe and `1` on the output pipe. | established (F), SE (host) |
| 2 | Pipe and direction | Direction belongs to the pipe, not to a word. Pipe 0 (LINC 0) is the input pipe, pipe 1 the output pipe. The board firmware reads bit 0 of its window offset `0x05000004` once at start: 1 means input. The host never says which way a buffer goes; the library puts capture paths on pipe 0 and playout paths on pipe 1. | established (F), SE (K, V) |
| 3 | Completion packet | Type `0x8000`, 32 words; section 4 lists the fields. Word 6 is the transfer size in bytes, words 7 and 8 say whether the VITC of each field is valid. | established (F), SE (K) |
| 4 | Input status | Timing, sync and drops arrive as separate event packets: sync lost `0x20` and sync gained `0x01` (with the link), timing change `0x02` (with the new timing), field dropped `0x10000`, capture failed `0x80000000`. There is no status register the host polls. | established (F), SE (K) |
| 5 | Field order and pixel order | A frame capture writes each field to alternate rows of the host buffer (a row skip of one row); which field takes the even rows is a function of dominance, timing and the field count's parity (section 6). Pixel order inside a row is set by the packer microcode named for the packing, which no host or firmware code decodes. | inferred (rows), unknown (parity name, pixel order) |

## 2. Direction and pipe

Four independent places agree.

1. **Firmware.** `video_init` (F `0x8000b600`) loads the byte at kseg1 `0xa5000004` (window offset `0x05000004`) at `0x8000b754` and tests bit 0 at `0x8000b760`: set stores 0 (`DIRECTION_IN`) into the `direction` word of the video state record, clear stores 1 (`DIRECTION_OUT`). That word (record offset `0x38`) is tested by name throughout the firmware's video code. The firmware's text also holds the strings "this is an INPUT pipe" and "Genlock control sent on input pipe". Established. One image is flashed for both pipes (the library's flash check names a single `divofw`), so the strap is what tells them apart (inferred).
2. **Kernel.** The attach routine (K initialisation member, `divo_attach`) gives the first LINC the role value 1 and the second the role value 2 for all three NIC part families (stores at offsets `0x124`, `0x134` and the sibling paths), then stores a per-pipe flag word: role 1 becomes `0x9` (present plus bit 0), role 2 becomes `0xa` (present plus bit 1) (stores at `0x788`, `0x790`, `0x798`). The error reporter `divo_handle_error` (K DMA member, `0xed4`) prints "input" when bit 0 is set and "output" otherwise. Bit 0 also selects the input branches of `divo_dma` and `check_dma` (section 3). SE.
3. **Library.** The path setup (V `divoSetupPath`, `0x5ffe9c30`; the choice is at `0x5ffea04c`..`0x5ffea164`) reads a path flag that the video-source node setup (V `divoSetupVideoSrc`, `0x5ffe3050`, store at `0x5ffe3094`) sets to 1. With the flag set the memory node gets pipe 0 and the path word that the library sends in the DMA ioctl is 0; with the flag clear it gets pipe 1 and the word is 1. So a path with a video *source* node is a capture on pipe 0, and a path with a video *drain* node is a playout on pipe 1. SE. The vendor's `divo_vidtomem` and `divo_memtovid` call the library's path calls, so they take the same choice.
4. **Packer file.** The library loads the packer microcode with a `.pb` suffix when byte 4 of its pipe record is non-zero and `.ub` when it is zero (V `divoLoadPackerFromDisk`, `0x5ffe5d00`; suffix strings at `0x5fff6a38` and `0x5fff6a3c`). That byte is bit 7 of the first word the library reads from window offset `0x07e08000` (V `0x5ffe0390`..`0x5ffe049c`). So the board reports a second input marker there, and `.pb` is the packer (video to memory) and `.ub` the unpacker (memory to video). The `.pb`/`.ub` roles are inferred from the file pairs the package holds; the marker's polarity (1 on the input pipe) is inferred from using it to pick the capture file.

The consequence for a model: the stand-in's answers to the library's start-up reads must differ per pipe. Pipe 0 reads `0x05000004` bit 0 = 1 and `0x07e08000` bit 7 = 1; pipe 1 reads both 0. If both read 0, the library picks the unpacker for a capture and, in `divoSetupVideoSrc` (`0x5ffe30c8`, `0x5ffe3258`), places the source node on pipe 1.

The DMA ioctl `0x64767325` takes 144 bytes (K `divo_ioctl`, copyin at `0x9fc`). Offset 0 is the FIFO id (0 tears the stream down), offset 12 the pool id, offset 16 the pipe as a 64-bit value (0 or 1, else `EINVAL`; the low word at 20 is the one the mailbox write takes), offset 24 a size the driver compares with the pool's size for an input pipe (`ENOMEM` if larger), offset 28 the buffer size in bytes, offset 32 the buffer count (0 means run until stopped), offset 40 non-zero for the DMRB metadata form, offset 48 non-zero sets bit 1 of the `0x13` word, and bytes 56 to 143 are an 88-byte metadata template that only an input pipe copies (K `divo_dma` `0x3ec`). SE for the offsets; the meaning of bit 1 of `0x13` and the template's content are unknown.

## 3. What the host sends for one capture

In order, per path, as the library and driver issue them (SE; the control index and value are what the library packs into opcode `0x03`, see the [register map](linc-register-map.md) section 3):

1. Stream setup, batched by the library into block sends: video standard `0x03` (0 for 525-line, 1 for 625-line), width `0x00`, lines per field `0x01`, row dwords `0x02`, compression `0x04`, capture type `0x06`, source controls (V `divoSetSrcVideoControl`, `0x5ffe3270`, writes indexes `0x05` (0 or 1), `0x07` (0 or 1), `0x0c`, `0x10`, `0x14` (1), `0x16` (14) and `0x19`; which input setting each carries is unknown), and the colour matrix by word writes to board addresses `0x07e00050` and `0x07e00054` (V `divoColorspaceSetup`, `0x5ffebdc0`). The firmware's control switch (F `vlist_evaluate`, `0x80006108`) keeps `0x00`, `0x01`, `0x02`, `0x04`, `0x06` and `0x13` as the words that move a transfer: established.
2. Packer microcode (`.pb`) by the block loads `0x23`, `0x25`, `0x27`, once per packing change.
3. The driver's DMA call (K `divo_dma`, `0x54`): the first buffer is preceded by the start word, control `0x13` with bit 0 set (K `0xb28`); then each buffer is one `0x21` word for slot 0 or `0x24` for slot 1, alternating, with the page count in bits 57:49 and the descriptor address as for playout. For an input pipe the buffer is a block the driver *allocates empty* from the media pool (K `0x498`, `dms_block_alloc`); for an output pipe it is a filled block taken from the user FIFO (`0xa1c`, `dms_fifo_deq`). The driver waits for a free block (`0x738`) when the pool is empty. SE.
4. Size rule: for an input pipe the buffer size is the ioctl's byte count, which must not exceed `0x32a000` (K `0x69c`..`0x6a8`), and the page count is `ceil(buffer bytes / 16384)` (K `0x6b8`). The firmware insists that this equals the page count it computes from its own controls and panics with a page-mismatch message otherwise (F `video_start_transfer`, `0x8000ba40`, compares `vdesc[1]` with the computed count for uncompressed video). The computed transfer size is lines-per-field times row-dwords times 4, times 2 for a frame (F `recompute_vparams`, `0x8000d700`). Established (F).
5. Stop: when the requested count is reached the driver sends control `0x13` with bit 0 clear (K `0xa4c`); abort is word `0x26` (K `0xaa4`), sent on a DMA error. SE.

**Input descriptor.** The page list is as for playout: 64-bit bus addresses of the 16 KiB pages from descriptor offset `0x50`. The header differs: the board's record for an input descriptor is `{reserved, address high, address low, checksum}`, 16 bytes (F debug table, `input` member), and the driver fills offset 0 with 0, offset 4 with the high word and offset 8 with the low word of the descriptor's own kernel address, and offset 12 with the checksum (K `0xb98`, `0xba0`, `0x8c0`..`0x8c8`). Playout uses `{length in dwords, VITC valid[2], VITC[2], address high at 0x44, address low at 0x48, checksum at 0x4c}` instead. The checksum is the negated 32-bit sum of the 20 header words and two words per page, computed with the checksum word zero (K `0x0`). Established for the layout; SE for the host's values.

## 4. The completion packet

One 128-byte ring entry per captured buffer, the same entry shape as every packet ([register map](linc-register-map.md) section 6): word 30 holds a sequence number the board counts up (F `host_interrupt`, `0x80006cbc`; the host initialises it to `0xffffffff`), word 31 is 1 when the entry is valid.

| Word | Field | Value | Grade |
|---|---|---|---|
| 0 | type | `0x8000` | established |
| 1 | slot | 0 or 1: the buffer word's slot, taken from the descriptor's record (`index`, set to 0 for `0x21`, 1 for `0x24`) | established |
| 2, 3 | board clock, high then low | the clock latched at the field interrupt (window `0x05000600`/`0x05000604`) | established (source), inferred (unit: nanoseconds after the host's offset, from the library's conversion) |
| 4, 5 | media stream count, high then low | counts fields (F `rpc_msc_thread`, `0x800089f0`): a frame transfer advances it by 2, a field transfer by 1, and for input its low bit is kept equal to the firmware's field-bit word (record offset `0x3c`) | established |
| 6 | size | the transfer size in bytes (section 3 item 4), not the host's buffer size | established |
| 7 | VITC valid, field 0 | 1 if a VITC line passed its CRC (the first line is tried, then the second) and bit 2 of window offset `0x05000400` is clear | established (code), unknown (that bit's meaning) |
| 8 | VITC valid, field 1 | always 0 in the capture path read | established |
| 9..15 | VITC block 0 | 28 bytes: hour, minute, second, frame, time-code type, even-field flag, user type, drop-frame flag, colour-lock flag, 4 user bytes (F `video_in_pack_vitc`, `0x8000e354`) | established for the fields, inferred for their byte offsets (taken from the debug table's 28-byte record) |
| 16..22 | VITC block 1 | present in the layout, never filled by the capture path | established |
| 23 | SDTI valid | 1 when the SDTI mode word is non-zero | established |
| 24 | SDTI word | the SDTI status word | established |
| 25..29 | unused | | established |

The driver reads word 6 as the captured byte count (K `check_dma` `0x824`, `0x968`..`0x974`): if the block is more than one page longer than word 6 it splits the block and returns the unused tail to the pool (`dms_block_split`, `0xa28`). It copies words 9 to 15 (if word 7 is non-zero), 16 to 22 (if word 8 is), and word 24 (if word 23 is) into the metadata that goes to the application with the buffer (K `divo_fill_metadata` `0xb60`, `divo_fill_DMRB_metadata` `0xa94`), and it takes the clock and stream count from words 2 to 5 (K `check_dma` `0x9a4`..`0x9d0`). SE. The other fields of the packet are not used by the host.

A capture that fails sends type `0x80000000` instead, with words 1 to 6 as above and words 7 and 8 zero (F `video_transfer_error`, `0x8000edc0`); the driver copies the clock and count from it, then posts event `0x10000` (input pipe) or `0x20000` (output pipe) and event `0x80000000` (K `check_dma` `0x8c4`..`0x924`). Established (F), SE (K).

## 5. Input status, timing and drops

All of these are packets in the same ring, 8 to 20 bytes, with the type in word 0. A capture raises them as follows. Established unless marked.

| Type | Meaning | Words | Source |
|---|---|---|---|
| `0x20` | sync lost on a link | word 1: link, 1 = A, 2 = B | F `rpc_update_vphase`, `0x800088e8`; also counts `loss_sync_count` |
| `0x01` | sync gained on a link | word 1: link as above | F `rpc_update_vphase`, `0x8000897c`; counts `got_sync_count` |
| `0x02` | input timing changed | word 1: the new timing, 0 = 525-line, 1 = 625-line | F `rpc_prom_program`, `0x800092ac`..`0x80009560` |
| `0x10000` | a field was dropped (no buffer was queued while the stream ran) | words 1 to 4: board clock high and low, stream count high and low | F `video_send_skip_repeat`, `0x80010d2c`'s caller path and `video_in_linc_eof`, once per field time in the drop state |
| `0x100`, `0x200` | field interrupt, by the field bit | word 0 only | F `rpc_msc_thread`, `0x800089f0`, `0x80008d68`..`0x80008d98` |
| `0x80000000` | capture failed | section 4 | F |
| `0x80` | firmware error report with a code (F debug table: 18 and 20 are the input link A and B overflows, 19 and 21 the output underflows, 53 the firmware panic, 55 a bad timing) | word 1: code | F `ilistnx_evaluate` (`0x80005a34`), K `evaluate_int_packet` |

The plug-in turns each kernel event bit into a small event number (V `0x5ffe1920`, called from `divoWakeupHandler`, `0x5ffe2240`; derived by tracing every compare): `0x02` to 10, `0x20` to 6, `0x100` to 13, `0x200` to 14, `0x400` to 16, `0x1000` to 23, `0x4000` to 6, `0x8000` to 11, `0x10000` to 9, `0x20000` to 12, `0x40000` to 10, `0x80000` to 10, `0x80000000` to 23 and `0x80` to 12; `0x01` and the bits not listed map to none. SE. Which VL event name each number is stays unknown, because the VL header that numbers them is not held in an RE root; the owner's guide names the events but not their numbers.

**Two packet types the host table reads differently.** The firmware sends `0x10000` and `0x20000` only as the field skip and repeat packet above (F `video_send_skip_repeat`, `0x8000f2d8`, which refuses any other type), and the driver handles them as a clock and count update that wakes the readers of the clock pair (K `evaluate_int_packet` `0x3dc`..`0x41c`). The firmware's reply to a register read, opcode `0x10` or `0x12`, is type `0x04000000` with the value in word 1 and a return code in word 2 (F `interface_init`, `0x80003ca8`..`0x80003cb4`, record `getval`), which the driver stores beside the consumer-index shadow and signals (K `0x678`..`0x698`). The [DIVO register map](linc-register-map.md) section 6 lists `0x10000` and `0x20000` as the synchronous reply, and a stand-in built from it answers reads with those types. This page does not settle which the host's read path accepts; both packets wake a waiter, so a guest may take either. A stand-in that sends the skip packet type as a read reply would also appear to the host as a dropped field on a capture. Inferred; see the question page.

**Timing.** The board senses the input standard itself: the firmware reads window offset `0x07e08054` and treats bit 6 set as "no usable input" and bit 7 as the standard (1 for 625-line), compares it with its current timing, and on a difference reprograms the receiver and sends `0x02` (F `rpc_in_detect_different_timing`, `0x80008e98`). Its watchdog thread (F `rpc_in_watchdog_thread`, `0x8000b080`) declares the input changed when the field counter has not moved for 25 sleeps. Established for the code; the bit meanings are inferred from the use. The host reads *one* word at path creation: bit 3 of window offset `0x07e08004` selects 625-line (V `0x5ffe3110`..`0x5ffe3138`). SE. After that the library only sets timing, and the guide's "read-only" source timing is the library's own value, not a later read.

**Drops.** The firmware's video state (F `vstate_evaluate`, `0x8000135c`; states pre-roll, loss recovery, no transfer, trigger wait, transfer-with-drop, transfer) sends `0x10000` from the end-of-field routine while in the drop state, and enters it when the stream is running with no descriptor queued (F `video_start_transfer`). So a model's drop packet is one per field time while the stream is on and the host has no buffer outstanding. Established for the packet, inferred for the exact entry and exit conditions (the state function was read in navigation only).

## 6. Field order and pixel order

A capture with capture type 4 programs one DMA per field into consecutive pages (F `video_in_vip_program_dmas`, `0x8000f3d0`). A capture with type 1 (F `video_frin_vip_program_dmas`, `0x80012540`) programs each field with a row stride and skip equal to the row length (stride and skip words set to words-per-scanline at `0x800126b4`..`0x800126bc`), so a field's rows land on alternate rows of the buffer, and the second field fills the other rows. Which rows a given field takes is the predicate `((dominance == 0) != (timing == 0)) != ((field count & 1) == 0)` (the second field's rows are offset by one row when it is true). Read from the decompiler and the disassembly of the setup only; the mapping from that predicate to "field 1 on the odd lines" is **inferred** to follow the library's `F1`/`F2` dominance names and was not traced. The byte order and the component order inside a row come from the packer microcode the host loads, selected by packing name (V `divoLoadPackerFromDisk`); neither the firmware nor the driver decodes it. The guide's appendix C gives each packing's memory layout without a direction, so the playout figures are inferred to hold for capture, **unknown** to the extent the `.pb` microcode could differ.

## 7. What a capture model needs

Smallest change to a stand-in that treats every `0x21`/`0x24` as playout:

- keep the pipe's direction (pipe 0 input) and answer the start-up reads accordingly (section 2);
- on a `0x21`/`0x24` word for an input pipe, write the frame into the descriptor's pages instead of reading them, size it from the controls (section 3 item 4), then send the `0x8000` packet of section 4, with the board clock and stream count as for playout;
- send `0x10000` when a stream runs with no buffer outstanding, `0x20`/`0x01`/`0x02` when the source model loses or regains sync or changes standard;
- answer the library's one timing read (bit 3 of `0x07e08004`) from the source's standard.

The rest, including the dominance/row rule and the VITC contents, is on the question page.
