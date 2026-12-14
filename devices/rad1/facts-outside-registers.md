# RAD1 audio ASIC: facts outside the register file

The register contract is [devices/rad1/registers.toml](registers.toml), published as
[devices/rad1/registers.md](registers.md), with each entry graded. This page keeps
the facts that are not register entries: where the part sits, what its PCI
configuration shows, how software reaches it, and what differs on the PCI
audio board (revision `0xd0`, board 13).

## Placement

- On Octane and Octane2 the onboard RAD is PCI `10a9:0005` at device 3,
  function 0, behind the onboard Bridge, with revision `0xc0` (board 12).
  **Established**, from a published OpenBSD/sgi boot transcript of an Octane,
  which prints the RAD1 line. That transcript shows no status or configuration
  words.
- The *OCTANE Technical Report* places built-in audio behind the Bridge. It says
  the baseline audio generates the shared media timeline clock and that RAD
  associates UST with media sample counts (PDF pages 58 to 60 and 65 to 66,
  printed pages 3-3 to 3-5 and 3-10 to 3-11). **Established** as to what the
  report says. The report gives neither the tick period nor any register
  behaviour.
- The same report's audio figure (PDF page 62, printed page 3-7) labels the Octane output converter **AD1859**, the input
  converter **320AD58** and two on-board oscillators, 98.3040 and 90.3168 MHz. **Established** as to what the figure says; it is the
  published baseline design, not a measured board-12 sample, and it differs from the MediaIO board's codec set
  ([BaseIO page](../baseio/README.md)). How the RAD drives either converter (control path, registers, wiring) is **unknown**: no held
  source shows it, and the MediaIO's serial volume and mux wiring must not be carried over on this evidence.
- The PCI audio board is the same ASIC family on an add-in card. Where it sits
  is in the [board 13 section](#pci-digital-audio-board-revision-0xd0-board-13).

## PCI configuration

- The class code (config offset `0x08`, bits 31:8) reads zero. See
  `PCI_CLASS_OCTANE` in the register file. **Established**, from one public
  Linux `lspci` dump of the onboard RAD (linux-pci-list message
  `20170213224512.GA8080@bhelgaas-glaptop.roam.corp.google.com`, 2017-02-13).
- The same dump's Status word has FastB2B (bit 7) and DEVSEL slow (bits 10:9,
  value `10b`) set, and target abort signalled (bit 11). SERR, PERR and INTx are
  clear. **Established** for those bits in that dump. Bit 11 is a
  write-one-to-clear error bit, so the dump records a target abort that had
  happened, not a reset value. No public source gives a reset value or a
  post-firmware Status value for board 12. Both are **unknown**.

- **Configuration writes by the IRIX driver (software expectation).** Before any BAR0 store, the start routine (`rad_start_subsys`: IP30 `0x888`
  and `0x89c`, IP35 `0x924` and `0x938`, IP27 `0x904` and `0x918`, IP32 `0x640` and `0x654`) sets config `0x04` (four bytes) to `0x00000006`,
  memory space and bus master on, I/O space off, and config `0x0c` (four bytes) to `0xffffffff`, which asks for the largest cache line size and
  latency timer the chip will take; it then waits 1 ms and starts the register writes. In the IP30 build the first store through the `0x228` base is `sw` at `0x8bc`, which uses the pointer loaded from offset `0x228` of the driver structure; it comes after both config writes (`0x888` and `0x89c`). That the base is BAR0 is **inferred**. The four stores before the config writes (`0x864`, `0x868`, `0x874`, `0x880`) go through a pointer loaded from the global pointer area, not through the base. Which of the byte values the chip keeps is **unknown**.
  Config `0x0c` bits 31:16 (header type, BIST) are not writable in the PCI specification. The driver reads config `0x08` only, once, at attach.

## Access and byte order

- The IP30 driver reads and writes the registers it uses (the counter at `0x30`
  and the enable stores at `0x40`, among others) with ordinary aligned 32-bit
  loads and stores, and does no byte swap of its own. **Software expectation** from the
  IP30 `rad_dd.o` object.
- OpenBSD's Bridge code gives `10a9:0005` the native, non-swapping bus space tag,
  and its resource setup keeps the programmed-I/O swap bit the PROM left in
  place while it changes the DMA swap bits. **Software expectation** as a public driver's
  choice (`sys/arch/sgi/xbow/xbridge.c` at the `references/code/openbsd` pin, `7011342f6a72`,
  lines 1138 to 1150 and 2445 to 2509). OpenBSD attaches no audio driver on the
  captured Octane, so the tag is a driver choice and not a read of the chip.
- The Bridge's rule for narrow and aligned accesses through a device window is in
  [bridge-family.md](../bridge/family.md). Whether the RAD itself maps each PCI
  byte to the same register byte is **unknown**.

## Clock generator writes (IRIX 6.5.30 IP30 `rad_dd.o`)

- `0xa4` has three store sites. `rad_set_clockgen` (`.text` 0x4a58) stores the word it builds from its fraction
  arguments: remainder in bits 31:16, `-denominator & 0xffff` in bits 15:0. The board-mode 7 and 13 branches (0x4a0c,
  0x4a14) call `rad_vl_set_clockgen` and rejoin at 0x4a1c, before the word is built, so the store runs on every board
  mode that gets past the three early exits at 0x4934, 0x4950 and 0x498c. A `0xffff` word is remainder 0 over
  denominator 1, an integer divisor, not a fixed write. **Software expectation** for the instructions.
