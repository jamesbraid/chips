# TVO guest software: what drives the board and how Discreet selects it

## 1. The chain

| Layer | What it does for the TVO | Grade |
|---|---|---|
| Kernel (`kona`, the pipe driver) | nothing: it carries no TVO access and does not detect the option. It moves the display generator's identity word to user space like any other | established (absence; the InfiniteReality repository lists what the driver can reach) |
| Display-generator firmware | detects the option from the identity word and a probe of the chip ids 0x5e-0x60, sets the option mode word, runs the serial controller, configures the breakout box for each loaded format and forwards phase and blank | established; the serial controller's initialisation and the monitor-data request that resets it are in [section 4](#4-requests-and-the-controller-byte-by-byte) |
| X module (`konal.so`, one of four sibling modules) | adds the option channel (id 0x5e) to the screen record, applies the checker's rules, loads the `HDGVO_*.vfo` formats, sends data-format, phase and command requests | established |
| `ircombine` and the combination files | a combination names the `tvo` (slot 13) or `hdgvo` (slot 14) channel, its source rectangle and the external sync format | established; published (manual page) |
| `setmon` | checks and loads a combination or format: requires external sync for HDGVO, two channels, and the format's sync format | established |
| `gfxinfo` | prints "TVO option detected" | established; published (007-4636-001) |
| `vbob` package (VBOB Execution Environment 1.3 or later) | the flashing tools `vbob_update1` and `vbob_update2` for the breakout box | published (007-4636-001) |
| `irsaudit` | the TVO diagnostic group `-tvo`: boundary scan, VOC register and double-buffer tests, the one-wire record check | established |

### Which display request does what

A display request is the token 0x1a6 sequence: the request number, the number of payload words that the dispatch table
gives for it, and a checksum word equal to their sum. The table is `DGDispatchTable` at 0x040412c0 in `arm1.u` (IRIX
6.5.30m, file offset 0x41328), one (word count, handler) pair per number. **Established** (the table; the sender's
checksum is read from `kona.so` 0x5341a0 and is **inferred** to be the same in `konal.so`).

