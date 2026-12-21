# Everest IO4: the IA and ID configuration registers, DMA map RAM, EPC, SCSI parts, the flash and the FCI

What software can see of the Challenge and Onyx IO4 board: the IA/ID ASIC configuration registers at the slot block, the DMA map RAM,
the EPC's peripheral bus (NVRAM, serial, Ethernet), the S1 and SCIP SCSI chips, the flash write path and its free room, and the F chip
and flat cable interface that carry VME and graphics. Sources: the shipped `sys/EVEREST` headers on the 6.5 media (`io4.h`, `epc.h`,
`s1chip.h`, `wd95a.h`, `fchip.h`, `nvram.h`, `promhdr.h`, `evconfig.h`; identical to the 6.5.7 source copies except trailing lines of
`nvram.h`), the 6.5.7 source for the kernel (the Everest kernel code, the kernel Everest flash driver), the flash-update command source for Everest, the
IO4 monitor (the IO4 PROM source), the shipped IO4 monitor payloads and the IP19 kernel objects, and the published manual 108-7045-030
(CHALLENGE/Onyx Diagnostic Road Map). Labels follow [AGENTS.md](../../AGENTS.md). No IA, ID, EPC, S1 or F-chip data sheet is held.
Companion pages: [address-map.md](address-map.md), [cpu-board.md](cpu-board.md), [../../software/firmware/io4/prom-software.md](../../software/firmware/io4/prom-software.md).

## Answers first

1. **IA and ID registers.** The IA's registers are the IO4's configuration registers in its slot block (`0x18008000 + slot*0x800 + 8n`),
   26 of them in the shipped header; the ID chips have no registers of their own that any software reads. The map RAM is the IA's second
   piece of state, in the adapter 0 large window. Table below. Established (header, kernel and monitor use, and the published manual's decode
   of the two error registers).