- `rad_update_ksync` stores `0xa4` at 0x722c and 0x72e8. The 0x722c store is the common tail of several branches and
  writes whichever of these rate-table words the branch loaded: `0x011ffe89` (0x7214), `0x0054fd8f` (0x71f4),
  `0x00acfd8f` (0x73b4) and `0x0039ff83` (0x73f4). It runs when the shadow word or the `0xa0` word differs from the
  table pair (compares at 0x7220, 0x7270, 0x727c, 0x73c0, 0x73cc, 0x7404, 0x7418). The 0x72e8 store replays the word
  `rad_set_clockgen` left in its shadow. **Software expectation** for the instructions. The four constants have the layout above
  (`0x011ffe89` is 0x11f over 0x177): **inferred**. The path 0x71fc, 0x7254, 0x725c, 0x73a8, 0x7428 reaches the same store with a word read from the stack (`lw a4,4(sp)` at 0x71fc) instead of a table constant.
- No store in the IP27, IP30, IP32 or IP35 objects uses displacement `0xac`. In `rad_set_clockgen` (IP30 0x49d0 to
  0x49f8) the `0xac` store takes its offset from the `.rodata` table `0xb4, 0xb0, 0xac, 0xa8`, indexed by the clock
  generator's id (field +520 of the generator object), and stores the master object's select value masked with 7. All
  four objects carry the same table. **Software expectation** for the instructions.
- The test at 0x49c8 is not a board-mode test. It branches on whether the master argument (the second argument, saved
  at +512 of the generator object) is non-null. **Software expectation.**
- Which ids occur depends on the board mode. `rad_create_clockgen` (0x268c) gives creation index 0 to 3 ids 0 to 3, but
  on mode 13 gives index 2 id 0 and index 3 id 1, and `rad_start_subsys` creates indexes 0 and 1 only when the mode is
  not 13. `rad_get_cg_id` (0x586c) returns at once on mode 13, and nothing in `rad_dd.o` calls it, so the ids stay 0 and 1. Generators 4 and 5 never reach the table: creation stores 0 to their +524 (0x2908, 0x291c), so `rad_set_clockgen` leaves at 0x4950. On other modes it picks an id
  from 0 to 3 for each generator. So on mode 13 the driver writes `0xb4` and `0xb0` but never `0xac` or `0xa8`; on
  the other modes all four can be written. **Software expectation** for the code (IP30 build; the IP27 and IP35 objects have the
  same function shapes, compared by structure and not instruction by instruction). What any of these registers does
  on the PCI board is **unknown**.

### Register names and board 13 (answer for registers `0xa4` and `0xac`)

The IRIX 6.5.7 audio header names the clock block `0xa0` clock generator interrupt control, `0xa4` clock generator
remainder, `0xa8`, `0xac`, `0xb0` and `0xb4` the frequency synthesiser 3, 2, 1 and 0 master-select registers, and
`0xb8`, `0xbc` the two master PLL lock controls (software expectation, header). The driver reads that way: `0xa4` carries the
fraction word and is written on the board-mode 13 (PCI digital audio board) and the analog-board paths alike, at the
same three store sites; `0xac` (synthesiser 2 select) is stored only for a generator with id 2, and board mode 13 never
creates one, so the PCI digital board's driver writes `0xb4` and `0xb0` and never `0xac` or `0xa8`. So the driver
treats `0xa4` as present on every board and `0xac` as used on the other board modes (software expectation). Whether the
PCI board's silicon implements `0xac`, and whether the analog boards respond at `0xa4`, is **unknown**; a read of both
on each board type after reset settles it.

### A software write to a descriptor RAM entry while its channel runs

**Unknown: whether the entry accepts the write, ignores it or is not shared with the running engine; settled by
writing a live entry on a board and checking the ring.** Evidence: the IRIX drivers and the diagnostic read and write
the sixteen entries only with the channels idle, and the diagnostic puts the chip in a RAM-test mode (a bit of the
misc-control register at `0x70`) before it walks the RAM with test patterns and reads it back, so entries are plain
read/write storage while idle (software expectation). The driver writes each channel's working registers
(`0x4c0` up) and the entry for the next lap with the same value, and no shipped code writes an entry of a running
channel, nor builds the analog-output link into a digital entry the question describes. A model that refuses the write,
accepts it or ignores it is making a choice, not copying hardware.

## Refill tick in the IRIX kdsp framework (IP27 `kdsp_di.o`)

The kdsp framework member `kdsp_di.o` of the 6.5.30 IP27 `kdsp.a` (SHA-256 `ebd554d7`, 160,516 bytes) runs the periodic service for the started stream devices. Offsets here are `.text` offsets in that object. A listing of it numbers the same code 0x34c8 higher.

- **Software expectation for the instructions.** `kdsp_timercallback` (`.text` 0x0, 1192 bytes) calls each subsystem's entry at +0x1b0 (the load at 0x3c, the indirect call at 0x40), then, for each device, reads the byte at +0x274 (0x64) and calls the entry at +0x278 (load at 0x68, call at 0x6c). What the byte test selects is inferred.
- **Software expectation for the instructions.** `kdsp_timercallback` loads device +0x22c (at `.text` 0x2d4) and stores it into header word 1 (at 0x2d8). **Inferred.** That header word is the write index; the instructions do not show the name. The branch that selects this store for output devices is inferred.
- **Inferred.** The fill is header word 1 minus word 0, plus device +0x220 when negative. For an output device the frames the tick may move are `device[+0x298] + (clock generator[+0x1d8] << device[+0x23c]) - fill`, shifted right by `device[+0x23c]`, and zero when negative. The input path storing word 0 and the meaning of the +0x274 byte are from the same listing reading. Single listing reading; the relocations that name the called routines were not read, so the link from the tick to the RAD's own update routine is also inferred.

