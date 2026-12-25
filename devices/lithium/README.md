# Lithium: the Visual Workstation I/O ASIC (two PCI bridges and the audio engine)

Also known as: the Visual Workstation I/O ASIC; the HAL's "Borg" bridge (the `TypeBorg` accessors in `halborg.dll`); Serial I/O in the NT registry (build stamp `366c3dfb` on generation 5).

Mode: **no-spec**. The Lithium specification (the audio driver quotes "the Lithium spec, section 5.6.8, revision of
12/15/1998") is not held, and SGI said none was releasable ([sources](../../references/visws-sources.md)). Everything
here is from the Linux Visual Workstation code for the 320 and 540, kernel 2.2 to 3.14, and the SGI-written sound driver.
That code ranks as the vendor's software source: what it defines is **established**, never a measurement; what it
only implies is **inferred**; the rest is **unknown**. Registers: [registers.md](registers.md) (fifty-one registers and thirty constants). The
platform is in [platforms/visws](../../platforms/visws/README.md).

## What the chip is

- **The I/O ASIC (established).** The kernel's description: "Lithium is the SGI Visual Workstation I/O ASIC", and the
  Cobalt chip "interfaces ... the I/O system in the Lithium ASIC" ([cobalt](../cobalt/README.md)). A user in 1999
  compared it to the Octane's crossbar; no code supports that and it is not repeated as a fact.
- **Two PCI host bridges, A and B (established).** The kernel finds both by reading a standard PCI vendor and device
  identification from a fixed physical window each: vendor `0x10a9` (SGI), device `0x1002` (Linux reads them, and the PROM's bridge set-up compares the dword at bridge A's window with `0x100210a9`, PROM 1.0006, which 1.1005 drops; no Windows binary reads them). Bridge A's window is at
  `0xfc000000` and carries the Ethernet device (the header says "Enet is dev 3"). Bridge B's is at `0xfd000000` and has
  the PIIX4 behind it. Each is a PCI bus of its own, with a bus number the kernel reads from the bridge. The owner's guides say the machines' slots are 64-bit, 33 MHz; on the 540 slots 1 to 4 take 5 V and universal cards and
  slots 5 and 6 take 3.3 V and universal cards (guide 007-3882-001, table A-5); a 1999 post from SGI's Belgian office says
  the 320 needs 3.3 V or universal cards. Which slots hang off which bridge is unknown.
  The windows above are those of the Visual Workstation 320 as the held PROM and kernel code use them; the 540's window assignments are
  not independently held (inferred to match). No Lithium register has an established reset value.
- **Memory and I/O windows (established, NT HAL initial data and PROM; [boot-path.md](../../software/firmware/visws/boot-path.md#pci-bus-numbering-and-windows),
  [nt-hal.md](../../software/visws/nt-hal.md#pci-numbering-and-resource-assignment)).** Each bridge passes 64 MiB of PCI memory,
  bus addresses `0x80000000` to `0x83ffffff` on both buses, from the CPU addresses `0xf4000000` (bridge B) and `0xf0000000` (bridge A).
  I/O cycles are by x86 port number: bridge B takes ports `0x0000` to `0x7fff` and bridge A `0x8000` to `0xffff` (HAL ranges; the PROM's
  root bridge objects start the I/O pools at `0x1000` for B and `0x9000` for A). Neither bridge has a prefetchable range. How the bridge
  decodes these (base and limit registers or fixed) is unknown: the HAL never programs a Lithium register for it.
- **An audio DMA engine (established).** The same chip holds a serial link to an Analog Devices AD1843 codec and two DMA
  channels, at a third window, `0xff001000`, driven by SGI's own sound driver. Its interrupt is Cobalt line 22 by Linux's word alone (inferred; the NT driver connects no interrupt, see [interrupts](#interrupt)).
- **Other windows in the same region are not audio (unknown).** The PROM's boot code on Lithium generation 5 copies a table into
  a 4-page window at `0xff018000` (gated on the stamp at `0xff01c004`), and the region also has windows at `0xff004000` and
  `0xff01c000`; see [boot-path.md](../../software/firmware/visws/boot-path.md). Neither the NT audio driver (all three builds) nor the
  Linux driver touches these windows ([audio.md](audio.md)), so what they are is unknown. The table is a 256-dword block from the PROM's data module in which 117 dwords are
  written (the others hold a filler value the copy skips); the copy is the only access to the window recorded, and no read of it back was traced (established).
  Unpacking the 1.1005 data module and decoding those dwords, or a specification, would settle it. The QEMU manual page for the chip (`docs/system/i386/sgi/lithium.rst` at sgi-origami `d21ddde88792`) also lists, from PROM 1.1005 with the role untraced, an 8 MiB window at `0xfc800000` (bridge A) and one at `0xfd800000` (bridge B), and the IEEE 1394 link's window at `0xfe000000`, which chip decodes is unknown.
- **Other functions are unknown.** The video input and output paths and the Arsenic link belong to the Cobalt
  graphics pages. Whether the Lithium has a memory path of its own is unknown; a 1999 post says "Lithium chipset", by
  context the I/O side.

## The bridge window (established)

Each bridge's window starts with a standard PCI configuration header (the kernel reads the vendor and device words at
0 and 2). Two bridge-specific registers are used, both 16 bits, both outside the standard header (the kernel's comment
is "Not a standard PCI?"):

- **Bus number** at `0x44`. The NT HAL *writes* this word ([nt-hal.md](../../software/visws/nt-hal.md#pci-numbering-and-resource-assignment)): when the byte at window `+0x08` is above zero, the low byte gets the HAL's bus number for the bridge and the next byte the highest bus behind it, and the status halfword at `+0x06` is cleared with `0xf800`; when that byte is zero the bus number goes in the top byte of `+0x40` instead. So the number is the OS's to set; the HAL gives bridge B (window `0xfd000000`) bus 0 and bridge A bus 1 (established for the NT HAL). The low byte is the bus the kernel scans for this bridge. The code reads only the low
  byte. The 2.4 scan reads bridge B's value and scans bus 0 and that bus; the 2.6 scan reads both and scans both. The
  two disagree about which bridge is bus 0: 2.6 treats bridge B's number as the PIIX4's bus and bridge A's as the other,
  and 2.4 prints B's number as the second bus. A post by an SGI engineer says "the second PCI bus, normally bus one". So
  most likely B is bus 0 and A bus 1 (inferred), but **the number on a real machine is unknown** and the 2.4 reading
  scans the same bus twice if B is 0.
- **Interrupt enable** at `0x46`: eight bits, five for the INTA of each of the five device numbers and one each for the
  shared INTB, INTC and INTD. Linux enables them all on both bridges once at start-up (the 2.2 kernel writes sixteen
  ones, later kernels eight) and calls this a blind enable. Reset state and whether firmware leaves it masked are
  unknown (the PROM never writes it, so a read before any software runs on hardware would give the reset value).

**Configuration cycles, two ways.** Linux uses plain PC type 1 configuration through ports `0xcf8` and `0xcfc` with the bus
numbers above, and sets its PCI probing to that mechanism alone (BIOS and type 2 excluded). How that mechanism is split
across two host bridges (does it decode the bus number to pick a bridge?) is not described by any Linux code. This is
Linux's expectation only (inferred).

SGI's NT 4.0 HAL does not use the ports. Its PCI accessors (`HalpPCISynchronizeTypeBorg`, the `HalpPCIRead` and `HalpPCIWrite` routines with the `TypeBorg` suffix, and `HalpPCIConfig`, in `halborg.dll` 1.3; established, read in full) reach a device through the window of the bridge that owns its bus: the address
register is the 32-bit word at window `+0xf8` and the data is the word at `+0xfc`, with the byte or halfword lane picked by
the low address bits. The address word has bit 31 set, the bridge's bus number in bits 23:16 (taken from the
bus handler's number, not from the `+0x44` word), the device number in bits 15:11, the function in bits 10:8 and the
dword-aligned register in bits 7:2. Each access raises the processor to the highest priority level and takes a spin
lock (skipped while writing a crash dump). After a configuration access the HAL writes `0x2000` to the bridge's own
status halfword at window `+0x06`, which on a standard PCI header clears "received master abort" (the bit is
write-one-to-clear in a standard header; inferred that it behaves so here). A read from a slot the HAL has judged absent
returns all ones without touching the bus: the check accepts a device number below the handler's slot count, and a nonzero
function only after a read of function 0's header-type byte (the exact test is not clear in the decompiled form; inferred
that it is the multifunction bit). So the two bridges decode type 1 cycles
themselves, each for its own bus, and the HAL needs no mechanism-1 port at all. Whether the ports also work on the real
machine is unknown. The PIIX4 power-off special cycle that Linux writes through `0xcfc` is Linux's own.

The windows give the bridge's own registers as well. The shipped USB driver (`sgiusb00.sys`, boot-time keyboard and mouse
support) maps bridge B's window (`0xfd000000`, `0x70` bytes) and writes all ones to the word at `+0x48`, and its
watchdog prints "PCI Error Status" and "PCI Error Status Address"; the word at `+0x48` is therefore an error-status
register that software clears by writing ones (inferred from the write and the messages; neither Linux nor the HAL
touches it). Its position next to the interrupt enable at `+0x46` and its address companion are unread.

PCI device numbers: five devices per bridge are described by the interrupt enable bits and the interrupt map (devices 0
to 4). The kernel does not say which are physical slots. Known occupants: Ethernet (Intel 82557, per the 2.2 header)
at device 3 on bridge A; the PIIX4 at device 4 on bridge B, with its IDE and USB functions. The rest of the slots (the
320 had two PCI slots on separate buses per owner posts; the 540 more) are inferred only.

The error behaviour is mostly **unknown**: no Linux code reads an error register, handles a master abort or enables parity; the shipped HAL clears the master-abort status bit after each configuration access and the USB driver clears an error word at `+0x48` (above). The
`pci_sanity_check` of the 2.2 PCI code is bypassed on this machine with the comment "Lithium PCI Bridges are
non-standard", so a probe of bus 0 for a host bridge class does not find a standard one.

## Audio engine (the Linux driver; the NT driver is checked below)

What a Windows driver needs on top of this section (codec programming values, per-period traffic, ordering, HAL needs) is on [audio.md](audio.md).

### Codec access

The AD1843's 16-bit registers are reached through a command and a data word: write the data, then the command with
the register number in the low seven bits and the direction in bit 7; wait for the busy bit. The driver waits two
ticks. A read writes the command, waits, then reads the data word. The codec link is brought up by writing the reset
bit, a microsecond later the link-enable bit alone (which also releases reset). Nothing else of the link is programmed.
The codec's INIT flag then clears 400 to 800 microseconds after the reset release ([audio.md](audio.md#2-how-the-ad1843-is-reached-and-what-the-driver-programs)).

### DMA

- Two channels: channel 1 input, channel 2 output. Each has a base register (physical address shifted right 8, with
  bit 29 set for coherence), a control register carrying the pointers and the size, and a configuration register (rate
  is the codec's, set separately). The ring is up to 8 KiB, physically contiguous, in 32-byte steps. The pointers are
  eight bits, so a ring has at most 256 steps.
- Direction of each pointer: for input the engine advances the write pointer and software the read pointer; for
  output the reverse. Software writes its pointer as a single byte, the hardware pointer is read as a byte.
- The trigger pointer and mask raise an interrupt when the hardware pointer matches the trigger pointer on the low
  (8 minus mask value) bits, so the period is 2^(8 - value) steps: 0 is one interrupt per pass of the ring, 7 is one every
  2 steps (inferred; Linux's own formula in its comment is inverted and its use agrees with this reading, see
  [registers.md](registers.md)). The status register reports trigger, overflow and underflow separately, raw: a
  condition sets its bit whether or not the mask enables it (inferred from Linux's clear-before-enable and mask-on-read).
- Formats: 16-bit two's complement (copied unchanged) and 8-bit unsigned (each byte xored with 0x80 on the way), mono or
  stereo. The codec's mu-law and A-law are the codec's, not the engine's.
- **Quirks the driver works round (established as the driver's text):** the input channel must be given a base
  address even for output-only use; when output stops the driver zeroes three words in the second and third register
  pages (the zero-sample value and copies of the DMA pointers) that the hardware does not clear. The driver says all
  three are undocumented and unsupported and "I expect this to break in a future rev of Lithium".
- A 64-bit microsecond counter and per-channel time stamp and sample counters give audio and system time pairs. The
  counter's units and base are the driver's comment, not measured.

### Interrupt

One shared line to the Cobalt interrupt controller (line 22, kernel interrupt 38). The handler reads the status
register, clears all pending bits by writing ones, and masks the result with the enabled set; the status is raw (above).

### What SGI's NT audio driver confirms (sgisound.sys 5.2.2)

Read in Ghidra for its hardware access only ([driver inventory](../../software/visws/nt-drivers.md)). Established:

- It maps the same three pages (`0xff001000`, `0xff010000`, `0xff00f000`, `0x1000` bytes each), so the page addresses are
  not Linux's invention.
- Codec access is by 16-bit accesses to the command word at `+0x18` and the data word at `+0x1c`: the register number goes in
  the low bits, `0x80` marks a read, and bit 15 of the command word is the busy flag, polled in 10-microsecond steps up to
  36,000 times (about 0.36 s). The same driver writes `+0x00` with `0x8000`, then `0`, then `0x4000` to bring the link up:
  reset, release, link enable, which agrees with the Linux register layout.
- A ring base is written as the physical address shifted right 8 with bit 29 (`0x20000000`) set.
- The silence value goes to a word at `0xff00f000 + 0x500`: `0x80808080` for 8-bit samples, `0` for 16-bit, which is the
  "zero-sample value" Linux names. The words at `0xff010000 + 0x98` and `+0x9c` are zeroed when output starts (the Windows driver) or stops (Linux).
- It never connects an interrupt (the driver imports no connect-interrupt call): it uses a timer and a deferred call, so
  NT does not depend on Cobalt entry 22 for audio. Whether entry 22 is the audio line is therefore still Linux's word only.

### The DMA engine as the NT driver programs it

Read in Ghidra with SGI's debug symbols (`sgisound.sys` 5.2.2, build time 2001-10-29: `sndStartDMA` at `0x113f2` in the NT 4.0 build and `0x10b62` in the Windows 2000 build, `sndStopDMA`,
`sndLoadDMABuffer`, `sndIoctlGetPosition`, `HwAssignDmaOffsets`, `HwInitializeCodec`, `GetLiUstMscPair`). All register access goes
through two small routines, `READ_LITHIUM` and `WRITE_LITHIUM` (offset, width 1, 2 or 4, in the first mapped page). Established:

- **Seven channel register sets, two used.** `HwAssignDmaOffsets` copies one row of a seven-row table into the channel state: base, control,
  configuration, time stamp, counter, and the byte offsets of the read and write pointers. Rows: base `0x100 + 0xc * n`, control `+4`,
  configuration `+8`, time stamp `0x300 + 8 * n`, counter `+4` after it, for n = 0 to 6 (so `0x100` to `0x150` and `0x300` to `0x334`); the
  read-pointer byte is control `+1` and the write-pointer byte control `+0`. The driver gives input row 0 and output row 1, the same as
  Linux's two channels. That rows 2 to 6 exist in the silicon is inferred from the table only.
- **Start (`sndStartDMA`).** Output only first clears the enable bit and writes the control word, and zeroes the two words at `+0x98` and
  `+0x9c` of the second page (`0xff010000`); both directions then write the ring base (physical address shifted right 8, bit 29
  set), the configuration word (format `0` for 8-bit and `1` for 16-bit in bits 1:0, stereo in bit 2, output in bit 3; other bits as the
  shadow copy holds them), then the control word, one store carrying the size code in bits 30:28 (7 for the 8 KiB ring, which is the only size the driver sets up) and the enable bit 27. The silence word (`0x80808080` for 8-bit, `0` for 16-bit) is written to `0xff00f000 + 0x500` before the
  enable. The driver keeps a shadow copy of every register it writes and ORs bits into the shadow, so it never reads configuration
  or control back.
- **Pointers.** Rings are 8 KiB (4 KiB for the other size code) of contiguous memory aligned to 256 bytes, in 32-byte steps. The driver
  writes the software pointer as a single byte (`(write position - base) >> 5` for output, read position for input) and reads the
  hardware pointer as a single byte (control `+1` for output, `+0` for input), always as one-byte accesses.
- **Counters.** `GetLiUstMscPair` forms a 64-bit time stamp from the time-stamp word of the channel and the global `ust_high` (`+0x204`), re-reading `ust_high` until
  it is stable, and returns the channel's counter beside it. The driver zeroes the output counter at start when the pair is unset
  (and the input counter on input), so both counters are writable.
- **Link check.** `HwCheckLink` reads the halfword at offset 0 and says the link is good when bit 2 is clear.
- **What the NT driver never touches.** The interrupt status and mask words at `+0x10` and `+0x14`, any trigger pointer or trigger mask, the
  channel reset bit, and the configuration slot and lock bits. Those stay Linux-only (`inferred`). The driver runs off a timer and a
  deferred procedure (`SoundOutTransferDpc`, `SoundInTransferDpc`), polling the pointers.

### Window offsets beyond the audio file (sgilivid.sys 5.2.2)

The video channel registers and the global sync word are in [registers.md](registers.md) and [video-io.md](../../software/visws/video-io.md).

The NT video capture driver pairs each of four video channel windows (`0xf8000000` to `0xfb000000`) with an eight-byte control
pair in the audio window's page at `0xff001340`, `0xff001348`, `0xff001350` and `0xff001358` (the whole page is at
`0xff001000`; Linux names nothing above `+0x30c`). Established as mappings. The driver uses each pair the way the audio engine's
time-stamp and counter pairs are used: word 0 is a time stamp read against `ust_high` (the driver's `ReadUst`), word 1 a media stream counter
whose bit 0 is a flag and bits 31:1 a count (`ReadMsc`), both zeroed when a channel starts; established from the driver's
names and use. Which pair belongs to which channel was re-checked in the 5.2.2 build: `0xff001350` goes with the window `0xf8000000`
(`sgilivideoout1`), `0xff001358` with `0xf9000000` (`out2`), `0xff001340` with `0xfa000000` (`in1`) and `0xff001348` with `0xfb000000` (`in2`).
These four pairs continue the audio driver's array of eight-byte pairs (`+0x300 + 8n`; the audio table's seven rows are n = 0 to 6, the video pairs
are n = 8 to 11, and `+0x338` is untouched by every driver read). Established as arithmetic on the addresses; that the hardware has one array is inferred.

The same driver also maps the system time counter at `0xff001200` (`+0x200` of this page, the `ust_low` and `ust_high` words) once per channel, read-only,
and the NT time driver `sgiust.sys` maps the same eight bytes. So `0xff001200` is not a second register set sharing the page: it is the
counter the audio driver reads the high half of (`+0x204`) to extend every channel's time stamp. The audio driver never reads `+0x200` itself.
[Details](../../software/visws/nt-drivers.md).

## Byte order and widths

The chip sits behind x86 processors, so its words are little-endian as the CPU sees them (established: every driver and the PROM access it with plain 32-bit, 16-bit or byte loads and stores, and no byte swap appears in any code read). Bridge windows are accessed as 32-bit words, with the byte or halfword lane picked by the low address bits for the configuration data word (see [the bridge window](#the-bridge-window-established)). The audio ring pointers are single bytes inside a 32-bit control register and are written as bytes (see [DMA](#dma)); whether a wider write to the same register clobbers the other pointer is unknown, and a Lithium specification or a bus trace would settle it.

## Revision differences

Several generations are visible in shipped code, established: the PROM maps bridge B's revision byte and the build-stamp word at `0xff01c004` to a Lithium generation, 1 when the byte is zero, 2 to 5 for four stamp values, 6 above the last and -2 for any other value, and treats generation 5 (`0x366c3dfb`) specially (the `0xff018000` table window and the `0x4100` host-control store; see [boot-path.md](../../software/firmware/visws/boot-path.md#older-releases-and-reset)); the HAL carries one interrupt vector table for each of three board generations, with the same value for line 22 in all three ([audio.md](audio.md#4-interrupts)); and the bridge revision byte at window `+0x08` decides where the bus number lives (zero: top byte of `+0x40`; above zero: `+0x44`). The registers' differences between generations beyond these are unknown; a Lithium specification or a PROM for generations 1 to 4 would settle it.

## Interrupts from PCI devices (established, with a caveat)

The two bridges drive the Cobalt interrupt controller directly; the Lithium has no 8259. How each of the eight enable
bits is turned into controller lines is in the [interrupt page](../../platforms/visws/interrupts.md). The map the
2.6 code carries is not self-consistent; that page lists the cases.

What the NT HAL's tables give (established, read in full; [nt-hal.md](../../software/visws/nt-hal.md#interrupt-delivery-in-the-hal)): the INTA enable bit of device *n* drives Cobalt line *n*
on bridge A and line 8 + *n* on bridge B, in all three board generations. The shared INTB, INTC and INTD bits drive lines 5, 6 and 7 on bridge A and 13, 14 and 15 on bridge B, but each generation uses only part of them:
bridge A uses 5, 6 and 7 in the oldest generation, 6 and 7 in the middle one and 5 and 6 in the newest; bridge B uses 13 to 15 in the oldest and newest and only 14 and 15 in the middle one. The slots'
pins are rotated across those shared lines by board wiring in the newest generation. In the oldest generation the shared lines follow pin order (B 5, C 6, D 7 on A; B 13, C 14, D 15 on B), so the bit order is **inferred** there; in the other two the slots rotate, the tables give pin to line rather than bit to line, and which bit gates which line is **unknown**.
Bridge B's device 4 is the PIIX4 and only its INTD is wired, to line 7: the USB function's own line, an exception to bridge B's shared lines 13 to 15 (established: the NT HAL's table entry 7 and the Linux header's note on it, [interrupt page](../../platforms/visws/interrupts.md)). Linux 2.6's table sends bridge B's shared pins to lines 5 to 7 instead, which the HAL contradicts.

## Unknown, and what would settle it

| Unknown | Route |
|---|---|
| What bus numbers a boot leaves in the bridge words under Linux or a firmware that numbers them itself | A boot log of Linux 2.6 on a real machine (the kernel prints both); a PROM. (The NT HAL numbers B as 0 and A as 1 and writes them itself.) |
| Type 1 decode across two bridges; how the bridges decode the memory and I/O windows | The Lithium specification, or a hardware probe of the bridge words before any software runs |
| Error reporting, parity, master abort | Same |
| Reset state of the interrupt enables and the bridge header | Same |
| Meaning of the undocumented audio words; the rest of the audio register file | The NT audio driver, the specification |
| Other functions of the chip, including any memory or video role | Same |

## Reset values and the bridge words nobody documents: what the shipped code settles

**What an emulator should reset to.** No shipped code depends on a bridge value read before its first write (they are read-modify-writes or read-and-restore tests), so no guest read here observes a reset value. Use zero for every
bridge register except the identification, and for the bus-number word `+0x44` the values the firmware would leave: primary 0 and subordinate `0xff` on bridge B, primary 1 and
subordinate `0xff` on bridge A (a model choice, **inferred** from the PROM's numbering; the HAL rewrites both). Zero for `+0x46` is also a model choice: the PROM never writes it
and Linux enables every bit itself.

Read from the disassembly of the PROM boot block, self-test and set-up routine (1.1005; the same writes in 1.0006) and of the
HAL's bridge set-up and window mapping (`halborg.dll` 1.3). Nothing here is a reset value. Reads that come before the first
write are all read-modify-writes or read-and-restore tests, so no code depends on the value read: the boot block's OR into `+0x58`
(`0xffffc505`, 1.1005), the set-up routine's masks on `+0x60` to `+0x70`, the device scan's change to a device's word, the HAL's
changes to `+0x40` and `+0x44`, and the self-test's read, test and restore of `+0x58`, `+0x44` and `+0xf8` (`test+0x51ad`, bridge B
only). The self-test's identification check (`test+0x5222`) reads bridge A's word and reads bridge B's only when A matched; it
records a mismatch in extended CMOS and does not halt.

- **Registers `0x4a` to `0xf4`.** In the routines read, only `+0x58`, `+0x60` to `+0xdc`, `+0xf8` and `+0xfc` are accessed besides
  `+0x40` to `+0x48`. No access to `+0x4a` to `+0x54`, `+0x5c` and `+0xe0` to `+0xf4` was found there (the PROM's generic
  configuration routines were not searched for a base-plus-offset access); whether those registers exist is unknown. The PROM
  writes `+0x04`, `+0x06`, `+0x40` (1.0005 on) or `+0x46` in none of the routines read, and the self-test reads and restores the word that holds `+0x44` and `+0x46` (bridge B), so a
  read of `+0x04`, `+0x06` and `+0x40` before any operating system has run would be a reset value.
- **`+0x40`.** The HAL uses its top byte for the bus number when the revision byte is zero (a read-modify-write); PROM 1.0002 and
  1.0004 read-modify-write it with fixed bits, and 1.0005, 1.0006 and 1.1005 do not (checked in all five images: the set-up
  routine of 1.0002 and 1.0004 has the `+0x40` stores before the `+0x48` store, the other three begin at the `+0x48` store).
  Meaning unknown. In 1.0002 and 1.0004 the stores also clear bits 31:24, the byte the HAL uses for the bus number (bridge A then gets bit 24 set).
- **`+0x48`.** All ones are written by the PROM and nothing reads it. It is an error word in the NT USB driver's own message. Which
  events set it, and parity reporting, are unknown.
- **`+0x58`.** The boot block ORs in the low five bits (before the self-test and main module), the self-test requires bits 1:0 to
  toggle (bridge B only), and the main module then stores a value with bits 11 and 4:0 set. The final value after a normal boot is therefore that
  stored value; meaning unknown.
- **`+0x60` to `+0xdc`.** Thirty-two words, indexed by PCI device number (inferred: the PROM's device scan, `1.1005@0x111aae9`,
  walks buses, devices 0 to 31 and functions 0 to 7 and, when it finds vendor `0x1077` device `0x2100` (a QLogic ISP2100 Fibre
  Channel adapter) at function 0, read-modify-writes the dword at `0x60 + 4 * device` of the window of that bus (bus 0 is bridge B,
  others A; `0x111ab46` to `0x111ab5e`): clear bits 7:6, set bits 9:8). The set-up routine's five words (`+0x60` to `+0x70`,
  `1.1005@0x111b511`) are devices 0 to 4. The PROM relies on bit 10 meaning coherent DMA and on four more bits meaning stream
  buffering only through the names of the two firmware settings. Bits 9:8 are set only for that adapter: their meaning is unknown.
- **`+0x44`.** Writable: the HAL read-modify-writes it and the PROM stores its two bytes separately.
- **`+0x46`.** The self-test requires bits 13:8 to be settable (bridge B only) in addition to the eight bits the kernels use; the HAL sets bits only.
- **Inbound DMA, error and parity reporting, audio interrupt.** No shipped software configures an inbound window or reads an
  error word, and the audio interrupt is not connected by the NT driver. All stay as already recorded.
  What a bus master should see is therefore the stock x86 expectation (established): the HAL and the drivers hand devices plain physical RAM addresses (the audio ring base is the
  address shifted right 8), with no translation or scatter-gather. RAM is at most 1 GB on the 320 and 2 GB on the 540, so an emulator exposes all of RAM at its physical
  address, up to 2 GiB. What a master sees at or above `0x80000000` (a peer's memory window, or nothing) is unknown; the shipped code never makes a master reach it.

The access list is from immediate addresses and the set-up routine's window pointers in those images; code that reaches a window
through a stored pointer elsewhere was not searched.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md) and [the bridge window](#the-bridge-window-established) |
| reset values | [what the shipped code settles](#reset-values-and-the-bridge-words-nobody-documents-what-the-shipped-code-settles) |
| bring-up sequence | [codec access](#codec-access) and [the NT driver's sequence](#what-sgis-nt-audio-driver-confirms-sgisoundsys-522) |
| interrupts | [the audio interrupt](#interrupt) and [PCI interrupts](#interrupts-from-pci-devices-established-with-a-caveat) |
| DMA and descriptor formats | [audio DMA](#dma) and [the NT driver's reading](#the-dma-engine-as-the-nt-driver-programs-it) |
| byte order | [byte order and widths](#byte-order-and-widths) |
| error behaviour | Unknown: only the audio overflow and underflow bits, the host control link-failure bit, the bridge master-abort bit and the bridge error word at `+0x48` are used by any code, see [the unknowns table](#unknown-and-what-would-settle-it); would be settled by the Lithium specification or a hardware trace |
| timing and ordering | [per-period traffic and ordering](audio.md#5-per-period-traffic-and-ordering-the-cost-of-hosting) |
| revision differences | [revision differences](#revision-differences) |
| software expectations | [what the NT driver confirms](#what-sgis-nt-audio-driver-confirms-sgisoundsys-522) |
| pixel formats and arithmetic | [video window offsets](#window-offsets-beyond-the-audio-file-sgilividsys-522) and [the video channel's pixel formats](../../software/visws/video-io.md#pixel-formats-colour-conversion-and-scaling) |
| algorithms | [audio DMA](#dma) (8-bit sample inversion, trigger period, time-stamp pairs) |
| errata and driver workarounds | [quirks the driver works round](#dma) |
| board wiring | [what the chip is](#what-the-chip-is) and [the interrupt page](../../platforms/visws/interrupts.md) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 5 gaps fixed, 10 hardware-only, 24 model approximations listed below.

- Bridge words `+0x04`, `+0x06`, `+0x40` and `+0x46` reset to 0. The page calls every reset value unknown.
- Bridge revision byte `+0x08` reads 1. The page gives only zero and nonzero, with the values unknown.
- Bus numbers reset to `0xff00` on bridge B and `0xff01` on bridge A. Partial: whether bridge B is bus 0 on a real machine; the QEMU manual page cites a registry export this repository does not hold.
- Each bridge window decodes 4 KiB. The page says the extent is unknown.
- The 540 uses the 320's memory and I/O windows. The page has them only as inferred to match.
- Port configuration cycles reach bus 0 through bridge B and bus 1 through bridge A. The page says how the two bridges split these is unknown.
- A window cycle for the other bridge's bus master-aborts, and a read of an absent device returns all ones with bit 13 of `+0x06` set. The page calls error reporting unknown.
- Bus-master addresses at `0x80000000` and above are not forwarded, which caps masters at 2 GiB. The page says what masters reach is unknown.
- Processor I/O below `0x8000` goes to bridge B and from `0x8000` to bridge A. The page says whether that split is a decode is unknown.
- Interrupt enable `+0x46` and interrupt mask `+0x14` reset to 0. The page calls both reset values unknown.
- Trigger pointer and mask are stored and raise nothing, and status bits 1, 3 and 15 never set. Partial: whether a real engine sets the trigger bits (audio question 2 in [the open questions](../../questions/visws-audio-open.md)).
- An output channel that underflows holds its pointer, sets status bit 2 and gives no credit for idle time. Partial: whether an underflowed channel repeats its last sample or stops (audio question 3).
- An input channel that overflows sets status bit 0 and keeps one step free. The page calls overflow behaviour unknown.
- Host control reads back bit 0 once link enable is set, with bits 1 and 2 clear, and stores bit 8. The page calls the read-back and bit 8 unknown.
- Codec INIT clears 600 microseconds after the link comes up (reset released and link enable set). The page gives 400 to 800 microseconds from reset release, not the point.
- A codec command written during INIT is held busy until INIT clears. Partial: whether hardware holds busy through INIT or shows INIT already clear (audio question 4).
- A codec command while the link is down or in reset is refused and logged. The page calls this unknown and suggests dropping the write with busy clear.
- The time counter counts at 1 MHz from the machine's virtual clock, starting at reset. The page infers the rate and names no clock source.
- Reads of the time counter never tear across a carry. Partial: torn reads near a carry (audio question 9).
- Format values 2 and 3 are taken as 16-bit. The page defines only 0 and 1.
- Sample rates are clamped to 4 to 54 kHz. The NT driver's list includes 56000 Hz (audio page, section 7).
- The silence word at `+0x500` and the words at page two `+0x98` and `+0x9c` are plain storage that reads back. The page calls their meaning unknown.
- A mono input row takes the mean of the two sides. The page calls mono behaviour unknown.
- Video-locked sampling (registers 16 and 19) is not modelled. The page documents the NT driver writing them when an application selects a sync source.
