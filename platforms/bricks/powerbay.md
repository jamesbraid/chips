# Origin 3000 power bay

The power bay is the rack unit that holds the supplies for the Origin 3000 and Onyx 3000 bricks.
Its controller is reached from the L1 of a brick that runs the power-bay task. This page records what
the published SGI manuals say about the bay, what the retained IRIX 6.5.30 firmware set holds for
it, and what is unknown. It holds no register contract. Its manual citations were re-read against
the retained text of each manual in a later verification pass.

Each fact carries one label. **Established** means a published manual, or a shipped binary read
directly, states it, with the citation. **Inferred** means reasoned from established facts.
**Unknown** means not settled, with the route that would settle it.

## Physical unit and supplies

**Established as printed** (`007-4240-002` pp. 12, 202, 207). The power bay is a 3 U unit. A bay
holds up to six 950 W supplies (p. 202), and at least two must be present (p. 207). The owner's
guide also says each bay contains three or four supplies (p. 207), so the count in a given rack
follows the bricks it feeds.

**Established as printed** (`007-3938-005` pp. 99 to 101; `007-4364-003` p. 5; `007-4364-006` pp. 8,
13). The bay is managed through an L1 with `pbay` commands. The L1 command guide lists status,
firmware version, supplies, DC ports, FRUs, reset, environment, init and `serial`. The update
guides add `pbay env` and `pbay init` (003 p. 5), `pbay serial` (006 p. 8) and issuing `pbay` through
the L2 (006 p. 13). The L3 1.6 note on that page says the L2 asks each L1 which power bay it is connected to and sends a `pbay` command to a single L1 per bay, so the output appears once per bay, and adds `pbay cfg`, which lists each bay's serial number and its bricks (established as printed, `007-4364-006` printed p. 13). The bay has firmware; the L1 calls the device whose serial number `pbay serial` reads the "ICMB card" (the far end of the same link, not a separate board; see [the controller link section](#the-icmb-card-and-the-published-manuals)).

**Established as printed** (`007-4364-007` p. 7). A later L1 guide extends the `pbay` commands to
PE-bricks.

## Controller link and firmware

The bay's controller is reached from the L1 of the brick that runs the power-bay task, not from the
L2. The full byte-level account (addresses, handler routines, every record byte) is in the sysco
repository, `software/firmware/l1/power-bay-link.md`. This section states the facts a model of the bay
needs. Grades follow the sysco note: **established** means the whole routine or table was read in a
shipped image, **inferred** means reasoned, **unknown** means not settled. **Observed** and **software expectation** are as in [AGENTS.md](../../AGENTS.md), and so is **approximation**.

### Evidence

- The bay's controller image `pbay.bin` is 5,888 bytes, SHA-256
  `7428aaf3d5beffcb23fb56aa9f82c013a6f3ebbb5f41175a61781bfcf366f9c6`. It is identical in every IRIX
  6.5.14 to 6.5.30 firmware set and in the patch sets, and an RPM of the later 1.62.1 L1 set labels it
  `pbay-00.18.bin`. Header: bytes 0 and 1 are `17 00` (length `0x1700`), bytes 2 and 3 are `d5 da`, the
  16-bit big-endian sum of bytes 4 to the end (established; re-checked on this file), then an ASCII
  banner and the version bytes `00 12`.