## DMA request

- The IP30 driver's memory-to-PCI helper (`Mem_to_PCI_DMA`, `.text` `0x4fb0` to
  `0x4ff4`, which is file offsets `0x7268` to `0x72ac`; an earlier version gave the file
  offsets as `.text` offsets) converts a kernel address to a physical address, asks the
  PCI I/O layer for a DMA translation with flags `0x50` (`pciio_dmatrans_addr`), and
  returns the result. **Software expectation** from the IP30 `rad_dd.o` object. The helper does not
  itself write the descriptor. That its callers store the returned address in the
  descriptor's low and high words is **inferred**, not re-read here. The Bridge decides the translation that actually applies (direct,
  ATE-translated or 64-bit), as [bridge-family.md](../bridge/family.md) describes.

## PCI Digital Audio Board (revision `0xd0`, board 13)

This is the add-in card the Tezro, Origin 350, Onyx 350, Onyx4 and O2 captures
report as `RAD revision 13.0`. It is a digital card: ADAT and AES3 in and out.
The register file covers the chip; the rows below are what differs for this card
or what the card's documents add.

### Identity and configuration

| Item | Value | Grade |
|---|---|---|
| PCI vendor and device | `10a9:0005` | **software expectation** (driver registration, same as the other boards) |
| Revision byte | `0xd0`: board 13, chip revision 0 | **inferred** from the `13.0` hinv line; no capture shows the raw byte |
| hinv line | `Iris Audio Processor: version RAD revision 13.0, number 1` | **established** (captures) |
| Number with several cards | `number 2` and so on, by attach order; the audio panel names them `RAD 1`, `RAD 2` (board guide, pp. 11 and 14) | **inferred** |
| Driver class and type | inventory class 10, type 5 | **software expectation** |
| Part numbers that report 13 | not recorded. The board guide covers 030-0950-001, 030-0950-002, 030-1649-001 and 030-1441-001 (Table 1-2, p. 8); no capture names its part | **unknown** |
| Part 030-1441-001 (Visual Workstation DA1100) | the board guide's Table 1-2 lists it as designed for the Visual Workstation 320 and 540 and usable on every IRIX platform; a photograph of a DA1100 shows that assembly number and a RAD1 (LSI L2A0470 "RAD1 REV B", date code 9843) at U18. Whether it reports board 13 is not shown. See [the DA1100 section below](#the-da1100-as-a-pci-card-on-the-visual-workstations-host) and [option cards](../../software/visws/option-cards.md#da1100-identity) | **established** (guide) for the assembly; **inferred** (legible marking in one photograph) for the chip, **unknown** for the board number |
| Class code | not recorded for the card. Do not carry the Octane's zero over as the card's value | **unknown** |
| Subsystem vendor and device | not recorded; `hinv` prints vendor and device only | **unknown** |
| Config Status half (bits 31:16) | not read on any board-13 card. The board-12 value `0x0480` is not this card's | **unknown** |
| BAR0 | 32-bit memory, at least `0x2000` bytes mapped by the driver (`BAR0_SIZE`); no other BAR, expansion ROM or capability is known | **inferred** size, **unknown** other BARs |
| Interrupt pin | not recorded | **unknown** |
| PCI priority and read-response buffers | priority 1 and two read-response buffers requested (board 12: priority 2 and three buffers) | **software expectation** (driver) |

### Startup writes that differ from board 12

The register file lists every start value with its board. The writes that differ
for board 13 are:

- `0x4c` starts at `0x05000000` (board 12: `0x03000000`).
- `0x54` starts at `0` (board 12: `0x40000000`).
- `0x50` starts at `0x20000000` (board 12: `0x60000000`). The IP30 reading
  leaves this value unknown; see Not settled.
- `0x84`, `0x88`, `0x8c` and `0x90` are written `0` at start. Board 12 writes
  `0x8c` = 2, `0x90` = 2 and `0x88` = 3 at the end of start, and does not write
  `0x84`.
- No `0x40` write follows enable on board 13 in the IP27 and IP35 objects; see
  Not settled for the one conflicting reading.

**Software expectation** from the driver objects. Almost none of these registers are read
back by the driver, so their readback behaviour is **unknown**.

### Analog and digital I/O

| Question | Answer | Grade |
|---|---|---|
| Connectors on the card | ADAT optical in and out; a DB15 breakout with AES-3id coaxial in and out and two video reference BNC loops; a feature connector that only Origin 200 servers use. No analog connector appears in the drawing, the specification table or the pinout table | **established** (board guide, pp. 2, 18, 19) |
| Analog interfaces on board 13 | the driver creates no analog input or analog output interface on board mode 13. The board-13 branch skips both, in the IP27 object and in the IP35 interface-creation routine | **software expectation** |
| Analog channel registers on the die | types 0 and 1 have register blocks in the file. The ASIC is shared with the analog boards, so the registers are present on the die; the card has no analog circuit to drive | **inferred** |
| Digital-only card | consistent with the connectors and with the missing analog interfaces. The board guide cannot tie this to board 13 directly: its own hinv example (p. 11) reads 12.0 | **inferred** |
| Video reference and genlock | two BNC loops on the card; the driver measures video-field events through status slot bits | **established** (guide) for the loops; **software expectation** (driver) for the field events |