2. **The endian register is configuration register `0x0e`**, one bit, reset to 0; polarity is unresolved
   ([cpu-board.md](cpu-board.md#the-io4-side-of-the-order)). The monitor's `+0x70` store from the monitor page is this register.
3. **The SCSI parts**: the S1 chip (adapter type `0x0d`) has three channels, each a WD33C93B or WD33C95A; the SCIP (type `0x1d`) is the
   same arrangement with a WD33C95A and the driver's own sequencer firmware. `hinv` prints `WD33C95A` or `SCIP/WD33C95A`. A WD33C93 miniport does
   not carry over: the WD33C95A's registers sit on a different stride and add a writable control store (inferred; its data sheet is not held).
4. **The flash**: two banks of Intel-command-set parts, 1 MiB in all, written by memory-mapped halfword stores through the EPC's large window;
   the stock Nov 1998 image leaves 32,972 bytes free and the Sep 1996 image 9,344. Established (source and the shipped IP19 kernel object).
5. **Graphics**: the IO4's flat cable interface is the F chip; its master-ID register says what is plugged in. A RealityEngine2-class
   board answers `0x20`; `0x30` and `0x31` are handled by the same code path with a flag the source comments "kona" (InfiniteReality).
   Established for the source; that those IDs are InfiniteReality's is inferred.

## Adapter map

An IO4 has an Ibus 64 bits wide with up to seven adapters behind the IA (published manual, figure 1-2): adapter 0 is reserved for the IA's
map RAM; adapters 1 to 7 are the EPC, S1 and SCIP SCSI chips, F chips and (with a mezzanine) DANG, each with a 64 KiB small window and a
128 MiB large window ([address-map.md](address-map.md#physical-map)). Registers 5 and 6 (IODEV0, IODEV1) read back one byte per adapter
giving its type: `0x0d` S1, `0x0e` EPC, `0x0f` F chip, `0x1d` SCIP, `0x2b` DANG, `0` empty. After the PROM resets the F chip's FCI and reads its
master-ID register, the type becomes the master's: `0x11` VMECC (VME), `0x12` HIPPI, `0x20` FCG (graphics), `0x30` and `0x31` HIP1A and HIP1B,
`0x42` GIOCC. These are the "IDs `0x11`, `0x12`, `0x20`, `0x30`, `0x31`" and "type `0x2b`" the monitor page could not name. Established.

## IA configuration registers (slot block)

Address `slot block + 8n`; 64-bit registers, accessed as doublewords; the PROM and kernel read them through a lock when the IA read bug is
present (`IO4_CFG_READ_WAR`: concurrent configuration reads corrupt each other; cause unknown).

| *n* | Offset | Width | Access | Name | Role |
|---|---|---|---|---|---|
| 0 | `+0x00` | 9:0 | rw | large window map | the window number the PROM assigns (1 for the master IO4); the CPU PROM's register test uses mask `0x3ff` |
| 1 | `+0x08` | 20:0 | rw | small window map; read: type and revision | the same window number is written; the header says the low byte reads back as board type 3 and revision in the high nibble |
| 2 | `+0x10` | 31:0 | rw | adapter map | one bit per adapter found (the kernel also sets bits above 7 for graphics-class adapters); a disabled test row in the monitor uses mask `0x1ffffff` |
| 3 | `+0x18` | 15:0 | rw | interrupt vector | the IA's own error interrupt: the kernel connects level `0x7b`, and a monitor loopback test writes `0x7b00 | processor` |
| 4 | `+0x20` | 7:0 | rw | graphics command | |
| 5, 6 | `+0x28`, `+0x30` | 31:0, 47:32 | r | adapter types | IODEV0, IODEV1 (above) |
| 7, 8 | `+0x38`, `+0x40` | 31:0 | r, r clear | Ibus error, and read-and-clear | decoded below |
| 9, 10 | `+0x48`, `+0x50` | 31:0 | r, r clear | Ebus error, read-and-clear | decoded below |
| 11, 12 | `+0x58`, `+0x60` | 31:0, 63:32 | r | extra error info | the error Ebus address (published manual: "IA Error Ebus Address") and command |
| 13 | `+0x68` | 0 | rw | reset | hard-reset the board |
| 14 | `+0x70` | 0 | rw | endian | reset value 0, little-endian |
| 15 | `+0x78` | 31:0 | rw | Ebus timeout | the monitor's test mask `0xfffff` |
| 16 | `+0x80` | 31:0 | rw | resource timeout | test mask `0xfffff` |
| 17 | `+0x88` | 31:0 | rw | interrupt mask | test mask `0x3`; both PROMs write `0x2` at bring-up |
| 18-25 | `+0x90`-`+0xc8` | | r | cache tags | four lower words (31:0) and upper words (1:0) of the IA's own coherence tags |

The monitor's IA register test writes each of registers 3, 4, 15, 16 and 17 with every set bit of its mask and reads back
(masks `0x7fff`, `0xff`, `0xfffff`, `0xfffff`, `0x3` in the monitor page's table), then provokes a PIO to a non-existent adapter to check the error
bits and the sticky bit. The monitor's other slot-block offsets decode the same way: `+0x00` and `+0x08` are the window registers it
sets, `+0x10` the adapter map it fills during its IO4 scan, `+0x28`, `+0x30` the adapter types, `+0x38` to `+0x50` the error registers it
clears, `+0x88` the interrupt mask. Established (header, monitor source and the monitor listing's offsets).

**Ibus error register** (`+0x38`, cleared by a write to `+0x40`; described in the published manual on printed page 2-20, PDF page 44). Bit layout, in our words:

| Bits | Meaning |
|---|---|
| 0 | a second error arrived while one was already latched |
| 1 | parity fault in the map RAM during a two-level translation, reported by the ID |
| 2 | bad response command during a two-level map lookup |
| 3 | bad data during a one-level map lookup |
| 4 | bad response command during a one-level map lookup |
| 5 | the IA saw bad response data on the Ibus |
| 6 | bad command on a DMA read response |
| 7 | bad command on a graphics write |
| 8, 10 | bad command on a PIO read, on a PIO write |
| 9 | bad data on a PIO write |
| 11 | bad data on a PIO read response |
| 12, 13 | bad data, bad command on a DMA write coming from the adapter |
| 14 | bad command on a PIO read response coming from the adapter |
| 15 | bad command in the adapter's own operation |
| 18:16 | number of the adapter involved; meaningful only for errors the IA or ID detected |
The shipped header's bit-field order gives the same positions. Established (two sources agree).

**Ebus error register** (`+0x48`, clear on `+0x50`; same manual page): 0 sticky; 1 my data error received (a board saw parity trouble in data
this ID emitted); 2 address error detected (bad parity or no board decoded an address); 3 non-existent adapter (nothing configured at the
address); 4 illegal PIO (a write-gatherer block write to anything but an F chip with an FCG); 5 my address error received; 6 Ebus timeout
(the IA could not get the bus); 7 invalidate of a dirty exclusive line (coherence protocol violation); 8 read resource timeout; 9 data error
received from the Ebus; 25-31 PIO queue full for adapters 1-7 (the target is not answering). Established (manual).

## DMA map RAM

The map RAM is 8192 entries of 32 bits, each at a doubleword (64 KiB, `IO4_MAPRAM_SIZE`), at the adapter 0 large window; each adapter uses a
16 KiB slice (`IOA_MAPRAM_SIZE`) chosen by its slice id. An entry is `bit 31` mapping level (0 one level, 1 two level) and `30:0` an
Ebus address in 2 KiB units (the kernel writes a two-level pointer with the top two bits, `0xc0000000`, set). A one-level entry maps 2 MiB of I/O address space to a 2 MiB block of memory; a two-level entry
points at a 2 KiB table (aligned) in memory whose entries are page numbers (each 4 KiB page the pair of 2 KiB halves). The kernel fills
every first-level entry of an adapter's range once with two-level pointers and then only writes the second-level tables, flushing the
F chip's TLB when it wraps the I/O address range (`iamap_*` in the Everest DMA code). Map RAM must be written as words or doublewords. Established
(shipped header and the kernel). The ID chips' role (data path and parity of the map RAM, per the manual's "map RAM data parity error
detected by ID") is described but no ID register exists.

## EPC peripheral bus and NVRAM

The EPC sits behind adapter 1 of the master IO4, a mapping the PROM always sets up. Its **peripheral bus devices** are at small-window
offsets (`epc.h`): `+0x0000` boot PROM (flash; the flash itself is through the large window), `+0x2000` Ethernet ID PROM (the six address
bytes are read in reverse at 8-byte stride and written to the EDLC's address registers), `+0x3000` the Dallas DS1397 clock and RAM,
`+0x4000` DUART 0 (console, keyboard and mouse), `+0x5000` DUART 1 (two RS-232), `+0x6000` DUART 2 (one RS-232, one RS-422), `+0x7000`
parallel port control, `+0x8000` the LXT901 Ethernet transceiver registers (loopback and collision counters), `+0x9000` external interrupt
and parallel status. Registers sit on an 8-byte stride; a byte device uses lane 7 in a big-endian build and lane 0 in a little-endian one
(the header's `BYTE_SELECT`). The serial parts are Zilog Z85130 (the driver file names it; the monitor page called them Zilog-style):
control at `+0x0` and `+0x8`, data at `+0x10` and `+0x18` per DUART, channel B first. Established.

EPC's own registers (small window, adapter offsets): `+0xa100` interrupt status, `+0xa108` mask set, `+0xa110` mask reset (bits: 0 DUART 0,
1 DUARTs 1-2, 2 Ethernet, 3 profiling timer, 4 spare, 5 parallel port, 7 error), interrupt identity registers `+0xa118` to `+0xa150`
(DUART 0, DUART 1, Ethernet, profiling timer, spare, parallel port, error: each a level and destination, [address-map.md](address-map.md#interrupts)),
the SEEQ EDLC at `+0xa200` (six station-address bytes `+0xa200`-`+0xa228`, transmit command `+0xa230`, receive command `+0xa238`, transmit
and receive buffer base, limit, index, top, byte pointer, status, interrupt timer from `+0xa250`/`+0xa2a0`; buffers are 2 KiB, 2 to 256
of them), the parallel-port DMA engine at `+0xa300` (base, length, count, control with strobe, busy and acknowledge polarity, DMA start and
direction bits and strobe timing fields) and the reset and error block at `+0xa400` (device reset status, set, clear; Ibus error, error
clear, two extra error words; Ethernet interrupt hold-off in bits 8:7, `0` is immediate). The IP19 monitor's Ethernet descriptors at
`0x01b00000` and `0x01b80000` are in the Ethernet buffer region of the physical map. Established (header and drivers).

**NVRAM layout.** The DS1397 supplies the clock (register bank at `+0x3200`, address register `+0x3207` and data `+0x320f`, bytes in lane 7) and
4 KiB of extended RAM reached through a 32-byte window at `+0x3007 + 8n` and the page register `+0x3107`. Layout of the 4096-byte store (shipped
`nvram.h`, revision 10, offsets in decimal and hex):

| Offset | Len | What |
|---|---|---|
| 0 | 1 | old checksum (rotate-left-1 and XOR sum, seed `0xa5`, over every 32nd byte; the monitor page's first check byte) |
| 1 | 1 | layout revision (10) |
| 2 | 2 | console |
| 4 | 48 | system partition |
| 52 | 18 | OS loader |
| 70 | 28 | OS load file |
| 98 | 12 | OS load options |
| 110 | 6 | textport colour |
| 116 | 5 | console baud (read by the CPU PROM) |
| 121 | 20 | debug tty |
| 141 | 1 | diskless flag |
| 142 | 8 | time zone |
| 150 | 48 | OS load partition |
| 198 | 1 | autoload |
| 199 | 20 | root |
| 219 | 2 | diagnostic mode |
| 221 | 4 | network address (raw bytes) |
| 225 | 1 | no-keyboard |
| 226, 231 | 5, 6 | keyboard, language |
| 237, 254 | 17, 17 | password key, network password key (16 hex digits and a terminator) |
| 271, 272 | 1, 1 | SCSI retries, SCSI host id |
| 273 | 1 | SGI logo |
| 274 | 1 | no-GUI; **also** the offset the header gives the endian variable (the two names share offset 274) |
| 275 | 1 | non-stop |
| 276 | 1 | inventory valid (`0x4a`) |
| 277 | 512 | hardware inventory (4 + 8*3 bytes per board) |
| 789 | 1 | fast memory |
| 790 | 5 | remote baud |
| 795 | 8 | restart request (first byte: 3 and 4 are the monitor's read-and-clear values) |
| 803 | 50 | alternate OS path |
| 853, 854, 855 | 1, 1, 16 | serial number valid (`0x5a`), size, serial number (the header says used only on IP23-class systems) |
| 871 | 1 | rebound |
| 872 | 1 | new checksum (covers bytes 0 to 4057 except the restart request and itself) |
| 873 | 1 | piggyback reads |
| 874 | 20 | service-processor lock |
| 894 | 2800 | field-replaceable-unit log |
| 3694 | 1 | clock cycle |
| 4058 | 32 | serial space (not in the checksum) |
| 4090, 4091 | 1, 4 | power-fail flag and time |

The monitor page's three open items fit: the second check byte is at `0x368` (872), its range ends at `0xfd9` (4057, the start of the
unchecked serial space), the skipped byte `0x31b` (795) is the restart request, and the first check byte (byte 0) samples multiples of 32. The
environment variables live in bytes 2 to 273 and the baud rates at 116 and 790; the serial number the monitor prints comes from the
system controller, not the NVRAM, and sits in the configuration block ([address-map.md](address-map.md#low-memory)); the Ethernet address
is the ID PROM's. Established (header; the checksum offsets and range agree with the monitor's listing, an independent check).

## S1 and SCIP: the SCSI parts

Both are three-channel SCSI DMA chips behind an adapter slot (`s1chip.h`). Small-window offsets: `+0x0000 + 0x800*c` the SCSI protocol controller
for channel *c* (registers 8 bytes apart), `+0x2000 + 0x800*c` the channel's DMA registers (write offset `+0x00`, read offset `+0x08`, each
starting a transfer; address of the I/O translation list, low 32 bits at `+0x10` and top 8 at `+0x18`; flush `+0x20`; channel reset
`+0x28`), `+0x4000`-`+0x4718` the two sequencer programming blocks (DMA interface and microprocessor interface read and write sequence
registers, branch registers, end pointers and configuration), `+0x4800` bus driver configuration, `+0x6000` status and command (bits 22:20
interrupts from controllers, 19:17 DMA active, 16 Ibus error, 15 PIO drop, 14 invalid PIO, 13:12 missing write data, 11:9 PIO read errors,
8:6 DMA errors, 5 **SCSI protocol big-endian**, 4 16-bit mode, 3:1 SCSI bus resets), `+0x7000` the channel interrupt registers (8 apart),
`+0x7018` chip interrupt, `+0x7020` PIO clear, `+0x7028`-`+0x7038` Ibus error status and log (bits 13:1 are errors, bits 26:14 the matching overruns, per channel and per Ibus path). The controller type per channel is `1` WD33C95A or `2` WD33C93B. The `S1_SC` big-endian
bit and the 64-bit "endian independent" register accesses are what the driver's byte-order behaviour hangs on. Established (header,
the PROM's S1 chip code).

**WD33C95A registers** (`wd95a.h`, normal mode, 16-byte stride, i.e. `reg * 8` for even `reg`): control `0x00`, auxiliary control `0x02`, interrupt
status `0x04`, unexpected-stop status `0x06`, unexpected-event interrupt `0x08`, the three masks `0x0a`-`0x0e`, automatic response `0x10`,
sequencer interrupt and current address `0x12`, `0x14`, transfer control `0x16`, pulse width `0x18`, destination and source ids `0x1a`, `0x1c`,
flag `0x1e`, transfer count bytes `0x20`-`0x24`, data port `0x26`, status `0x28`, FIFO status `0x2a`, residues `0x2c`-`0x36`. Setup mode
holds the writable control store (address and four window ports `0x22`-`0x2a`, with sequence start addresses for select, reselect and
DMA), the SCSI timing, own id and the CDB size tables. The kernel loads control-store images (`wd95iniwcs.hex` for initiator,
`wd95tarwcs.hex` target, `wd95scipwcs.hex` SCIP) at initialisation. Established (header, driver files); the chip's own manual is not held.

An S1 or SCIP interrupt is delivered at level `0x4f + adapter` (the per-adapter S1 level, [address-map.md](address-map.md#interrupts)).

## The IO4 flash

**Parts and window.** The flash is on the EPC's peripheral bus and read through the large window of the master IO4's EPC adapter at
`large window + 0x000000` (low bank, 512 KiB) and `+0x100000` (high bank, 512 KiB); software addresses it as 1 MiB with a gap, the kernel
driver maps 64 pages of 16 KiB and skips the unmapped half of the window at page 32 (disassembly of `flash_open` in the shipped IP19 `flash.o`:
`kvalloc` of 64 pages, a pfn skip at page 32). The published manual says "1 MB of flash PROM on the Pbus" (page 1-4, PDF page 18). Each
halfword is two ganged byte-wide parts; the program and erase commands are the Intel byte-wide set written to both halves (`0x4040` program,
`0xc0c0` program-verify, `0x2020` erase twice, `0xa0a0` erase-verify, `0xffff` reset). The source cites Intel's own documentation for the algorithm and calls the
algorithm quick-pulse; the part number is not given. **Inferred**: four 256 KiB byte-wide parts in two pairs (the low and high banks); **unknown** which part.

**Write path** (established from the flash-update command source for Everest, the IP19 `flash.o` and the shipped IO4 payload strings): the IRIX tool `flash`
(`flashio` on the media) opens `/dev/flash/flashN` for IO4 slot N (minor 0 means the master IO4), maps 1 MiB with `mmap`, and stores 16-bit values
itself; the kernel driver's `write` and `ioctl` return `ENXIO` (disassembly: `flash_write` is `li v0,6; jr ra`). The image file is
read and checked first: the header magic is `JFK4` (old, one segment) or `JKSW` (new; the tool rewrites it to the old value before writing
because the CPU PROM only accepts that), checksums per segment, the header's entry-code length no more than the part. The sequence is: skip if
the flash already has the same version unless `-f` (and refuse an older file without it); if the flash is not all ones, **write zero to every
halfword** (retried up to 50 times each), then erase the low 512 KiB bank and the high bank in 10 ms steps with an erase-verify of every
halfword, restarting the whole bank up to 3000 times; then write the header at flash offset 0, the segment table at `0x100` and all
segments from `0x1000`; then compare. Timings: 10 us program pulse, 6 us verify delay, 10 ms erase pulse (a free-running clock mapped through `/dev/mmem` at 47
ticks per microsecond). A halfword that will not take the zeroing pass, on an image under 512 KiB, makes the tool retry on the low bank alone
(a workaround for flash parts that buggy software left damaged). The IO4 monitor carries the same code as its own `flash [-s SLOT] [-e] FILE`
command (shipped payload strings: "Programming flashproms in slot %d", "Writing PROM header to flash PROM...", "Flash data is too big and won't fit in Flash PROM.", and a
manufacturing-mode retry mode), so a flash write does not need a running IRIX. Established.

**Layout** (`promhdr.h`): header at 0 (magic, checksum of the entry code, its load address, length, entry, version); segment table at `0x100`
(`SEG2`, count, up to 16 records of 48 bytes: type, flash offset, entry, load address, length, checksum, one free word, one reserved);
data from `0x1000` (the CPU PROM copies the entry code from there, the segment loader the rest). A segment type is bit 0 endianness (1 big,
0 little), bits 2:1 compression (0 none, 1 RLE, 2 LZW), bits 15:8 CPU type (1 R4000, 2 TFP, 3 graphics, 4 R10000, `0xff` master). **The
loader selects by CPU type only**: `which_segnum` masks the type with `0xff00` and takes the first match, whatever bit 0 says, and it picks by PRId
(`0x400` IP19, `0x1000` IP21, `0x900` IP25). So a second segment of the same type is never chosen automatically; the loader's menu lists
segments (`L`), selects a slot (`S`), loads and executes one (`X`), resets (`R`) and enters POD (`P`) as its printed menu; the source also takes two
hidden keys, `C` to copy a segment in without running it and `J` to jump to an address. Established
(loader source and the strings in the shipped loader segment).

**Free room.** The flash is 1 MiB. A flash offset is the image file offset plus `0xce0` (file offset `0x320` is flash `0x1000`), which is why the
segment table's offsets look `0xce0` too large, as [everest-prom-payloads.md](../../software/firmware/io4/cpu-prom-payloads.md)
records. The image's flash length is therefore `file size + 3,296` bytes: the Sep 1996 image (sha256
`7019deaeacfe5476ffb5e80c50181bb4590c39793de2fc722994ccca83d5a4f1`, 1,035,936 bytes) ends at 1,039,232 and leaves **9,344 bytes**; the
Nov 1998 image (sha256 `bc9e654a8c05351d44e0ddb38aa35d42a4de5748c5627137213c5c49ad09254f`, 1,012,308 bytes) ends at 1,015,604 and leaves
**32,972 bytes**; the Feb 1996 image (sha256 `935cda249801d3668b6910a526b94d4c50987a51298d5f31c5416365b62e02cf`, 1,029,914 bytes)
leaves 15,366. The design's "about 12 KiB" matches no image. An image of 512 KiB or less fits the low bank alone. Established
for the arithmetic; the segment table of the 1998 image was assumed to follow the same bias (the other six segmented images do).

**Little-endian payload.** The container type has a little-endian flag and the monitor source builds in either order (its banner prints `BE`
or `LE`), but every shipped segment is big-endian and nothing selects by the flag; the CPU PROM copies the entry segment with halfword reads
and stores, so how a little-endian CPU sees a big-endian entry segment, and what a little-endian entry segment must look like, is
**unknown** (a little-endian CPU PROM build and a trace of its first flash read would settle it). The IO4 monitor's loader (the shipped
4.21 payloads share it with the PROM library) loads an opposite-endian executable but prints "file loaded but not executed: opposite
endian" and does not run it. Established for the message.

## The F chip, the FCI and graphics

The F chip (adapter type `0x0f`) is the IO4's flat cable interface bridge: one per FCI. Registers (small window): `+0x00` version (`1`, rev 3
parts do not answer if nothing drives the FCI clock, so the PROM probes with a bus-error-safe read), `+0x08` master id (above), `+0x10` interrupt map
(level and destination of the F chip's error interrupt, level `0x7a`), `+0x18` FIFO depth, `+0x20` FCI error command, `+0x28` TLB base, `+0x30`
mode (0 order read responses, 1 command overlap, 2 four-line DMA read buffer (rev 2 and later), 5:3 prefetch count, 8:6 maximum outstanding Ibus
DMA reads, 9 enable end-of-frame, 10 unordered DMA, 11 enable next-32 read, 12 quarter DMA reads), `+0x38` DMA timeout, `+0x40`-`+0x50`
interrupt mask, set, reset, `+0x58` FCI reset, `+0x60` Ibus error command, `+0x68` TLB flush (base and mask), `+0x70` error, `+0x78` error clear,
`+0x200`-`+0x238` eight I/O TLB entries and `+0x240`-`+0x278` eight Ebus TLB entries. The kernel sets graphics masters (`0x20`) to command
overlap with a four-line buffer and prefetch 4 on rev 2 or later, and rev 1 to ordered reads only. The FCI runs at 160 MB/s for graphics and 200 MB/s for VME
(published manual, section 1.2.5, page 1-9, PDF page 23); the IO4 has two FCIs (published manual figure 1-2). Established (header, kernel).

**InfiniteReality.** `fcg_init` in the kernel is called for F chips whose master id is `0x20` (graphics), `0x30` or `0x31`, with a flag named for
InfiniteReality ("kona") set for the last two. DMA for such a board goes through its own slice of the map RAM
and the F chip's TLB; for the flagged ones the kernel skips the I/O-virtual window `0x40000000`-`0x7fffffff` rules and the extra trailing page that the
other graphics boards need. The shipped kernel strings agree ("Fchip in %s slot %d adapter %d, FCI master: %s", `HIP1A`, `HIP1B`, `fcg_dma_*`) and the
shipped media carry `usr/gfx/arch/IP19KONA` and `IP25KONA` driver trees. The kona repository's pipe description puts the IR command FIFO page at offset
`0xc10000` and the privileged register page at `0x800000` of the pipe window, both beyond a 64 KiB small window, so the host path is the
adapter's **large window** (128 MiB), with the IR board's host-interface chip (HIP1 generation, `HH_FCI_*` registers) on the far end of the
FCI: inferred from the offsets. The register page is one hardware unit across hosts; the IP19 module's address-encoded token framing is a
software choice (see the kona repository). Published captures show "InfiniteReality" on IP19 (2 dumps) and IP25 (6) hosts; an F
chip rev 3 requirement (not rev 2) is an unverified claim in the kona repository. **Unknown**: the FCI master id an InfiniteReality pipe reports (0x30 or 0x31 is
inferred), the F chip's FIFO page presentation (the registers above do not describe it), and whether HIP1A and HIP1B are two board
generations. RealityEngine2 and VTX: the FCG master (`0x20`) with the VENICE graphics library in the source; no register reading exists in
this repository.

## Unknowns

- The IA/ID polarity of the endian register ([cpu-board.md](cpu-board.md#the-io4-side-of-the-order)); IA interrupt-vector and interrupt-mask bit meanings (registers 3
  and 17); what the IA read bug is.
- The S1, SCIP and WD33C95A register behaviour (no data sheet), the control-store sequencer contents, and the F chip's own FIFO behaviour.
- The flash part number and whether an IO4's two banks are both always populated; whether the CPU PROM will accept an image whose entry
  segment is little-endian.
- The ID chips: no register, no behaviour beyond the manual's error-detection text.