- It decodes cleanly as MCS-51 code (every byte decodes under the MCS-51 opcode map and the code uses
  that family's timer, stack and `MOVC`/`JMP @A+DPTR` idioms). That the part is an 8051-family
  controller is **inferred**; the part number is **unknown**.
- Load address: the image is flashed from file offset 0 at controller code address `0x4000`
  (**inferred**). A linear decode of the image places all 306 absolute call and jump targets in
  `0x4000-0x56ff` on instruction boundaries at base `0x4000`, against 91, 238 and 272 of 306 at bases
  `0x3ff0`, `0x4010` and `0x4100`. Code below `0x4000` (the boot loader holding the serial receive and
  transmit code) is not in the image.
- The L1 side is the L1 1.44.0 `Fuel/PE/O300 1MB` package (package 1 of the IRIX 6.5.30 `l1.bin`),
  with the same power-bay module in the other four ColdFire packages. The host tool `flashpbay` was
  read only for its image-validation routine, which checks that image bytes 4 to 7 are the start of the
  banner text and does not check the header sum.
- No manual describes the link. The System Controllers manual `108-0241-001` is not held. The L1 and L2
  guide `007-3938-006` documents the `pbay` operator command, not the wire.

### Physical link

| Item | Value | Grade |
|---|---|---|
| Medium | one UART on the L1 (software port 1, the processor's on-chip UART 1), 19200 baud, 8 data bits, no parity, no flow control | established for the port and settings; inferred that port 1 is the chip's UART 1 |
| Framing on the L1 side | in the port's interrupt handler, selected by a settings value of 2 that the power-bay task sets; not in the transaction routines | established |
| L1 source address | 16 bits, rack number (L1 setting 1) in the high byte and bay number (setting 2) in the low byte | established |
| Bay address | `0x4400`, sent little-endian as `00 44`; the bay reports it in reply to link command `0x02` and the L1 uses `0x4400` when that reply is zero or missing | established |
| Byte stuffing | `0xa0`, `0xa5`, `0xaa` are sent as `0xaa 0xb0`, `0xaa 0xb5`, `0xaa 0xba`; the frame starts with `0xa0` and ends with `0xa5` | established |
| Start byte | the L1 sends `0xa0` and ignores everything before one; the bay's own start byte is written by its loader, not by the image | established for the L1; unknown for the bay loader |
| Direction control | the L1 clears an output-port bit for the whole transmission and sets it outside, resets the receiver when a frame ends: the shape of a half-duplex driver enable on a shared two-wire bus | inferred; the pin and transceiver are unknown |
| Public format | the stuffing matches the ICMB serial framing in the public IPMI specification | inferred (a hint) |

Frame body, little-endian 16-bit fields, offsets from the first destination byte (no start byte, no
stuffing, checksum not part of the data):

| Offset | Size | Field |
|---|---|---|
| 0 | 2 | destination |
| 2 | 2 | source |
| 4 | 1 | zero |
| 5 | 1 | control: bits 0 to 4 are a tag, bit 7 is set in a reply, the reply copies the tag |
| 6 | 1 | command |
| 7 | n | request: data (no completion code) |
| 7 | 1 | reply: completion code (`0x00` success) |
| 8 | n | reply: data |
| end | 2 | checksum |

Checksum (established, both ends): `0xffff` minus the 16-bit value of (the sum of all preceding bytes,
plus their count, plus one), sent low byte first. The L1 accepts a frame when the received checksum
plus that value equals `0xffff`. The bay ignores a request whose destination is not `00 44`, except
commands `0x02` and `0xc0`; an unknown command takes the error reply.

Worked link frames (computed from the rules above, L1 address `0x0102`, tag 5; before stuffing and
without the loader's start byte). The reply to command `0xc0` is
`02 01 00 44 00 84 c0 00 12 00 60 a0 d4 39 80 c5 fb`: the 15 body bytes sum to `0x042a`, and
`0xffff - (0x042a + 15 + 1) = 0xfbc5`, sent `c5 fb`. The `a0` in its data becomes `aa b0` on the wire,
the checksum is computed over the unstuffed bytes, and `a5` ends the frame. The reply to command
`0x02` is `02 01 00 44 00 85 02 00 00 44 e2 fe` (control tag 5; body sum `0x0112` over 10 bytes).
Inferred for the byte layout of the reply, since the loader's own start-byte handling is not in the
image; established for the handler logic.

### Link commands the bay application answers

| Code | Reply | Grade |
|---|---|---|
| `0x02` | its own address `00 44`, whatever the destination | established |
| `0x0a` | `01 08 02` | established; meaning inferred |
| `0x0b` | one byte: the bit number (1 to 8) of a one-hot internal state code, or 0; the L1 raises a transmit-hold setting to 3 for the exchange and back to 0, under which its handler reads the UART status register 1000 times after the last byte before dropping the transmitter | established; why the hold is needed is unknown |
| `0x10` | none | established |
| `0x11` | sixteen zero bytes | established |
| `0x12` | header only (the L1 sends the bay address as data; inferred an address assignment) | established / inferred |
| `0x13` | one byte `0x22` (inferred a device type) | established / inferred |
| `0xc0` | `12 00 60 a0 d4 39 80`: version `0x0012` (printed 00.18), build time `0x39d4a060` (2000-09-29 14:00 UTC if a Unix time), flash chunk size `0x80` | established; field meanings inferred |
| `0xa2` | none | established |
| `0x20` | tunnelled request, below | established |

Commands `0xc1` and `0xc2` (flash data and finish) are not in the application's table. The loader below
`0x4000` must answer them (inferred), because the application's dispatch gives them the `0xc1` error.

### Tunnelled requests (command `0x20`)

The data of a `0x20` request is an IPMI-shaped inner message and the reply data is its response. Frame
offsets:

| Offset | Request | Reply |
|---|---|---|
| 7 | inner byte 0: target byte `0x22` (the byte the bay returned for link command `0x13`) | link completion code, `0x00` |
| 8 | inner byte 1: network function shifted left two, logical unit in bits 0 to 1 (the L1 sends unit 0) | copy of request offset 7 (the "echo") |
| 9 | inner byte 2: command number | network function byte plus 4 (`0x04`, `0x14`, `0x1c`, `0x2c`) |
| 10 | first data byte | command number |
| 11 | second data byte | inner completion code, `0x00` |
| 12 | third data byte | first response data byte |

The L1 requires both completion codes to be `0x00`, the command byte to match, the response bit (bit 2 of
the network-function byte) to be set and the network function to equal the request's. It reads neither
the echo nor an address (its UART handler has already dropped a frame whose destination is neither
`0x0000` nor its own address). Every reply to a recognised pair carries the four-byte prefix (echo,
network function plus 4, command, inner completion code) after the link completion code; the tables
below list what follows.

| Pair (network function, command) | Reply after the prefix | Grade |
|---|---|---|
| `0x00,0x00` | `00 22 22 00 00` | established |
| `0x10,0x2d` | sensor reading: data byte 1 is the sensor number; reply data `00 00 <mask> 00` (see sensors) | established for dispatch and bytes; bit meanings inferred |
| `0x18,0x03` | none; runs a fixed output sequence (inferred: reset or DC-port control); the reply carries only `<echo> 1c 03 00` | established; role inferred |
| `0x10,0x23` | none: the bay answers the unknown-command error, link completion code `0xc1` with no prefix | established |
| `0x18,0x04` | `0x56 0x00` | established |
| `0x28,0x10` | `10 00 10 00` for every request: the handler reads four request bytes while overwriting them with its own reply, so it returns the reply's own command and inner completion code twice | established (by running the handler) |
| `0x28,0x11` | streamed read, below | established |
| `0x28,0x20` | `01 0c` then twelve zeros (a repository-information reply: twelve records) | established |
| `0x28,0x23` | record read, below | established |

### Record reads (pair `0x28,0x23`)

Request data from offset 10: reservation (2 bytes), record id (2), offset, count. The bay uses only the
record id low byte (offset 12) as the key and the count (offset 15); reservation, id high byte and offset
are ignored (established). Reply data: next record id (2 bytes, little-endian), then the record bytes.
Keys 0 and 1 give the same record; keys 2, 3, 4 to 9, 10, 11 and 12 give records 2 to 12; any other key
(13 and above) gets the `0xc1` error. A record's own id is its first two bytes. Records at count `0xff`
(the bytes shown follow the record id):

| Key | Next id | Record id | Length | Record bytes after the id |
|---|---|---|---|---|
| 0, 1 | `0002` | 1 | 32 | `01 02 1b 22 00 07 15 01 00 03 09 71 00 00 00 00 03 00 c0 00 00 08 81 00 00 00 00 00 00 00` |
| 2 | `0003` | 2 | 32 | `01 02 1b 22 00 01 0a 01 00 03 08 70 00 00 00 00 1f 00 c0 00 00 06 81 00 00 00 00 00 00 00` |
| 3 | `0004` | 3 | 16 | `01 12 0b 22 01 cb 00 00 00 00 15 01 00 00` |
| 4 to 9 | key + 1 | key | 16 | `01 11 0b 22 <a0 + 2(key-4)> 80 00 00 10 00 0a <key-3> 00 00` |
| 10 | `000b` | 10 | 16 | `01 11 0b 22 ac 80 00 00 10 00 15 01 00 00` |
| 11 | `000c` | 11 | 16 | `01 11 0b 22 ae 80 00 00 10 00 b0 01 00 00` |
| 12 | `ffff` | 12 | 48 | `01 01 2c 22 00 0f 14 09 00 03 03 01 00 00 00 00 00 00 00 05 00 01 01 02 00 0b 08 00 00 00 00 00 ff 00` then zeros (the header length byte `2c` makes the record 49 bytes, 5 plus 44; the table holds 48) |

The records read as IPMI sensor data records (inferred): record 1 is eight sensors numbered from 7
(entity `0x15`), record 2 six sensors numbered from 1 (entity `0x0a`, sensor type 8, discrete mask
`0x001f`), record 3 a controller locator, records 4 to 11 FRU device locators with I2C-style addresses
`a0` to `ae`, record 12 a full sensor. The L1 starts at id 0, reads five bytes to learn the record id, reads
the record with count `0xff` and a second key equal to that id, takes the next id from the first two reply
data bytes and stops at `ffff` (established).

Count rules (established, by running the handlers; `0xff` means the table size):

| Keys | Count `c` (not `0xff`) returns | `0xff` returns |
|---|---|---|
| 0, 1, 2 | `c` table bytes for `1 <= c <= 0x20`, otherwise nothing | 32 bytes |
| 3, 10, 11 | `c` bytes for `1 <= c <= 0x10`, otherwise nothing | 16 bytes |
| 12 | `c` bytes for `1 <= c <= 0x30`, otherwise nothing | 48 bytes |
| 4 to 9 | the key byte, then `c-1` bytes for `1 <= c <= 0x10`; the key byte alone for `c = 0` or `c > 0x10` | 16 bytes |

"Nothing" is an empty body (only the two next-id bytes). The L1 sends only counts 5 and `0xff`, and does
not check the body length: given an empty body it would take the record id from stale buffer bytes.

### Sensor reads (pair `0x10,0x2d`)

The reply data is `00 00 <mask> 00`; mask bits 0 to 4 are the five inputs of a group and the last byte is
always 0. Each input is read by writing a select code to port `P1`, pulsing `P3.5` low then high,
releasing `P1` to inputs and waiting for the external-interrupt routine at `0x4500` to store a snapshot of
`P1`; the handler ANDs the snapshot with a mask (established):

| Sensor | Select codes (one input each, bit 0 first) | Mask applied to the snapshot |
|---|---|---|
| 1 to 6 | `84`, `80`, `90`, `8c`, `a4` (bits 0 to 4) | `1 << (n-1)` for the first four; always `04` for `a4` |
| 7 to 14 | `94`, `98` (bits 0 and 1; bits 2 to 4 stay 0) | `1 << (n-7)` |
| 15 | writes `a8`, replies later | none |
| 0, 16 and above | error reply (`0xc1`) | none |

A bit is 1 when the masked snapshot is nonzero. What the pins carry is set by the bay's boards
(**unknown**). The L1's use of them (established for its `pbay dps` and `pbay dcport` rows and polling
task; the sensor numbering from the records is inferred): for sensors 1 to 6 (one per supply) bit 0 set means
the supply is not inserted, bit 1 fail, bit 2 predictive fail, bit 3 AC low and bit 4 selects the line
voltage label (110 V when set, 220 V when clear); for sensors 7 to 14 (one per DC port) bit 0 set means the
48 V output is off and bit 1 set means the port failed. Bit 4 of sensors 1 to 6 comes from the fixed mask
`04` (the fifth input's select code `a4` tested against snapshot bit 2), so the bay can report it set only
when that snapshot bit is set. Sensor 15 does not reply from the handler: it sets a flag and writes `a8`,
and the next time the interrupt routine runs the bay sends `<echo> 14 2d 00 <snapshot> 00`. The L1 never
requests it.

### Streamed read (pair `0x28,0x11`)

Request data: a device byte (one of `a0 a2 a4 a6 a8 aa ac ae`; any other value gets the `0xc1` error),
two more bytes (offsets 11 and 12; offset 12 is first replaced by the device's index 0 to 7) and a count
(offset 13). The handler writes `ac`, the device byte, offsets 11 and 12 and the count to `P1` with `P3.5`
strobes, sets a pending flag and returns nothing at once. Each later interrupt sample appends one byte: the
first call sends the frame header, the prefix `<echo> 2c 11 00`, the count byte and the first sample;
each further call appends one sample until `count` samples are in, after which the bay appends the
checksum and `a5`. Example, count 4 and samples `11 22 33 44`: reply
`02 01 00 44 00 85 20 00 22 2c 11 00 04 11 22 33 44 f4 fd`. A count of 0 streams 256 bytes. The bytes are
whatever the device returns (**unknown**; inferred a FRU EEPROM per device byte). This is how the L1 reads
the power-supply multirecord data, so what a real bay holds needs a capture of a bay's FRU devices or a
supply's EEPROM image (**unknown**).

### Error replies

Every error is a header-only reply (no inner prefix, no data), tag copied, bit 7 set, command echoed
(established, by running the application):

| Cause | Completion code |
|---|---|
| link command not in the table (including `0xc1`, `0xc2` if they reached the application) | `0xc1` |
| tunnelled pair not in the table, `0x10,0x23`, sensor number 0 or 16 and above, record key 13 and above, `0x28,0x11` device byte not in the list; also a `0x20` request whose network-function byte is not `00 10 18 28` while the loader status is 0 | `0xc1` |
| loader status `0xff` on a command in the table, other than `0xa2` | `0xff` (link commands header-only; a tunnelled request answers with the prefix `<stale byte> <netfn+4> <cmd> ff` and no data; a tunnelled request whose network-function byte is not `00 10 18 28` gets silence) |
| loader status `0xff` on a command not in the table | `0xc1` |
| destination not `00 44` (except `0x02` and `0xc0`) | silence |
| commands `0x10` and `0xa2` with status `0xff` | `0x10` answers header-only `0xff`; `0xa2` is silent |

The application reads a status byte the loader leaves (`0x00` normally, `0xff` when the loader flags the
frame). The loader's rule for `0xff` is **unknown** (a bad checksum is the likely cause, inferred). The
application never checks a frame's length: a request shorter than a command needs is answered from stale
buffer bytes. The application assembles its reply in place over the request bytes; handlers copy what they
need first, except `0x28,0x10`.

### Receive rules and the loader

None of the bay's serial receive and transmit rules are in the image (the loader below `0x4000` holds
them). Unknown for the bay: whether a bare `0xa0` inside a frame abandons it, a bad escape, a frame ending
inside an escape, the minimum frame length, the receive timeout (a timer-0 routine at `0x4300` reloads
`0xfc68` and counts eight ticks, about 7 ms at a 1 MHz machine cycle, the clock being unknown), and the
replies to `0xc1` and `0xc2`, erase behaviour and whether the header sum `0xd5da` is checked. A frame body
over 256 bytes cannot be held (inferred; the reply buffer lies in the 256-byte internal RAM). The L1's
own receive rules are established: it ignores everything until `0xa0`, drops a bare `0xa0` inside a frame
without restarting it, treats `0xaa` then `0xb0`, `0xb5`, `0xba` as `0xa0`, `0xa5`, `0xaa` and drops any
other byte after `0xaa`, ends a frame on `0xa5` (an empty frame is discarded), and drops a frame whose
first two body bytes are neither `0x0000` nor its own address. The framed path ignores the UART's
framing, parity and overrun error bits. It accepts a reply only with a good checksum, control bit 7 set,
equal tag and command, link completion code 0, and for `0x20` the inner checks; up to three attempts.

A flash transcript or the loader image would settle the unknown loader rules.

### Output latch

Every latch write puts a byte on `P1` and strobes `P3.5` low then high (established; 45 call sites).
Every bank-select code has bit 7 set:

| Code | Used by |
|---|---|
| `84 80 90 8c a4` | input banks for sensors 1 to 6 (`80` and `a4` also in `0x18,0x03`) |
| `94 98` | input banks for sensors 7 to 14 (also in `0x18,0x03`) |
| `a8` | sensor 15 |
| `9c` | link command `0x0b` |
| `ac` | start of a `0x28,0x11` read |
| `09` then `00`, `11` then `0a` | only the `0x18,0x03` action: each pair is written (about 1.45 million machine cycles apart) only when a flag from interrupt-time code is set, `09`/`00` for one flag and `11`/`0a` for the other |

What the latch is, which of its bits mean AC OK, DC-port enable or presence, and where the supply count
comes from are **unknown**.

### Initialisation order and status

The L1 power-bay task starts by setting status 1, opening UART 1 at 19200 baud, then waiting
`100 * bay + 300` kernel ticks, where bay is L1 setting 2 (inferred 10 ms ticks, so 3 s plus 1 s per bay
number; a zeroed settings record gives address `0x0000` and a 3 s wait). Then (established): link
command `0x10` to address 0; `0x02` to address 0, storing the replied address (zero means no bay: status 5,
and `0x4400` is used); `0x12` with that address; `0x13`; one `0x20` pair `0x00,0x00` whose reply bytes 1 to 3
are kept; when byte 1 is nonzero it is stored as the fallback device byte of FRU slot 0 if no FRU locator
for entity `0xb0` has been stored; when byte 2 is nonzero the `0x28,0x23` record loop runs until a next id of
`0xffff`. Status 2 on success.

Statuses the `pbay` command reports: 0 not initialized, 1 busy initializing, 2 ready, 3 busy try again
later, 4 busy flashing, 5 communication failure.

Flash task (established for the L1 half): request `0x92` sends command `0xc0` (chunk size capped at `0x8c`,
`0x80` when no reply); `0x93` sends command `0xc1` with payload `[count][offset low][offset high][data]`, at
most the chunk size per frame, a 4-tick pause between frames, then re-runs the initialisation; `0x94` sets
status 4 and sends `0xc2` with no data and ignores the reply. The loader half is inferred.

Retries (established for the counts; the durations are inferred): every request allows 3 transmissions
with up to 3 reads each (the first start-up request, `0x10`, has no reply and reads 0 times). After the first
transmission each further one waits 20 ticks; a write that finds a byte already waiting in the UART fails
and is retried after 1 tick, up to 100 times. A read that times out goes to the next transmission; a frame
that fails the reply checks costs a read and the next read is made without resending. A read's timeout is a
countdown loaded with 2 when armed and decremented every 100 ticks, so 1 to 2 periods, 1 to 2 s.

### Which bricks run the power-bay task

Read from the five ColdFire packages of the IRIX 6.5.30 `l1.bin` (0 `Base 1MB`, 1 `Fuel/PE/O300 1MB`,
2 `MIPS 2MB`, 3 `Legacy 2MB`, 5 `2MB`) (established). The brick-letter table of 39 entries at the start-up
routine, indexed by the letter minus `0x30`, is byte-identical in packages 0, 1 and 2.

| Arm | Does | Letters |
|---|---|---|
| A | common board start-up only | `0 4 7 8 E G O Q V` |
| B | common start-up, then the power-bay start routine | `1 2 3 5 6 : ; < = > ? @ B C D F H I J K L M N P R S T U`, and every byte outside `0` to `V` (so `% # & ! X Y`) |
| C | neither | `9 A` |

In packages 0, 1 and 2 the start routine returns without creating the task when the letter is `2` (the
compare is unreliable, inferred; no package's supported-brick string contains `2`). Packages 3 and 5 have
no table: they start it for every letter except `O`. UART 1 is closed for `0 4 7 8 9 A E Q V` and opened at
19200 baud for every other letter in packages 0 to 2; packages 3 and 5 open it for every letter except `G`
and `O`. For `G` the port set-up makes port 1 a console at 38400 baud (setting word `0x9600`; 19200 is
`0x4b00`), not the bay link. No letter that starts the task has UART 1 closed, so the task's open-failure
branch is unreachable in the shipped packages, except `G` in packages 3 and 5 (neither lists `G` as a
supported brick).

| Letter | Product | Task | UART 1 | `pbay` command |
|---|---|---|---|---|
| `C` | C-brick | starts | open | accepted |
| `I` | I-brick | starts | open | accepted |
| `P` | P-brick | starts | open | accepted |
| `X`, `Y` | X-brick, XY | starts | open | accepted (`Y` folds to `X`) |
| `N`, `&` | N-brick, power-board name | starts | open | accepted (`&` folds to `N`) |
| `R` | router | starts | open | accepted |
| `%`, `#`, `=`, `6` | PE, PX, IX, Twister | starts | open | accepted |
| `3`, `5`, `!` | no product name recorded | starts | open | accepted |
| `V` | the CG Voyager letter (see the L1 identity note; not shown to be the Onyx 3000 V-brick) | does not start | closed | refused |
| `G` | G-brick | does not start in packages 0 to 2 (starts in 3 and 5) | console at 38400 baud | refused |
| `D` | no package lists it | starts if an L1 reported it (inferred) | open | refused |
| `4` | Origin 300 node board | does not start | closed | refused |
| `0 7 8 9 A E Q` | other board types (`0` CGN Voyager, `7` and `9` Chimera, `A` IP34) | does not start | closed | refused |

The `pbay` command's brick-type string is `C356P%#=IXYRN&!` in all five packages; a refused command prints
a short error before its handler runs. Where the task is not started the status stays 0 and nothing polls.
An accepted brick that is not cabled to a bay does start the task: its first requests get no reply, the
status becomes 5, and every sub-command except `init` prints that state and fails.

### Polling and the `pbay` command

The poll runs from the flash task's queue wait with a timeout of `6000 + 100 * bay` ticks (60 s plus 1 s
per bay, inferred tick). It does nothing unless L1 setting 85 (environment-monitoring mask, four bits) is
nonzero, the status is 2 and the bay semaphore is free. A fresh settings record is zero, so monitoring
stays off until `pbay env on` stores `0x0f`. Mask bits: 0 supply presence and AC fail, 1 supply fail, 2
supply predictive fail, 3 DC ports. A sensor record with entity id `0x0a` and sensor type 8 maps its
sensors to supplies 1 to 6; entity id `0x15` and type 9 map to DC ports 1 to 8.

| Event | Text (n = supply or port) | Rule |
|---|---|---|
| presence | `Power Bay DPS n inserted` / `removed` | compared with setting 105, a persistent 6-bit expected-supply mask (bit n-1); zero means no presence messages; the present set is stored back when it differs; the first pass on a fresh record logs nothing and records the baseline; a pass finding no supply present is treated as a failed read |
| AC fail | `Power Bay DPS n AC fail, lost redundancy` | bit 3 newly set (needs mask bit 0); logged on the fourth consecutive sighting, with three immediate re-reads between |
| fail | `Power Bay DPS n fail, lost redundancy` | bit 1 newly set (needs mask bit 1); logged at once |
| predictive fail | `Power Bay DPS n predictive fail` | bit 2 newly set (needs mask bit 2); logged at once |
| DC-port fail | `Power Bay DCport n fail, lost power to brick` | bit 1 newly set on a port whose bit 0 is clear (needs mask bit 3); re-read after 100 ticks; logged on the third consecutive sighting |

Per supply the first matching test wins. The previous reading is kept in RAM and only this poll writes it
(inferred zero after reset, so a fault bit already set at the first pass counts as new). A supply reading
with bit 0 set clears the stored value; a port reading with bit 0 set is skipped and leaves it. Each message
goes through the L1's event formatter, which adds two numbers per message (presence `0xbbf`/`0x7500` and
`0xbc0`/`0x7400`; AC fail `0x1ab+n`/`0x7000+n`; fail `0x1b1+n`/`0x7100+n`; predictive
`0x1b7+n`/`0x7200+n`; DC port `0x1bd+n`/`0x7300+n`; their role is inferred and any prefix the event path adds is
unknown).

The `pbay` command has fourteen entries sharing one handler: bare `pbay`, `version`, `dps` and `dps n`,
`dcport` and `dcport n`, `fru` and `fru n`, `reset`, `env`, `env on`, `env off`, `init`, `serial`. Outputs
(established unless marked): when the state is not ready, the state text (each starts `PBay `) and the
command fails; `init` in state 5 re-runs start-up and prints `PBay ready`, in any other state `PBay already
initialized`. `version` prints `PBay FW Version %02d.%02d, Built %02d/%02d/%04d %02d:%02d:%02d` with the
version bytes second then first (the `0xc0` reply `12 00` prints 00.18) and the build date (inferred UTC,
09/29/2000 14:00:00 for `0x39d4a060`). `dps` prints per supply the digit, then `Ok`/`Low` (bit 3),
`220Vac`/`110Vac` (bit 4), `Ok`/`Failing` (bit 2), `Ok`/`Failed` (bit 1), or `Not_Present` alone when bit 0
is set. `dcport` prints per port `48V Off` (bit 0 set) or `48V On, ` then `Ok` or `Failed` (bit 1). A failed
read prints `**read error**`. `fru` prints manufacturer, product name, part number, version, serial and
manufacturing date from the streamed FRU read (an 8-byte common header, areas with checksums, the board
area's date as minutes from 1996-01-01, the multirecord area); a bad checksum prints `**FRU checksum
error**`; device slots come from the FRU-locator records (entity `0x0a` instances 1 to 6 are supplies 1 to 6
at devices `a0` to `aa`, entity `0xb0` is slot 0 at device `ae`, entity `0x15` a seventh slot at `ac` that a
negative argument selects). `reset` sends the pair `0x18,0x03` and prints `Ok` or `Timeout`. `env` prints
`Power Bay env monitoring enabled` or `disabled`, a blank line, then the full `dps` and `dcport` tables.
`env on` and `env off` print nothing and store `0x0f` or `0` in setting 85. Bare `pbay` prints a line per
stored FRU device, `<name>: x.x Amps (+/-11%)` (the arithmetic is unknown). `serial` prints a string cached
at the end of start-up from the fifth type-and-length field of the product area of slot 0's FRU
(inferred that it is the serial number); nothing if no slot 0.

### The "ICMB card" and the published manuals

The phrase "power bay ICMB card serial number" occurs once in the L1 image, as the help line of the
`pbay serial` command. That command runs the same transaction routine as every other bay request, with a
tunnelled command whose inner network function is `0x0a`, four data bytes (device, 16-bit offset, count)
and a loop over type- and length-prefixed fields ending at `0xc1`, copying out the fifth: an IPMI FRU
read (inferred from the public IPMI FRU definitions). So the "card" is the device at the far end of the same
link whose inventory the L1 reads, not a board between the L1 and the bay (established that no other
address, UART or bus is used; inferred that the device is the bay controller, since `00 44` answers;
whether it is a daughter card on the controller is **unknown**).

Published manuals do not describe the link. `108-0240-002` printed p. 2-36 says the bay's eight output
connectors carry 48 V dc, 12 V standby "and signals" to each brick over the power cable (the L1 runs on the
standby voltage, and the bay supplies 48 V only when the L1 asks); printed p. 2-49 lists the L2
controller's RS-485 port, labelled "ICMB", as "Not used". The preliminary cabling guide `108-xxxx-PR2`
printed p. 1-16 labels the L2's Molex RS-485 port "ICMB" for D-bricks (32 devices) and lists no ICMB
connector on the bay (printed p. 1-14); `108-0266-001` printed pp. 19-20 says the bay provides power
control and monitoring and has eight 48 V outputs on 21-pin connectors. That the bay link rides on the
power-cable connectors is **inferred**. Which wires, and whether several bricks share one bay line, are
**unknown** (board documentation would settle them).

## What is unknown

| Unknown | Route |
|---|---|
| Loader replies to `0xc1` and `0xc2`, erase and verify behaviour, header-sum check, what `0xc2` does | a loader image or a posted `flashpbay` transcript |
| Part number of the controller and the latch registers | board photographs or a parts list |
| What the sensor pins carry on the bay's boards | board documentation (the L1's use of the masks is above) |
| Receive rules, start byte, the status-`0xff` rule and timeouts in the bay loader | the loader image (not in `pbay.bin`; no other shipped file holds it) |
| FRU contents behind `0x28,0x11` and the `pbay` current figure | a capture of a bay's FRU devices or a supply's EEPROM image |
| Event wrapper text and the two event numbers per poll message | the event formatter's output on a console or L2 log |
| Which connector and transceiver the L1's port 1 reaches, whether the bay link is a multi-drop bus shared by several L1s, which output-port pin is the driver enable | board documentation |
| Whether the L2's RS-485 "ICMB" port serves power bays, D-bricks or neither | a captured exchange on that port or the final System Controllers manual `108-0241-001` (the preliminary cabling draft says D-bricks; the architecture manual says "Not used") |
| L1-to-L1 exchanges on the same serial hardware | the L1 firmware notes in the sysco repository (rs422 router and quad UART pages) |