### Status DMA and descriptors

The status ring and the descriptor rules are the same on every board. Two
board-13 points the driver shows:

- After a one-shot start, the driver polls the completion word up to 100 times
  with 5 microsecond delays (`STATUS_ONESHOT_POLLS`, `STATUS_ONESHOT_POLL_US`).
  **Software expectation**.
- The driver reads the other words of a status slot after it sees bit 31 of
  `+0x7c`, so the slot must be complete before that bit is visible. **Inferred**
  from the read order.
- Each status slot carries the current byte pointer of each channel at a fixed
  offset (`status_pointer_slot`: ADAT input `+0x00`, AES3 input `+0x08`, analog
  input `+0x10`, ADAT input subcode `+0x18`, AES3 input subcode `+0x20`, ADAT
  output `+0x28`, AES3 output `+0x30`, analog output `+0x38`). **Software expectation**.
- The driver never stores a 64-bit field in DMA memory. A descriptor address is
  two 32-bit register writes. **Software expectation** for the code the driver reaches.

### UST on board 13

- At load the driver does one 64-bit read of the Bedrock real-time clock control
  register (`0x604200` in the local block). It keeps a flag that is set when
  `(value & 0xf000) == 0x4000` (`UST_BEDROCK_FLAG_MASK`, `UST_BEDROCK_FLAG_VALUE`).
  **Software expectation**. Bit 14 is undefined in the local block
  ([bedrock-local-block.md](../bedrock_lb/README.md)).
- The board-13 reset routine raises the interrupt level, then writes `0x40` with
  `6` and then `2` when the flag is set or the brick type is 55, 56, 57, 69 or 81.
  Otherwise it writes `4` and then `0`. It then stores a software UST offset.
  **Software expectation**. The board-12 reset routine returns without a write.
- The tick period is set only in that reset routine. It is either 960 ns
  (`UST_TICK_NS_FIXED`) or `((register >> 4) & 0x3ff) * 10 + 10` from the Bedrock
  register; a field of 79 gives 800 ns. **Software expectation** for both values. The
  condition that picks one is **unknown**.
- The position read path depends on the same flag and brick type. If the flag is
  set or the brick type is 55, 56, 69 or 81, the driver reads the 32-bit position
  register directly at `BAR0 + index*4 - 0x40`. Otherwise it uses the status-slot
  copy. **Software expectation**. Which path a Fuel or Tezro takes is **unknown**.
- The driver derives a node and widget number from the BAR0 PIO address and calls
  an I/O-brick type lookup. What a Fuel or Tezro returns from that lookup, and what
  they hold at `0x604200`, is **unknown**.

### Interrupts and DMA

- The driver registers no interrupt. It imports PIO windows, DMA address
  translation and a PCI error handler. Completion and position are polled.
  **Software expectation**.
- Unknown on this card: the byte order of sample words in memory, whether the
  card negotiates 64-bit data phases, and whether it drives dual-address cycles.
  The driver gives it two 32-bit address halves and nothing else about width.
- The driver polls the status word in memory and does not flush the bridge until
  stop. A status write therefore has to be visible without a flush.
  **Inferred** from the polling loop.

### Where the card sits

| Machine | Evidence | Grade |
|---|---|---|
| Tezro | `RAD revision 13.0` in 5 of 17 captures, each with a `MAD revision 1, number 1` line for the tower's onboard audio. The RAD is listed with the option-card buses, on the second PIC bus, not the IO9 bus | **established** (captures) |
| Origin 350, Onyx 350, Onyx4 | `RAD revision 13.0` in 3 of 12, 5 of 10 and 2 of 3 captures | **established** (captures) |
| Onyx 3000 | the system ships with one PCI Digital Audio Board in the I-Brick. The board guide (p. 8) excludes 030-0950-001 and 030-0950-002 from it | **established** (guide) |
| O2 | `RAD revision 13.0` as a PCI card in slot 3. Its analog audio is the onboard part, `A3 revision 0` | **established** (capture) |
| Origin 2000 | one capture with `RAD revision 13.0, number 2` in a PCI slot | **established** (capture) |
| Fuel | no RAD in any of 36 captures. 13 show a MAD (DM8) board | **established** (captures); whether a RAD works in a Fuel slot is **unknown** |

Analog RAD exists only as the Octane and Octane2 onboard part (board 12) and the
Onyx2 and Origin 2000 MediaIO daughtercard (board 7). A RAD on a Tezro, Origin 350
or Onyx 350 therefore never plays analog.

### Correction: the Tezro tower's onboard audio

[drivers.md](../../software/kernel/audio-drivers.md) and [survey.md](../../software/kernel/audio-survey.md) said the Tezro
tower's onboard audio was probably a RAD at board 13. That is withdrawn. Review of
the published Tezro hinv records (11 single-module records from 10 captures that
list adapter IDs and carry an IO9) finds the tower's onboard audio is the ICE1724
(`1412:1724`, see [dm8.md](../dm8/README.md)). It sits behind a TI PCI2050 bridge
(`104c:ac28`) with the IO9 bus devices, and `hinv` prints `MAD revision 1, number 1`
for it. The RAD 13.0 seen on Tezro is an optional PCI card. The ICE1724's place
behind the bridge is **inferred** from listing order alone. The raw captures were
not re-read for this update, so the ICE1724 placement stays **inferred** until a
capture settles it.