| Request | Payload | Handler | What reaches the TVO |
|---|---|---|---|
| 17 | 1 word, ignored | 0x0c008cb0 | [option start-up](#request-17-option-start-up) |
| 22 | 383 words | 0x0c00a9b0 | [format load](#request-22-format-word-positions-and-the-nine-packet-condition) |
| 11, 13 | 2 words, 1 word | 0x0c0115c0, 0x0c011b44 | [phase packet](#requests-11-and-13-phase-packet) |
| 31, 60 | 2 words, 1 word | 0x0c007088, 0x0c007124 | [blank packet](#requests-31-and-60-blank-packet) |
| 80 | 1 word, channel | 0x0c00d5cc | [monitor-data read](#request-80-monitor-data-read) |
| 88 (0x58) | channel, format code, flag | 0x0c00c280 | [data format](#request-88-data-format) |
| 91, 92 | 42 words, 1 word | 0x0c011d8c, 0x0c011e0c | [a host-supplied command and its reply](#requests-91-and-92-host-command-and-reply) (the X module sends [command 0xa1](#request-22-format-word-positions-and-the-nine-packet-condition) before an HD GVO load) |

Rules the X module applies to the TVO (read from the module's listing; the module is not in the registry, so
there is no firmware-registry citation): it refuses a TVO on a first-generation Onyx and on any target whose channel count is not
2; the combination tool needs an external sync source for an hdgvo channel. The display board's channel count is its identity
word bits 18 to 16 plus one: established (a firmware parse); nothing read observes the hardware's channel count.

## 2. Install and selection (what a guest needs)

- The IRIX graphics subsystem for the InfiniteReality pipe (the KONA install) carries every module above; the TVO needs nothing
  more on the host. **Established**: the format files are in `usr/gfx/ucode/KONA/dg4/vfo` (eleven `HDGVO_*.vfo`).
- The VBOB with TOI daughtercard needs its HD GVO firmware, flashed by `vbob_update1` and `vbob_update2` (the `vbob` package 1.3 or later).
  The flash can run through a DM3's LVDS link, which needs the `xtdigvid` package 1.1.1 or later. **Established** (007-4636-001).
- No OpenML or Video Library device is created for the TVO: it is not a transfer device. The published flashing note shows `dmquery`
  listing the DM3 (`xt-digvid`) and `RAD1`, and no TVO entry. **Established** (007-4636-001 p. 2).
- Eleven `HDGVO_*.vfo` format files exist on the 6.5.30 media; the X module and `setmon` name a 625-line file that is not on the
  media: the module's string is `HDGVO_720x576_5994i.vfo`, the media's file is `HDGVO_720x576_50i.vfo`. Whether that load fails is unknown (open question 6).

## 3. How Discreet selects it

Carried from the Discreet application notes; the Discreet programs were not re-read here, so every row is **inferred**.

| Item | What the notes say |
|---|---|
| `VideoPreviewDevice` | accepts `dm5`, `gvo`, `hdgvo` and `channel`. `hdgvo` selects the TVO path; `gvo` the GVO daughterboard; both are output-only and need no Video Library or OpenML device |
| Inferno 6.2.5 samples | on Onyx 3200 and Onyx 350 the `Video` line is `XT-DIGVID` (the DM3) with the DG5-2 TVO as the high-definition graphics preview |
| Combination | the installer builds `<W>x<H>+720x486_30f_hdgvo` (and `+720x576_25f_hdgvo`) combinations only when `HDGVO_720x486_5994i.vfo` exists: an `hdgvo` channel, sync format `640x486_30i` (or `768x576_25i`), external sync, global gamma, colour space `CCIR601_10`, and a source position such as 280+113 at 1280x1024 |
| Detection | Inferno finds its GVO channel by the physical port 0xc6 of the video-control extension's channel records; it has no TVO test of its own in the 4.7.2 reading, so an `hdgvo` preview relies on the combination that names the channel |
| Without the option | the checker rejects the combination ("TVO/HDGVO only works with 2 channel systems", "Onyx does not support TVO/HDGVO option board"); a mismatch disables and re-enables the output |

What a guest needs the model to present, then: a two-channel DG5-2 pipe with identity option type 3 (so `gfxinfo` prints the option line and the
checker accepts an `hdgvo` combination); the serial controller so the firmware's configuration packets complete; and nothing for DMA, interrupts or `hinv`.

## 4. Requests and the controller, byte by byte

Addresses in this section are of the display-generator firmware `arm1.u`, IRIX 6.5.30m (registry entry
`kona-arm1-6.5.30`), unless a file is named. "The record" is the firmware's channel record.

Every command packet is a length byte, a flag byte, a command byte and the payload, all after the slave address
0xee. The length byte counts the bytes after itself, so it is the payload count plus 2; the data-format packet
for a code outside 3 to 9 is an exception ([request 88](#request-88-data-format)). The flag byte is 01 in the nine
configuration packets and the data-format packet and 00 in the phase, blank and request 91 packets; its meaning is
unknown.

### Request 17: option start-up

The request has one payload word, which is ignored. The handler rebuilds the channel records and, for option type 3, calls
`dgMakeTvoFetal` (call at 0x0c009268). That sets bits 12-11 of the option mode word (bus 0x8400) to 1 and branches at
0x0c00a5ac to the controller reset, `i2c_init` (0x0c00d6fc). **Established.**

The reset pauses after every store. All stores are 32-bit: control word 0xa001 takes 0x80, data word 0xa000 takes 0x50;
control 0xa0, data 0x1c (0x14 for a controller at another word); control 0x80, then the data word is read and its low byte
must be 0x50, or the routine returns -1; control 0x80, data 0x50, control 0xc0. The caller overwrites the result at
0x0c00926c, so a failed readback does not change option start-up. A stand-in that only acknowledges bytes fails the
readback. **Established.**

The firmware also runs this handler on itself at start-up (`dgFetal`, called at 0x0c0041a4). **Established.**

Request 83 (`DoDGRqstXServerVideoInit`, 0x0c009648) does not start the TVO. It pulses a reset word only for option type
6, and rebuilds only those option channels whose table flags have bit 30 set; the TVO's three entries, {id 0x5e, 0x5f or
0x60, type mask 0x7e, type 3, flags 0} at file offset 0x41618, do not. It never calls `dgMakeTvoFetal`. **Established.**

### Request 22: format word positions and the nine-packet condition

The handler sends the nine configuration packets when the channel, word 0, is 0x5e and word 275 is nonzero (0x0c00b770 to
0x0c00b784). It then sets the record word at +0x180 to 1 (0x0c00b798) and calls `dgConfigureHDGVO` (0x0c00caa4). The loads
it makes for partner ids 0x5f and 0x60 send nothing. The sender emits words 22, 24, 21 and 303 in that order.
**Established.**

Every load stores word 21, total lines, in the record at +0x90 (0x0c00b8cc to 0x0c00b8d4), whatever word 275 holds.
The phase mode byte reads that value. **Established.**

For channel 0x5e the record word at +0x180, which also gates the [phase](#requests-11-and-13-phase-packet) and
[blank](#requests-31-and-60-blank-packet) packets, is set only by this request: word 0 equal to 0x5e and word 275 (byte
offset 0x44c, read at 0x0c00b77c) not zero; the value stored is 1. The listing has two stores at offset 0x180:

| Store | Routine | For channel 0x5e |
|---|---|---|
| 0x0c00b798 | request 22, format load | stores 1 under the condition above |
| 0x0c01092c | request 86, buffer parameters (payload word 2) | skipped: the handler returns at 0x0c010918 |

**Established** for the two stores. That no other instruction writes the word is **inferred**: no other store has an
immediate offset of 0x180 to 0x183, and the block stores through a record pointer read (resize at +0x50, vampire at
+0x80) do not reach it.

The whole 383-word layout is in the InfiniteReality repository's [LoadFormat table](https://github.com/jamesbraid/kona/blob/main/devices/dg/README.md#the-loadformat-request-383-words).
The words that matter here, with the firmware's own reads (**established**, `arm1.u` 6.5.30m; the names of words 0, 23
and 303 to 318 are the host reader's, from that table):

| Word | Meaning | Read at |
|---|---|---|
| 0 | channel (video-output chip id) | 0x0c00a9cc, 0x0c00b770 |
| 19 | frame rate x 65536 | 0x0c00cb74 |
| 20 | fields per frame; "two fields" is the value 2 | 0x0c00cf98, tested only for 1125 total lines |
| 21 | total lines per frame | 0x0c00cb34, sent from 0x0c00cef8 |
| 22 | total pixels per line | 0x0c00ceb4 |
| 23 | active lines per frame | no firmware read found in the format loader or the packet routines |
| 24 | active pixels per line | 0x0c00ced8 |
| 25 | pixel-clock divisor | 0x0c00b6e8 onwards |
| 275 | nonzero makes channel 0x5e send the nine packets | 0x0c00b77c |
| 303 | field 0's line count | 0x0c00cf28 |
| 304 | the next line-count word, field 1's in the host's field table | 0x0c00cfbc |

Word 275 is not in general a "copies another channel" word: the host sets it by channel kind. For the HD GVO slot
(combination slot 14) the X module sets it to 1 at `konal.so` 0x1465bf0, whatever the channel copies
([the loader's steps](https://github.com/jamesbraid/kona/blob/main/devices/dg/combination-files.md)). **Established.**

That same step first sends a command of its own with display request 91: `03 00 a1 b` on the wire, sent at `konal.so`
0x1465b18 to 0x1465bdc. b is 0x08 for 525 or 625 total lines and 0x80 otherwise, ORed with 3 (low form) or 0x30 (high
form) when `VbobSyncSource` is set: 08 or 0b, 80 or b0. These are the values the DM5 loader sends with the same command.
**Established.**

The frame-rate comparison constants 3928227, 1964113 and 1571291 are 59.94, 29.97 and 23.976 times 65536, rounded down
(checked by arithmetic). The firmware builds them from base constants in steps: for example `0x3bc000` plus `0x3080`
plus `0x23` gives `0x3bf0a3` = 3928227.

### Requests 11 and 13: phase packet

For channel 0x5e, and only when the record word at +0x180 is 1, a phase request sends `07 00 a3 m Vh Vl Hh Hl` after the
address byte 0xee, and writes no video-output register. **Established.**

Request 11 has two words, the channel and H, a signed 32-bit horizontal phase in hundredths of a pixel. H is saved at
record +0x16c (0x0c011758). Request 13 has one word: channel number plus one in bits 31-22 (field 0 means all channels),
sign in bit 20, magnitude in bits 19-0. **Established.**

**Vh Vl** are the low 16 bits of the two's complement of V: no clamp and no sign-magnitude form. The handler tests bit 20
(`tst r1,#0x100000`, 0x0c011b58), keeps the low 20 bits (`lsl #12`, `lsr #12`, 0x0c011b5c and 0x0c011b60), negates them
if the bit was set (`rsbne r1,r1,#0`, 0x0c011b64) and stores the 32-bit result (0x0c011b68). The packet takes
`0xff & (V >> 8)` and `0xff & V` (0x0c011a70 to 0x0c011a80). So -5 goes out as `ff fb`, a set sign with magnitude 0 as
`00 00`, and a magnitude over 32767 wraps. V counts lines: the video-output path adds it to a base value and wraps at the
total line count. **Established.**

**Hh Hl** are the low 16 bits of H divided by 100 with a signed divide that truncates toward zero (`__rt_sdiv`
0x0c040194, called at 0x0c0117f8 and 0x0c011a90; it divides magnitudes and negates the quotient when the signs differ,
0x0c0401c8 to 0x0c0401cc), then two's complement: -99 gives `00 00`, -150 gives `ff ff` and -12345 gives `ff 85`.
**Established.**

Each request sends the other's saved value: request 11 takes V from record +0x168, and request 13 takes H from +0x16c. A
request 13 for channel 1 or for all channels stores V in a shared word, not at +0x168, so a later request 11 sends the
older per-channel V. **Established.**

**Before the gate opens** the values are kept. Request 11 stores H at +0x16c (0x0c011758) before it tests the channel.
Request 13 for channel 0x5e by number stores V at +0x168 (0x0c011bb0) before it applies it. A later request on the other
axis sends that saved value. With +0x180 not 1, both requests handle 0x5e as an ordinary channel and write its
video-output registers. A V given for channel 1 or for all channels before the gate opens is in the shared word only,
so no later packet from request 11 carries it. Request 22 sends no phase packet when it sets the gate: the only phase
senders are in the request 11 and 13 handlers (0x0c011808 and 0x0c011aac). **Established.**

The mode byte m is 2 when the total line count is at most 625 on the horizontal path, at most 600 on the vertical path,
and otherwise 1. **Established.**

**The condition differs from the nine packets'.** +0x180 is set by a format load with word 275 nonzero, and nothing read
stores zero in it for channel 0x5e: request 86 writes +0x180 for other channels and skips 0x5e (0x0c010914). So after one
such load, a later load with word 275 zero sends no nine packets but phase and blank packets still go out. **Inferred**
from a search of the listing for stores at that offset. Before any such load the word is zero, so nothing is sent
(**inferred**: the records are in zero-initialised data). The horizontal handler divides by record values before it
tests the channel (0x0c0115f4 onwards); what it does for a channel never loaded is **unknown**.

What the box does with the bytes is **unknown**.

### Requests 31 and 60: blank packet

The packet is `03 00 9b 01` to blank and `03 00 9b 00` to unblank, after 0xee, for channel 0x5e with record +0x180 equal
to 1 ([the same condition as phase](#requests-11-and-13-phase-packet)). `dgBlankChannel` (0x0c006e40) sends 1 when its
caller's flag word is nonzero or bit 31 of record +0x184 is set. Partner channels 0x5f and 0x60 send nothing: the
routine tests for 0x5e alone (0x0c006fd8) and returns for them (0x0c00702c to 0x0c007040). **Established.**

Request 31 has two words, the channel and the blank flag. It stores bit 0 of the flag in record +0x184 bit 31 and calls
`dgBlankChannel` unless an all-channel temporary blank is in force (0x0c007088). Request 60 has one word (0x0c007124).
Nonzero adds one to a nesting count and blanks all channels if the count was not already positive. Zero subtracts one and,
when the count reaches zero, redraws every channel from its stored bit. The genlock and raster-board reset requests (26,
65) nest the same blank ([below](#requests-26-and-65-and-a-release-at-count-zero)). The count belongs to request 60 and the stored bit to request 31: 60(1), 60(1), 60(0) leaves
the channel blanked (0x0c007140 to 0x0c007160), and a 31 sent meanwhile only changes the bit. **Established.**

#### Requests 26 and 65, and a release at count zero

The count is the signed word at display-state offset 0x36d0. Requests 26 (0x0c005be0) and 65 (0x0c006064) each call
request 60's handler with 1 on entry and with 0 before returning, so neither leaves a count held (calls at 0x0c005bfc and
0x0c005c8c, 0x0c006088 and 0x0c0061c8). Request 26 has one word: zero also enables the genlock clocks, and bit 0 is kept
as a state flag. Request 65's table entry gives one word, which the handler does not read.

Neither builds a packet itself. The nested calls reach `dgBlankChannel`, so with the
[gate](#requests-11-and-13-phase-packet) set and no blank already held, channel 0x5e gets `03 00 9b 01` on entry and, on
release, `03 00 9b 00`, or `03 00 9b 01` if its stored blank bit is set. With a count already held, neither call sends
anything.

Request 60 with zero at count zero subtracts one (0x0c007154, stored at 0x0c007158), returns only if the result is above
zero (`movgt`, 0x0c007160), and otherwise stores zero over a negative count (0x0c007168 to 0x0c007174, `movlt` and
`strlt`). It then redraws every present channel from its stored bit (0x0c007178 to 0x0c007180), so channel 0x5e, with the
gate set, is sent a packet although nothing was held. **Established.**

### Request 88: data format

The payload is the channel, the format code and a flag. The handler (`DoDGRqstDataFormat`, 0x0c00c280) is the data-format
request for every channel: it stores the code at record +0xb0 and sets bit 20 of record +0x184 when the flag is zero.
For channels 0x5e to 0x60 it also sets bits 12-11 of the option mode word to 1 and sends `03 01 99 x` after 0xee, x being
7, 3, 4, 1, 2, 5 or 6 for codes 3 to 9. Another code sends `03 01 99` with no data byte, then stop (0x0c00c3ac to
0x0c00c978); the length byte is still 3. Record +0x180 does not gate it.
**Established.** What the codes mean is **unknown**.

### Requests 91 and 92: host command and reply

Request 91 (`DoDGRqstVBOBCommand`, 0x0c011d8c) has 42 words: a payload count n, a command byte, then up to 40 payload
bytes, one per word in the low byte. On the wire it is start, 0xee, n + 2, 00, the command byte, the n payload bytes,
stop. No send's result is tested and n is not bounded. **Established.**

Request 92 (`DoDGRqstGetVBOBReply`, 0x0c011e0c) ignores its one word. Each receive call (`i2c_recvbyte`, 0x0c00e054)
polls status bit 7 at most 30000 times and returns -1, reading nothing, if it stays set. A plain call then reads the
data word once. A "last byte" call writes 0x40 to the control word, then reads the data word twice with no poll between,
and keeps the second value. **Established.**

1. Start with 0xef, two last-byte calls into the same byte, stop. That is four data reads; the fourth is kept as the
   length L. A time-out here does not end the request, and a byte no call wrote holds old stack contents.
2. If L is 0 or 0xef, reply word 0 is 0 and nothing more is read.
3. Otherwise start with 0xef again and make one call whose value is discarded (a last-byte call only when L is 1).
4. L, capped at 40, becomes reply word 0. L calls follow, the one with index L - 2 (counting from 0) a last-byte call;
   byte i goes to reply word i + 1. Then stop. A time-out here sets word 0 to 0 and ends the loop.

The reply is type 0x1f, 0xa4 bytes (41 words). Words the loop did not write hold old stack contents. **Established.**

A stand-in that gives a new reply byte on every data read would make the firmware take the fourth byte as the length
(**inferred** from the four reads). What the box sends, and whether it restarts its reply at the second start, is
**unknown**; the box's operating firmware or a bus capture would settle it.

### The sleep tick

The firmware's sleep (`sleep`, 0x0c00437c) busy-waits until the free-running counter at ARM address 0x2000b0 has
advanced by its argument, allowing for wrap. One tick is one count of that counter. **Established.**

The host reads the same counter as the host interface's real-time clock (offset 0x200). SGI's pipe diagnostic zeroes it,
sleeps a quarter second, and divides the count by the elapsed microseconds (`irsaudit` 6.5.30m,
`probe_hip_clock_speed`, 0x1004cd0c). It fails a rate outside 20 to 60 MHz and warns "running too slow, DO NOT SHIP"
below 45 MHz. So 22000 ticks is 0.37 to 0.49 ms at 45 to 60 MHz, and at most 1.1 ms in a pipe the diagnostic passes
(**established** as what software expects). **Unknown:** the exact frequency; a count against a time base on a pipe, or
the host-interface board's clock source on a schematic, would settle it.

### Request 80: monitor-data read

The one payload word is the channel. On a display board whose family word is 1, channel 0x5e uses controller 0xa000;
channels 0 to 7 first write the monitor select to 0x8400 and use the other controller at 0x8800; any other channel, or
another family word, touches no controller (0x0c00d5cc to 0x0c00d6e0). For 0x5e the handler resets the controller and,
if the reset succeeds, calls `read_edid` (0x0c00da20). **Established.**

The writes and polls are listed [in order below](#request-80-bus-sequence).

The bus bytes are 0x9a and 0x9b (7-bit address 0x4d), not the command slave 0x77 or the usual display-data slaves 0x50
and 0x37, and no offset byte is sent. What answers is **unknown**. The reader keeps data only when bytes 0 to 7 are
`00 ff ff ff ff ff ff 00`. **Established.**

The reply is type 0x19 with 17 words (68 bytes). **Established:**

| Reply word | Good read | Reset fails, or no matching header |
|---|---|---|
| 0, 1 | 0 | 0 |
| 2, 3, 4 | data bytes 9, 10 and 11, one per word, in the low byte, upper bytes 0 | not written |
| 5 | 0 | not written |
| 6 to 16 | not written | not written |

"Not written" words are whatever the firmware's stack held, so their values are **unknown** and may be nonzero. With
nothing at 0x4d the read runs as above and the header check fails (**inferred**: the bytes an unanswered bus returns were
not observed).

The X server keeps reply word 0 and copies reply bytes 4 to 67 as the monitor's name with `strncpy`
([sender](https://github.com/jamesbraid/kona/blob/main/devices/dg/display-channels.md)). Byte 4 is the start of word 1,
which is zero, so the name is always empty and the bytes read over the two-wire bus never reach a client. **Established**
(both ends).

### Request 80: bus sequence

Controller 0xa000, channel 0x5e. "Control" is word 0xa001 (written; read as status) and "data" is word 0xa000. A delay
of 22000 [ticks](#the-sleep-tick) follows each write.
**Established** (`read_edid` 0x0c00da20) unless marked.

1. The [controller reset](#request-17-option-start-up) (`i2c_init`, called at 0x0c00d6bc). If it fails, nothing below
   runs.
2. Probe, counted six times:
   1. control 0xc1 (0x0c00da74);
   2. data 0x9a (0x0c00dacc);
   3. control 0xc5, start (0x0c00db24);
   4. read status until bit 7 is 0, at most 10000 reads (0x0c00db54 to 0x0c00db84). No acknowledge bit is tested. Any of
      mask 0x16 set (0x0c00db58) resets the controller (0x0c00db64) and repeats this probe; the count is kept, so a
      status that always has those bits loops for ever. No stop is sent for the failed try. A missing acknowledge or a
      poll that runs out is not a failure.
   5. control 0xc3, stop (0x0c00dbc0).

   No offset or other byte follows 0x9a.
3. Read:
   1. data 0x9b (0x0c00dc24); no control write comes between the last stop and it;
   2. control 0xc5, start (0x0c00dc80); the preceding stop means this is not a repeated start;
   3. one data read, discarded, with no status poll (0x0c00dcb4);
   4. 128 times, for bytes 0 to 127: read status until bit 7 is 0, at most 10000 reads (0x0c00dce0 to 0x0c00dcf8), then
      read data (0x0c00dd00). A poll that runs out still reads;
   5. after the data read of byte 126 only, control 0x40 (0x0c00dd74), then the loop reads byte 127;
4. control 0xc3, stop (0x0c00ddd4).

The 10000 limit is this routine's. The byte send and receive that the command packets use poll up to 30000 times
(`i2c_sendbyte` 0x0c00e010, `i2c_recvbyte` 0x0c00e064).

There is no repeated start and no other control write. On the datasheet's description each data read starts the next
byte, so the read of byte 126 has started byte 127 before 0x40 is written, and the refused byte is the one the last read
starts, which is never read: a slave may see 129 bytes clocked. **Inferred.**

### Controller register selects and the PCF8584 match

The data word 0xa000 reaches the register that the last control byte selected: after 0x80 the own-address register, after
0xa0 the clock register, and with serial output enabled (0x40 set, as in 0xc0) the data shift register. The reset's
readback of 0x50 is therefore the own-address byte, after the clock register was written in between. A model needs one
register behind the data word for each selection. **Inferred** from the reset's order and the datasheet's register table
below.

The access pattern is that of the Philips PCF8584, compared with its product specification of 1997 October 21. **Inferred**
for the part; the comparison itself is **established**.

| Firmware | Datasheet |
|---|---|
| reset: 0x80, own address, 0xa0, 0x1c, ..., 0xc0 | Figure 5: 0x80, own address (example 0x55), 0xa0, 0x1c, 0xc1. The firmware's last byte leaves the acknowledge bit clear; its start writes set it |
| data 0x1c, or 0x14 off 0xa000 | clock register: 12 MHz or 6 MHz input, 90 kHz bus |
| 0xc1, 0xc5, 0xc3 | idle, start, stop with serial output enabled |
| 0x40 near the end of a read ([request 80's order](#request-80-bus-sequence) differs from the single-byte routine) | acknowledge bit clear, to refuse the last byte |
| one discarded data read before received bytes | the dummy read after the address |
| status bit 7 until clear, bit 3 as no acknowledge | PIN, and last received bit |
| probe gives up on status mask 0x16 | bus error, addressed as slave, lost arbitration |

SGI's pipe diagnostic `irsaudit` runs the same reset on the controller at 0x8800 (`i2c_init` 0x10062358) and its error
text reads "PCF8584 initialization error". **Established** for that controller. Nothing read names the part at 0xa000.
