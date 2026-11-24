# SGI Visual Workstation 320 and 540: video input and output

What SGI's Windows driver `sgilivid.sys` does to the hardware, and what a model needs so that driver (and the Video for
Windows and QuickTime layers above it) loads, captures and plays. Read from the NT 4.0 build of the Digital Media 5.2.2 pack
(`sgilivid.sys` 17,648 bytes, sha256 `ecdedddb…59a3af`; image base `0x10000`, addresses below are virtual addresses) with
its CodeView symbol file `sgilivid.pdb`, which gives function names, the layout of every driver record and the driver's own
member names. The sibling `sgijack.sys` (analogue front end) and the user-mode library `sgival.dll` (which fills the records
and holds the NTSC and PAL defaults) were read the same way where this page says so. Labels follow the repository rules:
**established** is read in full from the named function; **inferred** is a reasoned reading; **unknown** is not settled.
Where a bit meaning is only the driver's own naming and use, the text says "software expectation".

Earlier pages ([nt-drivers.md](nt-drivers.md#video-capture-and-output-sgilividsys-522), [the Lithium page](../../devices/lithium/README.md#window-offsets-beyond-the-audio-file-sgilividsys-522))
list the four windows, the control pairs and the register 0 to `0x11` use. This page adds the register contents, the DMA
model, the interrupt path, the sync register, the NTSC and PAL timing, and the analogue front end.

## Answer in one table

| Question | Answer | Label |
|---|---|---|
| Which block moves video? | Four video DMA channels (two out, two in), each a 0x80-byte register file at `0xf8000000`, `0xf9000000`, `0xfa000000`, `0xfb000000`, with a time-stamp and counter pair in the Lithium audio page. The driver calls its register accessors `PIOReadLi`, `PIOWriteLiReg` and `ProgramLi*`, shares the system time counter and the pair array with the audio engine, and routes the audio engine's two sync sources from the same global sync word. So the channels are Lithium's (the DMA and pixel-format logic), not a separate PCI device. | inferred (names, shared counters; no specification held) |
| Is there a PCI function? | No. The driver makes no PCI call; it maps four fixed physical windows and asks the HAL for internal-bus levels 16 to 19. | established |
| Pixel formats and conversion | The channel converts: capture and play take a 4-bit pixel format (formats are 4, 2 or 1 byte per pixel), a per-pixel alpha byte, a dither bit (RGB 16 only per the user guide), a ten-bit byte-order bit, scaling and a square to non-square filter. The format numbers are not decoded. | register layout established; meaning of format numbers unknown |
| DMA | Scatter-gather: a 4 KiB table of up to 1024 page frame numbers per field, its 128-byte-aligned physical address written to the channel's next-descriptor register once per field from the deferred interrupt handler. No linked descriptors, no rings. | established |
| Frame and field handling | Every transfer is one field (or a frame of two fields with their own tables); each field has its own bank of six registers, even-numbered for the first field and odd-numbered for the second, reprogrammed in the deferred handler before the table address is written. | established |
| Interrupts | One level-sensitive, non-shared interrupt per channel, internal-bus levels 16 and 17 (outputs), 18 and 19 (inputs), raised on each field boundary and on a general-purpose-input change and on errors. | established for use; what raises each is the driver's reading |
| Analogue front end | On the analogue path the ITU-R 656-style digital stream comes from a decoder and goes to an encoder, both on I2C behind an I2C master at `0xff005000`: a Philips SAA7111A decoder at write address `0x48`, an SAA7121 encoder at `0x88` and a PCF8574-family expander at `0x40` (names from the driver's own chip records; details in [analog-video-option.md](analog-video-option.md)). | decoder: established that the user library names it; encoder and expander: inferred |
| Timing | Output defaults are built into `sgival.dll`: 525-line 59.94 Hz (858 clocks by 525 lines, 720 active) and 625-line 50 Hz (864 by 625). | established (defaults); the pixel clock is unknown |
| Time stamps | Each field interrupt reads the channel's time-stamp and counter pair and the system counter; the media stream counter is a 31-bit field counter. | established |
| Minimum model | Four register files that read back what is written, a writable pair array and the system counter, and no interrupts: the drivers load and open. Real capture needs field interrupts, the table walk and the pixel path. See [What a model needs](#what-a-model-needs). | inferred from the load path read below |

## The channels

`DriverEntry` (`0x10d68`) makes one global device and four channel devices, each with its own interrupt. The device names are
the driver's: `\Device\sgiliglobal`, `sgilivideoin1` (window `0xfa000000`), `sgilivideoin2` (`0xfb000000`),
`sgilivideoout1` (`0xf8000000`) and `sgilivideoout2` (`0xf9000000`), each with a symbolic link (`SGILIVI1`, `SGILIVI2`,
`SGILIVO1`, `SGILIVO2`, `SGILIVID`). `CreateDevice` (`0x1044c`) does, in order:

1. `HalGetInterruptVector` (internal bus, bus 0) for level 16 to 19 and `IoConnectInterrupt` for `LiIsr` (`0x128ac`):
   **level-sensitive**, not shared, synchronised at the highest of the four IRQLs (`FindMaxInterruptIrql`, `0x108e2`).
2. Maps the channel window (`0x80` bytes), the channel's pair in the Lithium page (8 bytes at `0xff001340`, `0xff001348`,
   `0xff001350` or `0xff001358`) and the system time counter (8 bytes at `0xff001200`) with `MmMapIoSpace`.
3. For an output channel only, writes registers 8 and 9 with `0xb408a`, 10 with `0x23f806`, 11 with `0x33f407`, 2 with 0 and
   then 3 (the 525-line defaults, decoded under [Timing](#timing)).
4. Allocates 128 queue entries of `0x90` bytes and 128 work items of `0x30` bytes.

The global device (`CreateGlobalDevice`, `0x10804`) maps `0xf8000000` for `0x90` bytes only to reach register `0x11`. After the
last channel exists `DriverEntry` writes `0xe79` to register `0x11` of that mapping (`0x10e9d`): a plain store, not a
read-modify-write. **Nothing in the load path reads a register and checks its value**, so the driver does not identify the
hardware; `InitMsc` (`0x11668`) reads register 1 once per channel start and discards it.

Register `n` of a channel is the 32-bit word at window `+8n`. `PIOReadLi` (`0x117f4`) reads and masks, `PIOWriteLiReg`
(`0x11846`) stores, `PIOWriteLiValue` (`0x11814`) reads, clears the mask bits and ORs the new bits. All three use
`READ_REGISTER_ULONG` and `WRITE_REGISTER_ULONG`, so accesses are 32 bits. All offsets below are established.

| Reg | Offset | Role |
|---|---|---|
| 0 | `+0x00` | Control. Written 0 (stop), 3 (start output), `0x1003` (start input). `LiIsr` reads it with mask 2 first and returns FALSE when that is zero. The deferred handler reads mask 1 and reports an error unless it equals 1. |
| 1 | `+0x08` | Status; see [Status](#status-register-1). |
| 2 | `+0x10` | Channel configuration; see [Configuration](#channel-configuration-register-2). |
| 3 | `+0x18` | Next descriptor address; see [DMA](#dma-model). |
| 4, 5 | `+0x20`, `+0x28` | Offset and stride of the first and second field. |
| 6, 7 | `+0x30`, `+0x38` | Output: size of the field. Input: number of table pages. |
| 8, 9 | `+0x40`, `+0x48` | Output: horizontal blank and active. Input: horizontal capture start, end, filter. |
| 10, 11 | `+0x50`, `+0x58` | Vertical timing (output) or capture window (input). |
| 12, 13 | `+0x60`, `+0x68` | Output: placement and size. Input: scale. |
| 14, 15 | `+0x70`, `+0x78` | Pixel format. |
| `0x10` | `+0x80` | Genlock delay (output). |
| `0x11` | `+0x88` | Global sync word (first window only). |

The field registers come in pairs: the first field (nFieldId 0) is programmed into registers 4, 6, 8, 10, 12, 14 and the second
into 5, 7, 9, 11, 13, 15 (`ProgramLiInputReg` `0x12ef0`, `ProgramLiOutputReg` `0x1305c`). A static table of
four-field records in `.data` (`0x135e0`, repeated per channel) lists the bit fields of the input bank (mask, shift, register
for each parity), which the repeat-field path (`CopyReg`, `0x12a60`) uses to copy registers 5, 7, 13, 15 into 4, 6, 12, 14 and back.

### Field registers as the driver composes them

Input, `ProgramLiReg` (`0x12f22`) from the capture control record (`tagVIDEOINCTRL`, 0x48 bytes):

| Reg | Value |
|---|---|
| 4 / 5 | `stride << 12 \| offset`, or 0 when the channel is in tile-memory mode |
| 6 / 7 | `nPages`, the number of pages of the field's table |
| 8 / 9 | `HStart` bits 9:0, `HEnd` 19:10, `FilterCount` 29:20, `SqNonSqFilter` 31:30 |
| 10 / 11 | `VStart` 9:0, `VEnd` 19:10, `SOF` 29:20 (the start-of-field line) |
| 12 / 13 | `HScale` 7:0, `VScale` 15:8 |
| 14 / 15 | `PixelAlpha` 7:0, `PixelFormat` 11:8, `DitherEnable` 12, `TenBitEndian` 13 |

Output, `ProgramLiReg` (`0x1308e`) from `tagVIDEOOUTCTRL` (0x50 bytes):

| Reg | Value |
|---|---|
| 4 / 5 | `stride << 12 \| offset`, or 0 in tile-memory mode |
| 6 / 7 | `PlayVSize << 12 \| PlayHLineWidth` |
| 8 / 9 | `HBlank` 9:0, `HActive` 19:10 |
| 10 / 11 | `VBlankTop` 9:0, `VActive` 19:10, `VBlankBottom` 29:20 |
| 12 / 13 | `HPlace` 9:0, `VPlace` 19:10, `HSize` 29:20, `SqNonSqFilter` 31:30 |
| 14 / 15 | `PixelFormat` 3:0, `NotchFilter` 4, `ClampExpand` 7:5, `TenBitEndian` 8 and up |
| `0x10` | `nGenlockDelay` |

`ProgramLiReg` also writes register `0x10` on every output field. The meaning of these as hardware fields (what "SOF" or
"filter count" do) is the driver's naming; the arrangement of the bits is established.

### Channel configuration (register 2)

Written twice per `InitControl` by `ProgramLiChannelInConfigRegisters` (`0x12fce`) and `ProgramLiChannelOutConfigRegisters`
(`0x1314c`), the first time with bits 1:0 clear and the second with both set. Bit positions, from the shifts in those functions:

| Input | Output |
|---|---|
| bit 2 8-bit D1 | bit 2 and up: genlock source 4:2 |
| bit 3 D1 error correction | bit 5 8-bit D1 |
| bits 5:4 video-in source | bit 6 D1 error correction |
| bits 7:6 loopback source | bits 10:7 genlock start-of-field offset for the odd field |
| bit 8 tile memory | bits 14:11 same for the even field |
| bit 9 interleaved | bit 15 tile memory |
| bit 10 coherent | bit 16 interleaved |
| bit 11 constant 1 | bit 17 coherent |
| | bit 18 constant 1 |
| bits 1:0 reset release (0 then 3) | bits 1:0 reset release (0 then 3) |

The driver's configuration records also carry `bChannelReset`, `bD1Reset` and `bGenlockReset`, which no function in the driver
turns into a store. "Reset release" for bits 1:0 is inferred from the 0-then-3 order. The three flag bits (tile, interleaved,
coherent) are copied from the record into the device (`ProgramConfig`, `0x11e1a`): tile mode makes the driver write zero offsets,
and the output's auto-repeat count is kept for the repeat-field path.

## DMA model

Established from `SendBuffer` (`0x12306`), `PhysicalAllocDescTabEntry` (`0x132b0`), `ProgramLiNDA` (`0x11866`) and
`DpcForIsr` (`0x12b82`).

- A user buffer for one field (`tagVIDBUFFER`, 0x78 bytes: address, field offset, size, frame flag, field id, then the control
  record) is turned into an MDL, probed and locked, and its **page frame numbers** (the MDL's array, not shifted) are copied into
  a table of up to `0x400` 32-bit entries; entries after the last page are zero. A zero frame number inside the range fails
  the request. The page count is `(byte offset in first page + size + 0xfff) >> 12`.
- The table is 4 KiB from non-paged pool, rounded up to 128-byte alignment, and its physical address is taken as the low 32
  bits only. The driver keeps `phys >> 4` (`PhyTabAddr`).
- To start a field the deferred handler programs the field's register bank and then writes register 3 with
  `PhyTabAddr | 4 | 2 | (second field ? 1 : 0)`. Bit 2 is read back in the interrupt handler (`NDAValid`): while it is still set the
  engine has not yet taken the pointer. The last written value is kept per field (`ulLastF1Nda`, `ulLastF2Nda`) for the
  repeat path. Bit 1 is always set; bit 0 selects the second field. Whether bit 1 is a "go" or a coherency bit is unknown.
- The engine reads the page numbers and walks the field's data from the byte offset in register 4 or 5, with the stride in the
  upper bits of the same register. The 4 KiB table caps a field at 4 MiB. The table length is register 6 or 7 on input;
  output needs only its size from register 6 or 7.
- The first field to start must be primed: `StartChannel` (`0x120ca`) writes register 0 to 0, reads status, writes register 3
  to 0, zeroes the pair (`InitMsc`) and then writes the control value. The handler programs registers for the *next* field on
  each interrupt, so at any time one table is in flight and one is pending.
- On a fatal status the handler writes 0 to registers 0 and 3, drains the queues and posts error messages.
- With auto-repeat set on an output channel and an empty queue, `RepeatLastField` (`0x12b06`) re-writes registers 4, 6, 12, 14
  (or the odd bank) and register 3 to replay the previous field.
- Cache coherence: the audio rings carry a coherent bit in the base address; the video path has a `bCoherent` flag only in
  register 2 and no address bit. How the table read and the data writes interact with CPU caches is unknown.

## Status (register 1)

Read by `LiIsr` (`0x128ac`), `DpcForIsr` and `EnqueueError` (`0x1279e`); the driver never writes it, which reads as a
read-to-clear register (inferred). The interrupt handler:

1. Reads register 0 mask 2; zero means not mine.
2. Reads status. If bit 1 is set: it reads register 3 mask 4, takes a system time stamp, the pair (`ReadMsc`, `ReadUst`), and the
   parity bit (input bit 17, output bit 12), compares it with its own field count, and when they disagree re-reads status
   with mask `0x3ef8` (input) or `0x103f0` (output), ORing the new bits into the old, until the status stops changing.
   It queues one work item (`tagDPCWORKITEM`) and requests the DPC. If bit 1 is clear but bit 12 (`0x1000`) is set it queues a
   work item with only the status (the general-purpose-input change); otherwise it returns FALSE.
3. The deferred handler (`DpcForIsr`, `0x12b82`) consumes the items: the bits that stop the channel are input bit 10 and output
   bits 8:7; the bits reported as errors while a transfer is running are input `0x2af8` and output `0x270`; input bit 12 is the
   general-purpose-input event (`ReportGpi`, `0x126e8`, which compares bit 16, the input level, with the last level and queues
   message `0x20`, `0x21` or `0x22`). On a normal field event it dequeues a finished buffer, stamps it with the time stamp and
   counter, queues a completion message and programs the next field (`ProgramLiInputReg`, or `ProgramLiOutputReg`, then
   `ProgramLiNDA`).

The driver's error messages (a number per status bit, in `EnqueueError`) are the only names the bits have: input bits 3 to 7,
9, 11, 13 map to messages 6 to 10, 12, 13, 14, bit 10 to 4; output bits 4 to 9 map to messages 16, 18, 17, 4, 4, 19, and bit 3
to 5. What each condition is (overflow, sync loss, error-correction failure) is unknown. A model can leave all of them zero.

## Interrupt sequence a model must produce

One interrupt per field per started channel, 59.94 or 50 times a second per field pair. A channel whose control register has
bit 1 clear must not raise. The status word must have bit 1 set, the right parity bit for the field and the pair words must hold
the field's time stamp and counter before the interrupt is raised (the handler reads them in the interrupt, not later). The
line is level: the handler's read of status is what lowers it (inferred; there is no other store).

## Time stamps and counters

Each channel's pair in the Lithium page is a 32-bit time stamp (word 0) and a 32-bit media stream counter (word 1: bits 31:1
the count, bit 0 a flag). `ReadMsc` (`0x115da`) reads the counter, widens it past wraps with its own high word, and returns the
bit-0 flag separately; `ReadUst` (`0x11726`) reads the stamp and extends it with the high half of the system counter at
`0xff001200` + 4 using the same three-read rule as the audio driver (`ReadSysUst`, `0x11698`), then applies a correction when the
stamp is behind the system low word and a fix-up when the stamp's low 16 bits are all ones. `InitMsc` writes zero to both words
and the driver treats the pair as writable. The time stamp is in microseconds if the system counter is (see
[the audio page](../../devices/lithium/audio.md)); the driver scales the 64-bit system read by 1000 in `ReadSysUst64`
(`0x116e8`), so the unit it reports is nanoseconds. How the hardware latches the pair relative to the interrupt is unknown. A
model can latch both words at the field boundary.

## The global sync word (register `0x11`)

`ProgramGlobalConfig` (`0x1191e`) takes a `tagVIDEOCONFIG` (0x48 bytes: for each of six groups a source select with a "set" flag,
a precision flag and an ECC flag, plus a general-purpose bit) and does a masked update of the word twice with the same value.
A group changes only if its "set" flag is non-zero. Layout (software expectation from the shifts and masks, established as use):

| Group (driver's prefix) | Bits | Fields |
|---|---|---|
| `e` (port E) | 5:0 | bit 0 valid, bit 1 ECC, bit 2 precision, bits 5:3 source |
| `f` (port F) | 11:6 | bit 6 valid, bit 7 ECC, bit 8 precision, bits 11:9 source |
| `audioSync0` | 16:12 | bit 12 valid, bit 13 precision, bit 14 ECC, bits 16:15 source |
| `audioSync1` | 17 | bit 17 source (one bit; no valid bit) |
| `gbe` | 23:18 | bit 18 valid, bit 19 precision, bit 20 ECC, bits 23:21 source |
| `ksync` | 29:24 | bit 24 valid, bit 25 precision, bit 26 ECC, bits 29:27 source |
| general-purpose output | 30 | the output's `nGPI` field: 1 clears, 2 sets, 3 toggles (`DpcForIsr` `0x12dc5` onwards) |

The load value `0xe79` sets the `e` and `f` valid bits and both sources to 7. When the process that set the `e` or `f`
group closes the global device, `VidClose` (`0x10f9c`) sets `e` to 4 and `f` to 6. The names say `gbe` is the graphics back
end's timing source (the 640x480-class display timing on a Cobalt, see [the display engine](../../devices/cobalt-graphics/display-engine.md))
and `audioSync0` and `audioSync1` are the two audio-engine sync sources (the audio engine's "video-locked sampling"
selectors: [audio page](../../devices/lithium/audio.md)). The driver's per-process members for the first two groups are `portEprocess` and `portFprocess`, so `e` and `f` are two ports of the
sync matrix (probably the two output channels' timing) and `ksync` a fifth sync output; the source numbering (what 4, 6 and 7 are) is held by `sgival.dll` (`ChangeSyncSource` `0x6006c8ec`,
`SetConfigGenlock` `0x600683a4`) and was not decoded. Genlock on a reference jack is only on the 540's SD1100 board
(user guide chapter 3).

## Timing

Defaults in `sgival.dll` (`SetVidOutDefaultControls` `0x60068758`, `SetVidInDefaultControls` `0x60068578`; `Check525Parameters`
and `Check625Parameters` check the same values), all established:

| | 525 lines (NTSC) | 625 lines (PAL) |
|---|---|---|
| Active pixels | 720 | 720 |
| Output horizontal blank, active | 138, 720 (858 per line) | 144, 720 (864 per line) |
| Output first field, top blank, active, bottom blank | 6, 254, 2 (262 lines) | 22, 288, 2 (312) |
| Output second field | 7, 253, 3 (263) | 23, 288, 2 (313) |
| Output image lines per field | 243 | 288 |
| Input capture columns | 136 to 855 | 142 to 861 |
| Input capture lines | 17 to 259 (243), start-of-field 2 | 22 to 309 (288), start-of-field 2 |

These give 13.5 MHz sampling (858 clocks per line is the ITU-R 601 NTSC line) if the pixel clock is the usual one; **the
channel's clock is not named anywhere** (unknown). The 525-line values equal the register values `CreateDevice` writes to an
output channel at load (`0xb408a`, `0x23f806`, `0x33f407`), so a freshly loaded output is already NTSC. The user guide gives
NTSC square-pixel width 640 and PAL 768 against 720 non-square, which the `SqNonSqFilter` bits select between.

## IOCTL interface (what sits above the driver)

`VidIoctl` (`0x111b2`) is the only dispatch. Control codes (device type `0x22`, buffered): `0x220000` set the channel's control
(`InitControl`, `0x12228`; input 0xe8 bytes: a `tagVIDEOCONFIG`, a `tagCHANNELINCONFIG` at `+0x48` and two input control
records at `+0x58` and `+0xa0`; output 0x104 bytes: the config, a `tagCHANNELOUTCONFIG` at `+0x48`, two output control records
at `+0x64` and `+0xb4`, then `ProgramGlobalConfig` on the global device), `0x220004` start (`StartChannel`), `0x220008` stop
(`StopChannel`, `0x121a8`), `0x22000c` send a buffer, `0x220010` receive a message (`tagVIDMESSAGE`, 0x88 bytes: message
number, time stamp, the buffer record), `0x220014`, `0x220018`, `0x22001c` read the counts of sent buffers, received buffers and
queued messages, `0x220024` return whether the device is a channel, `0x220028` and `0x22002c` write and read a register of any
window by its address (top byte picks the window, bits 7:3 the register), `0x220030` set the global sync word, `0x220034`
debug dump, `0x220038` set the genlock delay. A completion event (`kVidEvent`, named by `\BaseNamedObjects\sgilivi1` and
the like) is signalled when a message is queued. Everything above is established; message numbers beyond the error codes
(and the general-purpose-input messages `0x20` to `0x22`) were not tabulated.

## The analogue front end (`sgijack.sys`)

The control path to the analogue chips is a separate driver and is read in full on [analog-video-option.md](analog-video-option.md):
an I2C master at `0xff005000` (`0x20` bytes), a decoder at write address `0x48` (the driver's record `chip_7111A`), an encoder
at `0x88` (`chip_7121`) and a one-register expander at `0x40` (`chip_8574`). This page adds three things to it.

- **Part identification is stronger than "inferred" there.** `sgival.dll` has a function `SAA7111IsGenlockSource` (`0x6006abea`),
  and the decoder's reserved-register set (`0x01`, `0x0f`, `0x14`, `0x18`, `0x19`, `0x1d`, `0x1e`) is exactly Linux's SAA7111A rule
  (`saa711x_has_reg` in `saa7115.c`). The encoder's NTSC and PAL values written by `sgival.dll` `AnalogSetTiming` (`0x6006b1be`)
  are the SAA7127-family values in Linux `saa7127.c`. See the [decoder](../../devices/saa7111/README.md) and
  [encoder](../../devices/saa7121/README.md) pages.
- **Jack names and routing** live in `sgival.dll`: composite 1 in and out, S-video 1 in and out, SDI 1 and 2 in and out, genlock in,
  sync outputs for audio 1, audio 2, graphics and `ksync`; routing modes "passthrough", "loopback" and "duallink". The user guide
  lists composite and S-video as standard ports; the 540 additionally takes the SD1100 Serial Digital Video Interface Board
  (two SDI in, two SDI out, general-purpose in and out, reference video in and loop-through). Which channel window each jack uses
  is held in `sgival.dll` (`JackToOutputPortSource`, `SetOutputPort`) and was not decoded.
- **Defaults**: `sgival.dll` writes per-standard encoder values (subcarrier `0x21f07c1f` for 525 lines and `0x2a098acb` for 625,
  burst start and end `0x19`, `0x1d` and `0x21`, `0x1d`).

## What a model needs

Levels, from what the drivers do on load and in the first capture or play; each is inferred from the code read above.

1. **Load and open, no errors.** Map four 0x80-byte windows (the first mapped to 0x90) as 32-bit register files that read back
   what was written; make the four pair slots at `0xff001340` to `0xff00135c` and the system counter at `0xff001200`
   readable and writable; accept the load-time stores to register `0x11`; return zero for every status read. The drivers
   then load, make their devices, answer open and the control codes and never see an interrupt. Nothing is verified against
   an identity register. Time stamps read zero.
2. **The control panels and `sgival.dll` start.** In addition, `sgijack.sys` needs either a firmware that does not say the board
   exists (the board check fails and the analogue devices become inert) or an I2C master at `0xff005000` with a decoder at
   `0x48`, an encoder at `0x88` and an expander at `0x40` that acknowledge and return their chip version (decoder register 0).
   The control panel and VidCap otherwise report no jacks.
3. **Output.** Raise the channel's level every field with status bit 1 set and the right parity, latch the pair, and walk the page
   table to read the field. The frame data goes nowhere unless a display or file sink is attached.
4. **Capture.** The same plus a pixel source: for the analogue jacks a decoder model that produces fields of 720 by 243 (525) or
   288 (625) in the input channel's chosen format, written to the pages the table names. Without a source a model can write a
   constant pattern; the driver cannot tell. The decoder status register (`0x1f`) feeds the "signal present" asterisk in the
   control panel.
5. **Genlock and the SDI board.** Not needed unless the guest selects them. `video_sync_cfg` stores are accepted; the source
   numbers and the reference jack are unread.
6. **Full video.** The pixel path (format conversion, scaling, dithering, ten-bit packing), SDI status and ECC bits, the exact
   pixel clock and real sync timing for genlock.

## Open points

See [questions/visws-video-open.md](../../questions/visws-video-open.md).