## The DA1100 as a PCI card on the Visual Workstation's host

The DA1100 is the Visual Workstation 320 and 540's digital audio card, assembly 030-1441-001 (verdict and evidence: [option cards](../../software/visws/option-cards.md#da1100-identity)).
Its ASIC is a RAD1, so the register file, the status DMA and the descriptor rules above are the contract for it, and nothing in them is specific to
the Octane or the Origin. Its Windows driver (`sgirad.sys`) and any capture of its configuration space are not held, so every row that depends on them is **unknown**.
Where a row says the existing record covers an item, it covers it as the IRIX driver uses the chip; the grade says how far that carries to this card.

### What the existing record covers

| Item | Covered by this page and the register file? | Grade for the DA1100 | Gap |
|---|---|---|---|
| Vendor and device `10a9:0005` | yes: `rad_init` registers it in all four builds | **software expectation** for the chip (driver registration); **inferred** for the card (no read) | a configuration dump of a card |
| Revision byte | partly: board 13 is `0xd0`, from the hinv `13.0` line | **inferred** (the "RADICAL" silkscreen matches the driver's board 13 label; no capture shows the byte or which part numbers report 13) | the raw byte on any board 13 card; the chip revision nibble |
| Class code | no: the Octane's onboard RAD reads `0x000000`, a card has not been read | **unknown** | a configuration dump; the model's `0x000000` is an approximation |
| Subsystem vendor and device | no: the driver never reads config `0x2c`; the public PCI ID list holds no subsystem line under `10a9:0005` (list of 2026-10-01) | **unknown** | a dump; the Windows INF may match on it |
| BARs and their sizes | partly: BAR0 is mapped as `0x2000` bytes (memory space 8, offset 0); the register file ends at `0x121f` | **software expectation** for what the driver maps; **inferred** that BAR0 decodes at least that and is 32-bit memory | the size the card answers to the PROM's `0xffffffff` sizing write (the VW PROM sizes all six BARs and the ROM register); BAR flags; whether any other BAR or a ROM exists |
| Interrupt pin and line | no: the driver imports no interrupt call and never reads config `0x3c` | **unknown** (pin); whether the silicon can raise an interrupt is **unknown** | a dump; the Windows driver's use |
| Command and cache line or latency setup | yes, new on this page (see PCI configuration above) | **software expectation** for IRIX's writes | which bits the chip implements |
| Descriptor rings and status DMA | yes: sixteen 12-byte descriptor RAM entries, per-channel working descriptors, the status ring and the one-shot transfer | **software expectation** as the IRIX driver's use; **inferred** as the hardware's structure | reset and read-back values; ring limit above 1 MiB; whether the chip drives single-address cycles when the high address word is zero (see the delta below) |
| AES3 receiver | partly: the register side is the AES3 input channel (type 2), its subcode channel (type 6), the rate code in `chip_status0` bits 26:24 and the "no valid input" status bit. The MediaIO daughtercard pairs RAD1 with a CS8412 receiver ([baseio](../baseio/README.md)); which receiver the DA1100 uses is not recorded here | **inferred** (the status names); the DA1100's receiver part **unknown** here | how the receiver's serial port and error flag reach RAD1; whether RAD1 or the host sets the receiver's mode pins; the channel-status capture format. On the MediaIO the split among RAD1 and the receiver is also unknown |
| ADAT paths | partly: ADAT input and output channels (types 4 and 5) with 16 KiB rings, the ADAT subcode channel (type 7), `central_ctrl` receiver enable and resync, the signal-present status bit | **software expectation** (driver use); **inferred** (names) | whether the ADAT receiver and transmitter logic is in RAD1 or on the card; the lock behaviour |
| Optical jacks shared by ADAT and AES | no: both guides say choosing AES on the optical jack turns ADAT off, and no register is identified for the choice | **unknown** (the guides: **established** for the behaviour) | the register or GPIO bit; the `0x7c` word on board 13 is a candidate only |
| Video sync input and the six-pin header | partly: the driver's ksync path reads video-field events from status bits 7 and 8 and `0x7c` is a "mux" word on board 13 | **inferred** | the header's signals and what the card's sync separator feeds |
| Reset | partly: the driver's block-reset sequence on `0x80` (five writes with 1 ms gaps), the UST control writes | **software expectation** (the writes); **inferred** (set bit holds a block in reset) | reset values of every register; what a PCI reset leaves; no software read of a reset value exists |
| Analog section | yes: none; the board 13 driver builds no analog interface | **inferred** | none for this card |

### Delta from the Octane, Origin and Tezro uses to a PC PCI card on the Visual Workstation

The Visual Workstation's PCI host is two bridges inside the Lithium I/O ASIC, 33 MHz, 64-bit slots, universal or 3.3 V cards in the 3.3 V slots
([lithium](../lithium/README.md)); the PROM sizes and assigns every BAR and sets the command bits before the operating system runs
([PCI scan](../../software/visws/prom-console-path.md#pci-scan-and-resource-assignment)). The IRIX uses are the Octane's Bridge, the Origin 200's and
Origin 2000's Bridge and the Origin 350, Onyx 350 and Tezro's PIC.

| Item | IRIX hosts (Octane, Origin, Tezro) | PC PCI card on the Visual Workstation | Grade and basis |
|---|---|---|---|
| Byte order of sample words in memory | big-endian CPU; the driver leaves the DMA swap bits at whatever the slot held (flags `0x50`, neither byte-stream nor word-values); Linux clears both and exposes 24-bit samples in 32-bit words | little-endian x86, no swapping bridge: a 32-bit word reaches the card with the same numeric value as a swap-clear Bridge delivers | **inferred** that the chip takes numeric 32-bit words and needs no swap setting: the Bridge specification's swap tables (see [Answers, 3](#answers-for-an-nt-audio-driver-design)) and the DA1100 guide's format of 20 or 24 bits left-justified in a four-byte word, which is a native 32-bit word on x86; whether a chip-level swap bit exists in an undecoded register is **unknown** |
| Sample formats other than 24-bit in 32-bit | the IRIX driver converts in software | the DA1100 guide lists 8-bit unsigned, 16-bit, 20 and 24-bit in three or four bytes (Appendix B, pp. 67 to 68): the Windows driver converts too, as no packing control is known | **inferred** (no hardware packing control appears in any register read) |
| Register access | aligned 32-bit loads and stores through the slot window; PIO swap setting unchanged; subcode buffers by aligned 64-bit stores that the Bridge splits | 32-bit accesses are the same numeric words; a 64-bit store becomes two 32-bit cycles in an order the host chooses | **software expectation** for the IRIX accesses; **inferred** for x86; which half lands where for the subcode buffers is **unknown** (physical packing unknown) |
| Bus interface and DMA addresses | Bridge, XBridge or PIC; the driver's DMA addresses are 64-bit with the bridge's attribute bits in the high word, never zero on IP35; two read-response buffers and PCI priority 1 asked of the bridge | Lithium bridge; the host's addresses fit 32 bits, so the high word of each descriptor is zero | **unknown** whether the chip issues a single-address cycle when the high word is zero, and whether Lithium accepts dual-address cycles; a model should treat a zero high word as a 32-bit address |
| Reset | PCI reset from the bridge, then the driver's block-reset sequence | PCI reset from the board, the PROM's scan (command bits, BARs and the interrupt line byte), then whatever `sgirad.sys` writes | **software expectation** (IRIX sequence); **unknown** for `sgirad.sys`. The IRIX sequence is the only start-up on record, so a model should expect it |
| Configuration writes by the host | IRIX writes command `0x0006` and config `0x0c` all ones before first use | the PROM sets command bits 3 and 2, adds the memory bit when it assigns the BAR, and its listed writes include no latency timer; the NT bus driver's writes are not held | **software expectation** (IRIX, and the PROM's writes as read); **unknown** (HAL, `sgirad.sys`, and whether the chip needs the latency timer IRIX asks for) |
| Subsystem ids | not read | the Windows INF or driver may key on them | **unknown** |
| Revision byte as the variant switch | the driver's board number comes from the revision high nibble: 7, 12 and 13 have paths, others none; board 12 on IP35 is a hazard | the same byte presumably chooses the "RADICAL" path in `sgirad.sys` | **inferred**; the DA1100's byte is **unknown**, present `0xd0` |
| Interrupt routing | none connected; completion and position are polled | the HAL maps pin A of slot *n* to Cobalt entry *n* on bridge A (0 to 4) or 8 + *n* on bridge B, and B to D to shared entries 5 to 7 or 13 to 15; a pin of 0 gets no line | **software expectation** (tables, [nt-hal](../../software/visws/nt-hal.md)); the card's pin and whether `sgirad.sys` connects an interrupt are **unknown** |
| Bus number and slot | the Octane's RAD is bus 0, device 3; IP35's is behind a PIC head | the card can sit behind either bridge (bus 0 is bridge B, bus 1 bridge A, devices 0 to 3), so a driver that scans bus 0 only can miss slots | **inferred** (the DA1100 guide's slot figures show two PCI buses; which slots hang off which bridge is **unknown**) |
| Time stamps | board 13 reset reads a Bedrock register and sets the tick period to 960 ns or to a value computed from it; reads the position register or the status copy by brick type | no Bedrock exists, yet the guide promises UST and MSC time stamps; the tick period `sgirad.sys` assumes is not held | **unknown** |
| Video sync | the driver measures field events from the card's video reference path; the Origin 200 media-ready server uses a feature connector | the six-pin header carries the system's internal video sync (composite, S-Video or SDI jack choice in the control panel) from the system board; K-Sync is named in the SD1100 guide only | **unknown** (header signals); the IRIX driver's ksync code exists in all four builds (**software expectation**) |
| What `sgirad.sys` adds that IRIX does not | | five stereo WAVE devices each way (eight-channel ADAT plus AES), logical devices reconfigurable as mono, stereo or eight-channel, a "start all active channels" workaround that implies channels start one by one, a "blink optical output" identify button, numbering of cards 1 to 3 or 1 to 6, the kernel device name `\\.\SgiRad1`; not supported under Windows 2000 | **established** (DA1100 guide, SSK release notes, `SgiTray.exe`) for the behaviour; the registers behind each are **unknown** |

One correction made while checking the access widths: the register file said one setup path made a 64-bit write to the clock register. In the IP30 build, the stores at `0xa0` that reach the register block are 32-bit `sw` (`0x3c58` in `rad_mclk_update_cg`, `0x4ac8` in `rad_set_clockgen`, `0xa38` in `rad_start_subsys`, and `0x7234` and `0x7300` in `rad_update_ksync`). Two `sd` stores use that offset too: `0x19e4` in `rad_create_ifs`, into a software structure loaded through gp (inferred, not a register write), and `0x2140` in `rad_create_subcodes`, onto the stack. IP27 and IP35 show the same pattern. The IP32 build has no `sw` at `0xa0`: its three stores there are `sd`, two onto the stack and one at `0x195c` through `$s3` that this page does not classify. So the subcode buffers are the only 64-bit accesses to the chip in the IP30 build, which is inferred from the two `sd` sites above.

## Public Linux driver (2008 posting)

- **Identity.** Linux/MIPS mailing list, message-id `48914C74.6090309@gentoo.org`, 31 July 2008, from Kumba, subject "[PATCH/RFC]: SGI Octane (IP30)
  Patches, Part two, Octane core". Read in full from the list archive held in the Library's mail roots (the whole 212 KB message, one patch attachment).
  The usual public address for a list post is `https://lore.kernel.org/linux-mips/48914C74.6090309@gentoo.org/`; it answered 403 to a script, so that
  URL is **not verified**. The patch carries `sound/pci/rad1.c` and `include/sound/rad1.h` (copyright Stanislaw Skowronek, 2004 to 2007), a Bridge fixup for
  RAD1, and the rest of the Octane port. The match with chips' earlier citation is now **confirmed**.
- **Provenance caveat.** The driver's start-up comment says its hex values were taken by running parts of the IRIX kernel in user space and reading the run-time
  state. Agreement between its start-up writes and the IRIX driver (for example `0x08000010` and `0x00fac688` at `0x74` and `0x78`, the reset sequence, the clock
  generator word layout) is therefore **not independent evidence**. What is independent is what it does that IRIX does not: poll the running descriptor with no
  status ring, take 1 MiB rings, and clear the Bridge swap bits.
- **What it adds.** Register names for `0x38` and `0x3c`; the AES3 rate-code table (see `chip_status0`); the sample format it exposes (24-bit samples in 32-bit
  words, big-endian host order, two channels, 32000 to 48000 Hz, 4096-byte periods, 4 to 256 periods, at most 1 MiB); the use of the running descriptor's control word as
  the progress counter; and the Bridge setting below. It never starts the status ring, never uses the position bank (`0x04` to `0x2c`), and takes no interrupt
  (it polls from a timer every tick).

## Answers for an NT audio driver design

Each answer carries its grade and what would settle the open part. Binary reads are of the 6.5.30 IP30 `rad_dd.o` (`rad_start_dma`, `rad_start_status_dma`, `rad_set_clockgen`,
`rad_create_mclks`); IP27 and IP35 have the same call structure by relocation but their start routines were not re-read.

**1. Does the position advance with the status ring off?** Yes for the hardware in the two ways a driver can see it. **Software expectation, two sources, not measured.**
- IRIX: on the first channel start `rad_start_dma` writes the descriptor, sets the channel's enable bit, then waits up to 50 times 10 microseconds for a position register
  (BAR0 + index * 4 - 0x40, the position bank) to change, retrying the enable until it has made six attempts (it then carries on regardless). Only afterwards does it call `rad_start_status_dma`, which is a no-op wait
  (300 microseconds) if the ring already runs. The ring flag starts clear, so on a first start the ring is off while the driver depends on the register advancing. **Software expectation**
  as the driver's dependency; the same code path decides which register it reads, so a channel started with the ring on is the other case. `rad_start_subcode_tx` and the status-error path in `rad_update_subsys` also start the ring, so "the ring is off at the first channel start" holds only when a data channel starts first (not checked).
- Linux: never starts the ring and tracks progress from the running descriptor's control word (`0x4c0 + 8 * n + 4`, upper bits count toward zero), which
  chips already lists as the working descriptors.
- A driver that needs no timestamps can use the running descriptor with no ring, as Linux does. The position bank adds the frame count and a counter splice. Settling the part
  that no source covers (whether the bank advances after the ring was on and then stopped): a register read on an Octane2 (a physical test, needs a proposal first).

**2. Maximum ring size.** The descriptor control word holds the length as a negative multiple of 128 bytes in bits 31:7 (25 bits as both drivers write it, **software expectation** from the driver's arithmetic and Linux's mask `0xffffff80`; that silicon implements all 25 is a **software expectation**).
- IRIX uses 4 KiB (analog, AES3) and 16 KiB (ADAT) rings and a 16 KiB status ring (**software expectation**).
- Linux programs one descriptor for up to 1 MiB (4096-byte periods, 256 periods) and warns when the size is not a multiple of 128 (**software expectation**: a driver that ran on Octane hardware).
- The silicon limit above 1 MiB is **unknown**; the field width allows far more. What would settle it: a larger ring on hardware. For a 10 ms tick at 44.1 kHz stereo (8 bytes a frame), 16 KiB (46 ms) is the IRIX ADAT size and is enough.

**3. Bridge DMA swap for a little-endian host.** **Inferred: leave both swap bits clear.**
- Linux on the big-endian Octane clears both DMA swap bits (translated and direct, bits 20 and 19 of the Bridge device register) for RAD1 after setting them for every slot at probe, and exposes the
  samples as big-endian 32-bit words (**software expectation**).
- The IRIX driver passes neither the byte-stream nor the word-values flag when it maps DMA (flags `0x50`, 64-bit addresses and the command-stream hint), so it inherits whatever the slot held;
  what the Octane PROM leaves is **unknown**.
- The Bridge specification's appendix on swapping (rev 4.0, tables 75 and 91) shows that with the swap bit clear a 32-bit word keeps its bit positions between the system bus and PCI in both a big-endian
  and a little-endian system. A little-endian host writing native 32-bit sample words therefore presents the same word values as the Octane does, so the setting is the same: swap clear. The tables cover
  processor-to-PCI transfers; that DMA through the same swapper behaves alike is the specification's text, not a table, and 64-bit data phases (tables 80 and 96) are not settled
  (see [the Bridge page](../bridge/family.md)). The IP35 boards use the PIC's per-address swap controls instead of this bit; what the IRIX driver leaves there was not read.
- What would settle it: a played ramp on a little-endian host with swap clear, or the RAD1 card's own document.

**4. Sample rates beyond 44.1 kHz.** Every rate is a master divided by an integer plus a fraction, per generator (`clockgen_load`, `clockgen_frac`, `clockgen_master_n`).
- Linux divides 176.4 kHz when the rate divides it exactly and 192 kHz otherwise, so it gets 32000, 44100 and 48000 exactly (192000/6, 176400/4, 192000/4) and arbitrary rates between 32 and 48 kHz
  approximately, with the fraction reduced to 16 bits. 22050 and 11025 divide 176400 exactly (divisors 8 and 16) and 8000 and 16000 divide 192000 (24 and 12), though Linux's ALSA limits stop at 32 kHz. **Software expectation.**
- IRIX computes the same split (integer divisor less one in eight bits, remainder and `0x10000 - denominator` in the second word, bit 10 when the fraction is under half) and attaches each generator to one of its master objects:
  44.1 kHz crystal (select 0), 48 kHz crystal (1), ADAT recovered clock (2), AES3 recovered clock (3), plus two video-derived masters (selects 0 and 1 too). The rate is capped at the master. **Software expectation** for the layout and the select values.
- The generator input being four times the object's rate is **inferred** (the factor 4 stored in each object next to the select, and Linux's 176.4 and 192 kHz masters).
- The AES3 input rate codes (STATUS_DONE bits 26:24): the IRIX 6.5.30 IP27 table maps codes 1 to 7 to 48000, 44100, 32000, 48000, 44100, 44056 and 32000 Hz, and code 0 to no rate (**software expectation**: the eight table entries read in full, `rad_dd.o` `.data` 0x8e48, SHA-256 `7928b382`). Linux's table agrees. The upper limit with an eight-bit divisor is the master rate; the lowest rate is the master divided by 256 (**inferred**).
- Unknown: the effect of the two flag bits, whether any generator can run from a rate above 48 kHz (no software tries), and the jitter behaviour. Settle with a capture on hardware.

## Not settled

- **The `0x40` writes on board 13.** Settled for the IP30 object in the verification pass:
  `rad_enable_ust` (`.text` `0x1050`) writes `0x0e` then `0x0a` to `0x40` only when the board
  is neither 7 nor 13, `rad_disable_ust` (`0x1084`) writes `0x02` under the same test, and
  the `4` then `0` writes for boards 7 and 13 are in `rad_reset_ust` (`0x10ac`). The board 12
  reset routine writes nothing to `0x40` because the board test skips it. The register file's
  `ust_control` attribution to `rad_enable_ust` for the `4`-then-`0` pair was wrong and is corrected
  there. The IP35 reading above was taken from an earlier record and was not re-read.
- **The `0x50` start value on board 13.** The register file says the driver leaves
  an unknown earlier value. The second reading of the IP27 and IP35 objects finds
  `0x20000000` written. Whether the IP30 object differs or the two readings disagree
  on the same routine has not been settled.
- **Halt on board 13.** The second reading of the IP27 object finds no write to
  `0x70` or `0x88` at halt on board 13. The IP35 reading is inferred to match. The
  halt writes in the register file are not qualified by board, so they conflict
  for board 13.
- Which part numbers report board 13.
- The Status half of config `0x04` on any board-13 card.
- The condition that chooses the 960 ns or the computed tick period, and what
  `0x604200` holds on a Fuel or Tezro.
- Bit 14 of the Bedrock register, and the meaning of the bits written to `0x40`.
- Byte order, data-phase width and dual-address cycles on the card's DMA side.
- The PCI class code, subsystem IDs and interrupt pin of the card.
- Whether a RAD runs in a Fuel.
- For the Visual Workstation's DA1100: the revision byte and BAR size it reports, whether the six-pin sync header is the board guide's feature
  connector, how the CS8412 and the optical jack choice reach RAD1, and what `sgirad.sys` writes that IRIX does not (see
  [the DA1100 section](#the-da1100-as-a-pci-card-on-the-visual-workstations-host)).

Settling any of these needs a card document, a PCI-side capture on a machine that
carries the card, or a read of the IP30 routines named above. A register capture
from a running IP35 machine is a physical test and needs agreement first.

## Sources

- IRIX 6.5.30 IP35 `rad_dd.o`, SHA-256
  `e19248075cd2bb245f722f6b10792db5629f199eb71b7276eae87ecaec5438fc`. The board-13
  rows above come from an earlier record of this object. They were not re-read
  for this page, and the routine offsets are not repeated here.
- SGI, *PCI Digital Audio Board Installation Guide*, 007-3502-003 (2000). Page
  numbers are printed pages.
- SGI, *Silicon Graphics DA1100 Digital Audio Card Owner's Guide*, 007-3873-001
  (1999), printed pages.
- Published hinv captures, counted in [drivers.md](../../software/kernel/audio-drivers.md).
