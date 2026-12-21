# SGI Visual Workstation 320 and 540: video input and output

What SGI's Windows driver `sgilivid.sys` does to the hardware, and what a model needs so that driver (and the Video for
Windows and QuickTime layers above it) loads, captures and plays. Read from the NT 4.0 build of the Digital Media 5.2.2 pack
(`sgilivid.sys` 17,648 bytes, sha256 `ecdedddb…59a3af`; image base `0x10000`, addresses below are virtual addresses) with
its CodeView symbol file `sgilivid.pdb`, which gives function names, the layout of every driver record and the driver's own
member names. The sibling `sgijack.sys` (analogue front end) and the user-mode library `sgival.dll` (which fills the records
and holds the NTSC and PAL defaults) were read the same way where this page says so. Labels follow the repository rules:
**established** is read in full from the named function; **inferred** is a reasoned reading; **unknown** is not settled. **Observed** and **software expectation** are as in [AGENTS.md](../../AGENTS.md), and so is **approximation**.
Where a bit meaning is only the driver's own naming and use, the text says "software expectation".

Related pages ([nt-drivers.md](nt-drivers.md#video-capture-and-output-sgilividsys-522), [the Lithium page](../../devices/lithium/README.md#window-offsets-beyond-the-audio-file-sgilividsys-522))
list the four windows, the control pairs and the register 0 to `0x11` use. This page adds the register contents, the DMA
model, the interrupt path, the sync register, the NTSC and PAL timing, and the analogue front end.

## Answer in one table

| Question | Answer | Label |
|---|---|---|
| Which block moves video? | Four video DMA channels (two out, two in), each a 0x80-byte register file at `0xf8000000`, `0xf9000000`, `0xfa000000`, `0xfb000000`, with a time-stamp and counter pair in the Lithium audio page. The driver calls its register accessors `PIOReadLi`, `PIOWriteLiReg` and `ProgramLi*`, shares the system time counter and the pair array with the audio engine, and routes the audio engine's two sync sources from the same global sync word. So the channels are Lithium's (the DMA and pixel-format logic), not a separate PCI device. | inferred (names, shared counters; no specification held) |
| Is there a PCI function? | No. The driver makes no PCI call; it maps four fixed physical windows and asks the HAL for internal-bus levels 16 to 19. | established |
| Pixel formats and conversion | The channel converts: capture and play take a 4-bit pixel format (formats are 4, 2 or 1 byte per pixel), a per-pixel alpha byte, a dither bit (RGB 16 only per the user guide), a ten-bit byte-order bit, scaling and a square to non-square filter. The format numbers are tabulated below. | register layout established; format numbers decoded to a family in [Pixel formats](#pixel-formats-colour-conversion-and-scaling) (inferred; three of eleven named by diagnostics) |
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
into 5, 7, 9, 11, 13, 15 (`ProgramLiInputReg` `0x12ef0`, `ProgramLiOutputReg` `0x1305c`). `CopyReg` (`0x12a60`) copies registers 5, 7, 13, 15 into 4, 6, 12, 14 (or the reverse) whole for the repeat-field path. A table in `.data` at `0x135e0`
holds ten records of four words (mask, shift, first-field register, second-field register) that name the input bank's bit fields:
bits 9:0 and 19:10 of registers 8 and 9 (capture start and end), the same two fields of 10 and 11 (lines), bits 7:0 and 15:8 of 12 and 13
(horizontal and vertical scale), bits 7:0 and 11:8 of 14 and 15 (alpha and format), and bits 12 and 13 of 14 and 15 (dither and ten-bit order). The four-word window address array
sits at `0x13680` (`0xf9000000`, `0xf8000000`, `0xfb000000`, `0xfa000000`, which `VidIoctl` indexes by channel).
The ten-record block spans `0x135e0` to `0x1367f` (0xa0 bytes). A raw dword scan of the image finds no direct reference to it, so whether the driver uses it is unknown; indirect access is not excluded.
The window array is read at `0x11440` to `0x11466`, and from `0x11357`, `0x11376`, `0x113e0`, `0x11400` and `0x1143a`; its extent is `0x13680` to `0x1368f` (sgilivid.sys 5.2.2 NT 4.0, sha256 `ecdedddb…`).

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
sync matrix (probably the two output channels' timing) and `ksync` a fifth sync output; the port codes (4 to 7) are decoded in [Sync sources and genlock](#sync-sources-and-genlock-from-the-library) (`JackToOutputPortSource` `0x60068270`). Genlock on a reference jack is only on the 540's SD1100 board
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
channel's own clock is not named in any driver** (unknown), but the product's rate is only inferred from the guide: see [Pixel clock](#pixel-clock). The 525-line values equal the register values `CreateDevice` writes to an
output channel at load (`0xb408a`, `0x23f806`, `0x33f407`), so a freshly loaded output is already NTSC. The driver gives the channel no PAL or NTSC select: 625-line operation reaches the hardware only as values in the output timing registers, and the output field clock follows them (observed with the NT 4.0 driver on the model, 2026-11-30; the hardware's own use of the registers is unknown). The user guide gives
NTSC square-pixel width 640 and PAL 768 against 720 non-square, which the `SqNonSqFilter` bits select between.

## Pixel formats, colour conversion and scaling

Added from `sgival.dll` (66,320 bytes), `sgicolor.dll` (131,856 bytes, sha256 `2b96f481…`) and the diagnostic `viddiag.exe` (61,712 bytes, sha256 `99b5b7dd…`) of the same
Digital Media 5.2.2 NT 4.0 pack, read in Ghidra with their symbol files; `viddiag.exe` has its own copy of every conversion and a reference scaler, which is what
a model has to match. The hardware arithmetic itself is not documented anywhere held, so everything below is what software demands of the hardware
(software expectation) unless a row says otherwise.

### Pixel formats

`MakeDmControl` (`sgival.dll` `0x6006a0ae`, jump table `0x6006a2ab`) turns the hardware format number into two library codes: a packing code and a second code that
sgicolor's `SetPacking` (`0x60003250`) and `GetSize` (`0x60006470`) treat as a sample type. The library's own enumerator names are not in any file held (only the type name `DMimagepacking`
appears in the symbols), so the families below come from how `sgicolor.dll` sizes and classifies each code.

| Format | Bytes per pixel (`GetPixelSize` `0x60067df2`) | Packing, second code | What it is | Grade |
|---|---|---|---|---|
| 0 | 4 | `0x28`, `0x14` | 8-bit RGB with alpha; viddiag names it "8-bit RGBA", and its converters read and write the bytes in memory order R, G, B, A (`ConvertToRGBA8` `0x4055ee`, `CbYCrY10_To_RGBA8` `0x40565a`, which stores alpha `0xff` when converting video) | software expectation |
| 1 | 4 | `0x50`, `0x14` | four bytes at 8 bits; sgicolor puts `0x50` with the RGB codes, but the library's range checks (see [PAL](#pal)) restrict only formats 0, 2 and 3 to the colour-converted picture area, so it may not be a converted RGB form | unknown (the two readings disagree) |
| 2 | 4 | `0x1b`, `0x14` | four-byte 8-bit RGB; the VidCap preset "Uncompressed 32 bit BGRA" programs format 2 (traced in a model run), so the order is B, G, R, A | software expectation (the preset's number comes from a model run's register trace, not from hardware) |
| 3 | 2 | `0x8c`, `0x0a` | 16-bit packed RGB (sgicolor sizes `0x78`, `0x82`, `0x8c` as two bytes and sets the packed sample type `0x0a`); one of three formats (3, 7, 10) that get the dither-or-ten-bit flag; the guide's "SGI 5551" preset is the likely user | inferred |
| 4 | 2 | `0xaa`, `0x14` | 8-bit 4:2:2, byte order Cb, Y, Cr, Y; viddiag names it "8-bit YCbCr 4:2:2" and `ConvertFromCbYCrY10` case 4 (`0x4054b6`) takes the bytes in that order | software expectation |
| 5 | 2 | `0xb4`, `0x14` | a second 8-bit 4:2:2 byte order (sgicolor groups `0xaa`, `0xb4`, `0xbe` as two-byte 4:2:2 and `0xc8` as 4:2:0) | inferred |
| 6 | 4 | `0xa0`, `0x14` | YCrCb with a fourth component, four bytes (sgicolor puts `0xa0` in the YCrCb group at four bytes); the form the guide's "Jack carries Alpha" output needs | inferred |
| 7 | 4 | `0xaa`, `0x1e` | the 10-bit 4:2:2 format: the same packing as 4 with sixteen-bit containers, which sgicolor doubles to four bytes; viddiag "10-bit YCbCr 4:2:2" | software expectation |
| 8 | 4 | `0xd2`, `0x0a` | four bytes; sgicolor's packing switch has no case for `0xd2`, so no family follows from the library | unknown |
| 9 | 1 | `0xdc`, `0x14` | one 8-bit component (sgicolor's luminance-only group, one byte) | inferred |
| 10 | 2 | `0xdc`, `0x1e` | one component in a sixteen-bit container (the ten-bit counterpart of 9) | inferred |

The byte sizes of all eleven agree with what sgicolor computes from the two codes (4:2:2 and luminance doubled by the `0x1e` code), which is the cross-check behind the "inferred" rows. A format's second code
`0x1e` is exactly the formats the hardware calls ten-bit (7 and 10); `TranslateInControlToLi` (`0x600692b4`) and `TranslateOutControlToLi` (`0x60069608`) set the dither-or-ten-bit flag only for formats 3, 7 and 10.

**Ten-bit packing (format 7).** Each pixel is two little-endian sixteen-bit words in memory: word 0 is chroma (Cb on even pixels, Cr on odd ones), word 1 is luma. viddiag fills only the high byte of each word
(the 8-bit value shifted left by 8) and reads it back with a shift right by 8 (`ConvertToCbYCrY10` `0x405552`, `CbYCrY10_To_RGBA8` `0x40565a`), so the sample sits in the top bits of the word with the low bits zero
for 8-bit sources (software expectation). What the "ten-bit byte order" bit (input bit 13, output bit 8 and up) swaps is not shown by any code; the diagnostic never sets it (unknown): settle it from the Digital Media SDK header or documentation that defines the flag, or a `sgicolor.dll` packing routine that reads it, matched code by code.

### Blank level (digital)

viddiag decides that a captured field is blank when the 32-bit pattern `0x10008000` fills it (`IsBlank` `0x40526a`: up to 50 words, blank unless 20 differ). In format 7 that is word 0 `0x8000` (chroma 128) and word 1 `0x1000` (luma 16), the
ITU-R 601 studio black at 8-bit precision. The colour test loops on capturing until the field is not blank (`OnColor` `0x4087f2`), then compares the whole buffer byte for byte, so the input must return exactly this black
until the first output field arrives through the loopback, and the loopback delay is whatever number of blank fields that takes (software expectation; the delay itself is unknown). The analogue blank-level control in the control panel (`ChangeBlankLevel` `0x6006c634`) sets control `0x75` of the library's encoder table (the chip at I2C write address `0x88`), so it is an encoder setting and not a channel register.

### YCbCr to RGB and back

viddiag's converters (`CColorConvert`, `YCrCbToR` `0x405394`, `YCrCbToG` `0x4053c0`, `YCrCbToB` `0x4053f8`, `RGBToY` `0x405424`, `RGBToCr` `0x405454`, `RGBToCb` `0x405484`) use integers scaled by 1024 and C-style truncating division:

| Direction | Formula (8-bit values) |
|---|---|
| to RGB | R = clamp((1192 Y + 1634 Cr - 227712) / 1024); G = clamp((1192 Y - 832 Cr - 401 Cb + 139264) / 1024); B = clamp((1192 Y + 2066 Cb - 283008) / 1024); clamp is 0 to 255 |
| from RGB | Y = (263 R + 516 G + 100 B + 16896) / 1024; Cr = (450 R - 377 G - 73 B + 131584) / 1024; Cb = (450 B - 298 G - 152 R + 131584) / 1024; no clamp (the result is cast to a byte) |

These are the studio-swing ITU-R 601 matrices (luma 16 to 235, chroma 16 to 240, offsets include a half-step for rounding). Chroma siting is the standard one: the Cb and Cr pair stored at pixels 2k and 2k+1 belongs to luma sample 2k.
Going to RGB, an odd pixel takes the average of its two neighbouring chroma samples (integer halves) and the last pixel of a line repeats the previous pair (`0x40565a`, `0x405780`). Coming from RGB (`RGBA8_To_CbYCrY10`, `0x405890`), pixel 0 keeps its own chroma and every other even pixel
uses the filter (previous pixel + 2 x this pixel + next pixel + 2) / 4 on its neighbouring pixels' own chroma values.
The colour test then demands that the hardware loopback reproduce the converted buffer exactly, in 8-bit RGBA, 8-bit YCbCr and 10-bit YCbCr, so a model that converts differently fails that test (software expectation; the hardware's own matrix and filter are unknown).

### Scaling and the two filter fields

- **Scale registers.** Registers 12 and 13 of an input channel hold an 8-bit horizontal scale (bits 7:0) and vertical scale (bits 15:8). The library computes each as 256 times the destination over source size, rounded to nearest, then walks the value up or down until a
  truncating accumulation lands on the destination size (`CalculateScaleFactor` `0x6006906a`; `CheckScaling` `0x6006918a`). The value must be 1 to 255, so the hardware only reduces (the SD1100 guide, p. 28, says "arbitrary downscaling on input", agreeing); equal sizes use no scale. The library also
  computes a second horizontal factor for half the width, the chroma sample count, and refuses sizes above 720 columns when scaling (software expectation).
- **Reference scaler.** viddiag's `CScale::ScaleBuffer` (`0x405a10`) is the dispatcher. The area-averaging box filter is its horizontal pass, `ScaleHoriz` (`0x405dc6`): each source sample is weighted by an 8.8 factor F, split at the window edge, then `+0x80` is added and the sum divided by 256. The first window starts at F/2 (half-sample phase). It scales each plane of 8-bit 4:2:2 separately: luma with the factor, Cb and Cr with the factor for half the width. The vertical pass (`0x405c4c`) and the factor routine (`0x405ba2`) were not read, so how F is computed and how the rows are combined are unknown. Software expectation (from the code) for the horizontal pass; the hardware filter is a software expectation.
- **How the test judges it.** The scaling test (`OnScale` `0x408c18`) captures one frame unscaled, then one scaled by the chosen divisors (one to several of the diagnostic's `_scales` table, applied to the 720 columns and 243 or 288 lines), scales the first in software and compares. For the composite and S-video inputs it accepts a summed absolute
  error of at most 5.1 per byte over the buffer (`myMemcmp` `0x408282`, constant at `0x402650`); for the digital inputs it demands an exact match. So the hardware filter must equal this box filter to within about five levels per byte on average (software expectation). The two field parities captured must agree (the test re-captures when they do not).
- **Square and non-square filter (`SqNonSqFilter`, two bits).** The library sets it from `GetMitchellFilter` (`0x6006917c`): 0 when no pixel-shape conversion is requested, 2 for 525-line timing, 1 for 625-line. The filter name is the vendor's own ("Mitchell", also in the SD1100 guide, p. 28).
  The accompanying "filter count" (input bits 29:20 of registers 8 and 9, and the output record's sample count) is the converted width: `GetSqSamples` (`0x60069116`) gives width x 10 / 11 for 525-line and x 12 / 11 for 625-line, rounded up to even; `GetNonSqSamples` (`0x6006914a`) is the inverse. These are the 704-sample active
  picture conversions behind the guide's 640 and 768 square-pixel widths (software expectation). What the filter kernel is, beyond the name, is unknown: settle it from the Digital Media SDK documentation that gives the Mitchell taps, or from the `sgicolor.dll` conversion routine that applies them, read and matched code by code.

### PAL

The register values for 625 lines are software expectation, from the code, in [Timing](#timing). The library's range checks (`Check625Parameters` `0x60068f4c`, `Check525Parameters` `0x60068e20`) add what a placed picture may be:

| | 525-line | 625-line |
|---|---|---|
| First field, first line accepted | 4 to 265 | 1 to 312 |
| Second field, first line accepted | 266 to 525 (or 1 to 3) | 313 to 625 |
| Second field numbering offset in the library | 266 (`0x10a`) | 313 (`0x139`) |
| Horizontal placement is taken modulo | 858 | 864 |
| Narrower limits for pixel formats 0, 2 and 3 | first field 10 to 263, second 272 to 525, at most 720 columns | first field 23 to 310, second 336 to 623, at most 288 lines, at most 720 columns |

The narrower limits apply only when the format is 0, 2 or 3 (`Check*Parameters` test the format argument): the colour-converted RGB formats must stay inside the standard active picture, while the YCbCr formats may use the whole field.
The ranges are what the software enforces (software expectation, from the code, with the standard PAL and NTSC active lines as the evident source); the hardware's behaviour on the half line of PAL field two, and on a placement outside these ranges, is unknown. Settle it from the Lithium specification's PAL field-two timing; a model run shows only the model's behaviour.

### Pixel clock

The guide says CCIR 601 video is sampled at 27 MHz, with 1440 samples per 53 microsecond line, 720 of them luma (007-3870-001, ch. 3, p. 64). The driver defaults agree with 13.5 MHz: 13.5 MHz divided by 858 x 525 gives 29.970 frames per second, and by 864 x 625 gives 25.000. The luma rate of 13.5 MHz for both standards is arithmetic from the guide's sample count (inferred, not stated by the guide). Where the ASIC derives it from, and whether its internal clock is 27 MHz, is unknown: settle it from the Lithium or Arsenic specification's clock section, since no driver names the source.

## Sync sources and genlock from the library

`sgival.dll` fills the sync word's source fields and the output channel's genlock source; the numbers decode as follows (the tables are in [option-cards.md](option-cards.md#what-the-shipped-software-does-digital-media-software-522-nt-40)).

- **Port codes for groups E and F (3-bit source).** `JackToOutputPortSource` (`0x60068270`) returns 4 for a jack carried by output channel 1 and 6 for output channel 2, with bit 0 set when the jack is marked to carry alpha ("Jack carries Alpha" in the guide, p. 86) instead of program. So 4 and 5 select output channel 1 (program, alpha) and 6 and 7 output channel 2. `SetOutputPort` (`0x600682d8`) writes the port E source for the composite, S-video and SDI 1 output jacks (jack numbers 4, 5, 6 with the card) and the port F source for SDI 2 out (jack 7); the close-time values (E to 4, F to 6) are the plain channel selects. Established as the code; the hardware's reaction to a code is unknown. The load value 7 for both ports is output channel 2 with alpha, a value the library never produces for a plain jack.
  This answers "which output feeds which port": output channel 1 (`0xf8000000`) drives E, the three outputs that always show the same picture; output channel 2 (`0xf9000000`) drives F.
- **Genlock source (3-bit field, bits 4:2 of output register 2).** 0 none or internal, 1 SDI 1 in, 2 SDI 2 in, 3 the analogue decoder (composite or S-video), 4 reference in, 5 the other output channel (both outputs locked together); `SetConfigGenlock` (`0x600683a4`). The guide's genlock choices (None, Internal, Composite In, S-Video In; reference and SDI inputs with the SD1100 card, p. 79) are these. Inferred for the meaning of each number; established as the table.
- **Genlock delay (register `0x10`).** The panel's delay is in CCIR clock cycles (guide p. 79) and accepted from `0x10` to `0x200009` (`ChangeGenlockDelay` `0x6006caba`). The register gets the delay minus 10 when the output locks to the reference input and minus 15 otherwise (`JackGenlockDelay` `0x6006cada`), which is the pipeline compensation: established as code, hardware reason inferred.
- **Input source field (bits 5:4 of input register 2).** The library's table gives 2 for the composite and S-video inputs, 0 for SDI 1 in and 1 for SDI 2 in (option table `0x6006ebf4`); the table without the card is 2, 2, 3, 3, where the 3s are indexed by the two analogue output jacks, so 3 is the internal loopback of an output (inferred). `SetConfig` (`0x6006a2f5`) writes the second field, bits 7:6 (loopback source), from two attributes of the jack record, giving 0 to 3; the model's traces never set it. The loopback pairing is therefore chosen in the library's jack records, not fixed in the driver; which output channel loops to which input is unknown (the viddiag loopback panel only picks an input and an output jack).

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
   and port codes are decoded in [Sync sources and genlock](#sync-sources-and-genlock-from-the-library), the hardware's reaction to them is not.
6. **Full video.** The pixel path: format conversion, scaling and ten-bit packing as [the diagnostic demands them](#pixel-formats-colour-conversion-and-scaling)
   (formats 0, 2, 4, 7 and the 601 matrices are pinned; formats 1, 3, 5, 6, 8, 9, 10 are families only), the 13.5 MHz pixel rate, and the viddiag
   loopback tests (blank black before the first field, byte-exact colour, box-filter scaling within 5.1 per byte). Still open: SDI status and ECC bits, real sync and genlock lock timing, the ten-bit byte-order bit.

## Open points

See [questions/visws-video-open.md](../../questions/visws-video-open.md).
