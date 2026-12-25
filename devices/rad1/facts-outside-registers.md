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

- **Configuration writes by the IRIX driver (established).** Before any BAR0 store, the start routine (`rad_start_subsys`: IP30 `0x888`
  and `0x89c`, IP35 `0x924` and `0x938`, IP27 `0x904` and `0x918`, IP32 `0x640` and `0x654`) sets config `0x04` (four bytes) to `0x00000006`,
  memory space and bus master on, I/O space off, and config `0x0c` (four bytes) to `0xffffffff`, which asks for the largest cache line size and
  latency timer the chip will take; it then waits 1 ms and starts the register writes. In the IP30 build the first store through the `0x228` base is `sw` at `0x8bc`, which uses the pointer loaded from offset `0x228` of the driver structure; it comes after both config writes (`0x888` and `0x89c`). That the base is BAR0 is **inferred**. The four stores before the config writes (`0x864`, `0x868`, `0x874`, `0x880`) go through a pointer loaded from the global pointer area, not through the base. Which of the byte values the chip keeps is **unknown**.
  Config `0x0c` bits 31:16 (header type, BIST) are not writable in the PCI specification. The driver reads config `0x08` only, once, at attach.


### PCI reads on the onboard RAD (board 12) at the PROM and under Linux

- **PCI Status after the PROM.** Config `0x04` read on the onboard RAD of one Octane2 (IP30 board assembly
  `030-1467-001` revision B, Bridge revision 4, PROM 4.17) returned `0x04800006`: Status `0x0480`, Command `0x0006`
  (memory space and bus master on, I/O space off). **Established**: Command Monitor `dump -w -x`, read only, after
  firmware initialisation, taken on the reference Octane2 on 2026-10-27 or 28. It is not a reset value; the reset
  value is **unknown**. Other revision `0xc0` onboard RADs are expected to give the same Status (**inferred**
  from the shared revision byte). The board 13 card's Status after the PROM was never read: **unknown**, would be
  settled by one config `0x04` read on a host that carries the card.
- A second IP30 read through Linux `lspci -vv` shows Status `0x0C80`: the `0x0480` bits plus signalled target
  abort (bit 11, write-one-to-clear). That bit records an abort that happened while Linux ran, so it corroborates
  only the fixed bits FastB2B and DEVSEL slow. The Bridge returns the addressed device's own Status half
  unmasked on a type 0 read, so each RAD supplies its own value and the board 12 reading cannot stand in for
  board 13.
- **PROM-time configuration reads.** The class and revision word (config `0x08`, processor physical
  `0x1f023008` on IP30) read `0x000000c0`: class zero, revision `0xc0`, matching the zero class in both Linux
  captures. **Established** at the PROM on the reference Octane2 (R12000, HEART F), 2026-09-30. BAR0 (config `0x10`,
  `0x1f023010`) read `0x00600000`, **established** at the PROM on the owner's Octane2, a value the PROM had probably
  already assigned. It is a BAR value, not a read of BAR0 offset `0x310`, not a sizing probe and not a reset
  value. The BAR size is **unknown**: the IRIX driver maps `0x20` bytes of config space and `0x2000` bytes of BAR0
  but that does not give the size. Reset and write masks of both words are unmeasured.
- **The whole configuration header, and the counter, at the PROM.** The same Octane2's PROM-monitor dump of config `0x00` to `0x3c` (word reads after PROM start-up) gave
  `0x000510a9`, `0x04800006`, `0x000000c0`, `0` (cache line size 0, latency timer 0, header type 0, no BIST), `0x00600000` (BAR0) and zero in every later word: BARs 1 to 5,
  CardBus pointer, subsystem id, expansion ROM, capability pointer, interrupt line 0 and interrupt pin 0. **Established**; none is a reset value. So as the PROM left it the onboard RAD
  requests no interrupt pin and shows no subsystem identity, second BAR or expansion ROM. Two word reads of BAR0 `0x30` through the Bridge window, several seconds apart (within about
  8 s by the HEART counter), both returned 0, **established**: at the PROM menu the counter holds zero and does not advance. That it stays stopped until a driver enables it is **inferred**;
  whether zero is its power-up value is **unknown**; a read before any firmware step is not possible from the PROM monitor.
- OpenBSD's `need_setup` path (`xbridge_device_setup`) reads config `0x04` of each present function and writes it
  back with I/O and memory enable cleared. It logs no value, so it adds no Status reading.
- The IRIX board-12 path splits the revision byte into board number 12 and chip revision 0 (`0xc0`); board 7
  (MediaIO) takes different timing, reset and control paths. Shared PCI identifiers do not establish shared
  behaviour. **Established**, IP30 `rad_dd.o`.


## Access and byte order

- The IP30 driver reads and writes the registers it uses (the counter at `0x30`
  and the enable stores at `0x40`, among others) with ordinary aligned 32-bit
  loads and stores, and does no byte swap of its own. **Established** from the
  IP30 `rad_dd.o` object.
- OpenBSD's Bridge code gives `10a9:0005` the native, non-swapping bus space tag,
  and its resource setup keeps the programmed-I/O swap bit the PROM left in
  place while it changes the DMA swap bits. **Established** as a public driver's
  choice (`sys/arch/sgi/xbow/xbridge.c` at the `references/code/openbsd` pin, `7011342f6a72`,
  lines 1138 to 1150 and 2445 to 2509). OpenBSD attaches no audio driver on the
  captured Octane, so the tag is a driver choice and not a read of the chip.
- The Bridge's rule for narrow and aligned accesses through a device window is in
  [bridge-family.md](../bridge/family.md). Whether the RAD itself maps each PCI
  byte to the same register byte is **unknown**.


- Write lanes through device 3's window are fixed by the Bridge, not the RAD. An aligned word at a BAR offset
  stays at that offset. With the slot's `Device(3)` bit 13 clear, big-endian SysAD bytes `12 34 56 78` reach PCI
  lanes 31:24 to 7:0 in order; with it set the lanes receive `78 56 34 12`. **Established** for writes (SGI,
  *Bridge ASIC Specification* Rev 4.0, Table 36 bit 13 and Appendix A Tables 67 and 75, printed pages 41 to 43, 133
  and 137); the read direction is **inferred** from the swapper's symmetry and public driver behaviour. The global
  I/O and memory swap bits do not govern device-window programmed I/O. No retained read shows whether the Octane
  PROM leaves device 3's bit 13 clear, so an unconditional device-endianness claim is **unknown**; it would be
  settled by reading `Device(3)` after the PROM and by writing a known word to a RAD register and reading it back
  through a known swap setting.
- Counter liveness. The IP30 driver reads the counter at `0x30` twice, 10 microseconds apart, subtracts and compares
  the 32-bit difference unsigned with 3; a smaller step raises its UST warning. **Established**: the
  counter must advance after enable by at least 3 per 10 microseconds. The driver converts ticks with a fixed
  divisor of 960 (`.text` `0x54dc` to `0x5518`, offset calculation `0x339c` to `0x33c0`), so a 960 ns tick is
  **inferred**, not read. MediaIO's 800 ns does not carry over to Octane; the IP27 driver has a conditional 800 or
  960 scale. Whether the counter runs before enable, stops on disable or resumes without clearing is **unknown**; the only read of it before any driver (see PCI reads above) found it at zero and still.
- The IP30 enable routine writes `0x0e` then `0x0a` to `0x40`, disable writes `0x02`, and the board-12 reset writes
  nothing (`.text` `0x3308` to `0x3398`; reached only through the object's function-pointer table at `.rel.data`
  `0x298`, `0x2a0`, `0x2a8`). **Established.** The order of the disable and enable calls at startup is
  **unknown** from this object alone; a trace of BAR0 `+0x40` write values with guest PCs would settle it.
- Published material checked and found silent on the tick period and on offsets `0x30` and `0x40`: *OCTANE Technical
  Report* (PDF pages 58 to 60 and 65 to 66: baseline audio generates the shared media timeline clock and RAD
  associates UST with media sample counts), *Hardware Developers Handbook* 2.0 (RAD appears only as an inventory
  example, revision 12.0), and *IRIX Based Field Diagnostics* 108-0163-003 (PDF pages 58 to 59: the MediaIO test
  covers the UST signal and names a possible midplane failure). No published tick or enable definition was found.


## Clock generator writes (IRIX 6.5.30 IP30 `rad_dd.o`)

- `0xa4` has three store sites. `rad_set_clockgen` (`.text` 0x4a58) stores the word it builds from its fraction
  arguments: remainder in bits 31:16, `-denominator & 0xffff` in bits 15:0. The board-mode 7 and 13 branches (0x4a0c,
  0x4a14) call `rad_vl_set_clockgen` and rejoin at 0x4a1c, before the word is built, so the store runs on every board
  mode that gets past the three early exits at 0x4934, 0x4950 and 0x498c. A `0xffff` word is remainder 0 over
  denominator 1, an integer divisor, not a fixed write. **Established** for the instructions.
- `rad_update_ksync` stores `0xa4` at 0x722c and 0x72e8. The 0x722c store is the common tail of several branches and
  writes whichever of these rate-table words the branch loaded: `0x011ffe89` (0x7214), `0x0054fd8f` (0x71f4),
  `0x00acfd8f` (0x73b4) and `0x0039ff83` (0x73f4). It runs when the shadow word or the `0xa0` word differs from the
  table pair (compares at 0x7220, 0x7270, 0x727c, 0x73c0, 0x73cc, 0x7404, 0x7418). The 0x72e8 store replays the word
  `rad_set_clockgen` left in its shadow. **Established** for the instructions. The four constants have the layout above
  (`0x011ffe89` is 0x11f over 0x177): **inferred**. The path 0x71fc, 0x7254, 0x725c, 0x73a8, 0x7428 reaches the same store with a word read from the stack (`lw a4,4(sp)` at 0x71fc) instead of a table constant.
- No store in the IP27, IP30, IP32 or IP35 objects uses displacement `0xac`. In `rad_set_clockgen` (IP30 0x49d0 to
  0x49f8) the `0xac` store takes its offset from the `.rodata` table `0xb4, 0xb0, 0xac, 0xa8`, indexed by the clock
  generator's id (field +520 of the generator object), and stores the master object's select value masked with 7. All
  four objects carry the same table. **Established** for the instructions.
- The test at 0x49c8 is not a board-mode test. It branches on whether the master argument (the second argument, saved
  at +512 of the generator object) is non-null. **Established.**
- Which ids occur depends on the board mode. `rad_create_clockgen` (0x268c) gives creation index 0 to 3 ids 0 to 3, but
  on mode 13 gives index 2 id 0 and index 3 id 1, and `rad_start_subsys` creates indexes 0 and 1 only when the mode is
  not 13. `rad_get_cg_id` (0x586c) returns at once on mode 13, and nothing in `rad_dd.o` calls it, so the ids stay 0 and 1. Generators 4 and 5 never reach the table: creation stores 0 to their +524 (0x2908, 0x291c), so `rad_set_clockgen` leaves at 0x4950. On other modes it picks an id
  from 0 to 3 for each generator. So on mode 13 the driver writes `0xb4` and `0xb0` but never `0xac` or `0xa8`; on
  the other modes all four can be written. **Established** for the code (IP30 build; the IP27 and IP35 objects have the
  same function shapes, compared by structure and not instruction by instruction). What any of these registers does
  on the PCI board is **unknown**.

### Register names and board 13 (answer for registers `0xa4` and `0xac`)

The IRIX 6.5.7 audio header names the clock block `0xa0` clock generator interrupt control, `0xa4` clock generator
remainder, `0xa8`, `0xac`, `0xb0` and `0xb4` the frequency synthesiser 3, 2, 1 and 0 master-select registers, and
`0xb8`, `0xbc` the two master PLL lock controls (established, header). The driver reads that way: `0xa4` carries the
fraction word and is written on the board-mode 13 (PCI digital audio board) and the analog-board paths alike, at the
same three store sites; `0xac` (synthesiser 2 select) is stored only for a generator with id 2, and board mode 13 never
creates one, so the PCI digital board's driver writes `0xb4` and `0xb0` and never `0xac` or `0xa8`. So the driver
treats `0xa4` as present on every board and `0xac` as used on the other board modes (established). Whether the
PCI board's silicon implements `0xac`, and whether the analog boards respond at `0xa4`, is **unknown**; a read of both
on each board type after reset settles it.

### A software write to a descriptor RAM entry while its channel runs

**Unknown: whether the entry accepts the write, ignores it or is not shared with the running engine; settled by
writing a live entry on a board and checking the ring.** Evidence: the IRIX drivers and the diagnostic read and write
the sixteen entries only with the channels idle, and the diagnostic puts the chip in a RAM-test mode (a bit of the
misc-control register at `0x70`) before it walks the RAM with test patterns and reads it back, so entries are plain
read/write storage while idle (established). The driver writes each channel's working registers
(`0x4c0` up) and the entry for the next lap with the same value, and no shipped code writes an entry of a running
channel, nor builds the analog-output link into a digital entry the question describes. A model that refuses the write,
accepts it or ignores it is making a choice, not copying hardware.

## Refill tick in the IRIX kdsp framework (IP27 `kdsp_di.o`)

The kdsp framework member `kdsp_di.o` of the 6.5.30 IP27 `kdsp.a` (SHA-256 `ebd554d7`, 160,516 bytes) runs the periodic service for the started stream devices. Offsets here are `.text` offsets in that object. A listing of it numbers the same code 0x34c8 higher.

- **Established for the instructions.** `kdsp_timercallback` (`.text` 0x0, 1192 bytes) calls each subsystem's entry at +0x1b0 (the load at 0x3c, the indirect call at 0x40), then, for each device, reads the byte at +0x274 (0x64) and calls the entry at +0x278 (load at 0x68, call at 0x6c). What the byte test selects is inferred.
- **Established for the instructions.** `kdsp_timercallback` loads device +0x22c (at `.text` 0x2d4) and stores it into header word 1 (at 0x2d8). **Inferred.** That header word is the write index; the instructions do not show the name. The branch that selects this store for output devices is inferred.
- **Inferred.** The fill is header word 1 minus word 0, plus device +0x220 when negative. For an output device the frames the tick may move are `device[+0x298] + (clock generator[+0x1d8] << device[+0x23c]) - fill`, shifted right by `device[+0x23c]`, and zero when negative. The input path storing word 0 and the meaning of the +0x274 byte are from the same listing reading. Single listing reading; the relocations that name the called routines were not read, so the link from the tick to the RAD's own update routine is also inferred.


### Refill lead, completion period and sample format (6.5.30 IP27 objects, MediaIO board mode 7)

Evidence for these items is the disassembly of `rad_dd.o` and `kdsp_di.o` plus reads of one running guest on an
emulator; the emulator reads show what IRIX did and what the driver code computes, not the silicon. Locators are
`.text` addresses of the objects.

- The periodic registration uses the constant `0x4e2` (1250; `0xc9b0` to `0xc9ec`) via `xthread_periodic_timeout`, wrapped
  by `kdsp_1ms` under the mixer's mutex (`0xc968` to `0xc9ac`). That the routine it drives is `kdsp_timercallback`
  (`0x34c8` to `0x3970`) is **inferred** (the callee pointers come from unresolved global-pointer slots), and so is
  1250 counting 800 ns Hub real-time ticks (a 1 ms tick): a trace of the Hub real-time comparator showed one CPU stepping
  its compare value in multiples of 1250.
- Each tick calls the subsystem servicer at `+0x1b0` (`0x3504` to `0x3514`; `rad_update_subsys`) and then each started
  device's `+0x278` entry (`0x3530`, `0x3534`; `rad_update_dev`). For an output device (`device[0x268]` bit 0 set, bit
  `0x400` clear) fill in words is header word 1 minus word 0, plus ring size `device[0x220]` when negative (`0x353c` to
  `0x355c`, `0x38a8`), and the move budget is `device[0x264] = (device[0x298] + (CG[0x1d8] << device[0x23c]) - fill) >> device[0x23c]`,
  or 0 when negative (`0x38b4` to `0x38dc`, `0x3934`). **Established.** On the observed run `device[0x298]` was `0x20`,
  `CG[0x1d8]` was `0x56` and `device[0x23c]` was 1, so the mixer keeps the write index `0x20 + (0x56 << 1) = 0xcc` words
  (102 stereo frames, about 2.3 ms at 44.1 kHz) ahead of the read index; four samples of write minus read all read `0xcb`.
  The frame budget is the minimum over connected devices (`mark_component`, `0x3970`; table seeded `0x8000`, `0x38e0` to
  `0x3910`) and `transfer_samps` (`0x3af4` to `0x4224`, called at `0x3670`) copies that many frames, advancing `device[0x22c]`
  (`0x3f2c`) with a padding path when the port runs short (`0x3ecc` to `0x3f18`); the tick stores `device[0x22c]` into ring header
  word 1 (`0x378c` to `0x37a0`, confirmed by a watchpoint moving the index from `0x272` to `0x330` with the read index at `0x265`).
  What the padding writes is **inferred** (the capture replayed stale ring content).
- If the read index moves more than the lead between two ticks, word 1 minus word 0 goes negative, the ring size is
  added and the budget becomes 0: the mixer moves nothing until the read index has run almost a whole ring, replaying old
  content meanwhile (arithmetic **established** from the code; that this slowed one run is **inferred**). Consequently the
  output pointer the mixer sees must advance by less than `0xcc` words between ticks. At 44.1 kHz stereo the channel
  consumes 88.2 words per millisecond. The status completion interval is 250 x 33 + 1 = 8251 (stored `subsystem[0x234] = 250`,
  `rad_dd.o` `0x50ac`); read as 33 MHz clocks that is about 250 us or 22 words of advance per completion (field value
  established, unit **inferred**). A fixed 5 ms completion period advances 441 words and breaks the refill. The hardware
  engine is **inferred** to run from a fixed clock on an absolute schedule rather than drifting: an emulator that re-armed
  at "now plus 5 ms" produced slots 5.0 to 57 ms apart (mean 7.9, median 6.2 ms over 126 intervals).
- Each status completion carries the output pointer as of that completion (`+0x38`, type 1, current DMA address low 32
  bits); every pointer read live lay inside the ring `[device[0x1d4], device[0x1e4])` = `[0x1530000, 0x1531000)`.
  That hardware samples the pointer at completion time is **inferred**.
- Analog output sample format: one frame is two 32-bit words (`device[0x23c]` read 1 live; `rad_update_dev` `0x6558` to
  `0x6568` and the mixer shift word counts right by it; **established** as the software count). Each word holds one
  channel as a 24-bit two's-complement value in bits 23:0, sign-extended through 31:24; a 16-bit source sample lands in bits
  23:8 and the low byte is often nonzero (finer mixer precision, **inferred**), for example `0x000dc000`, `0xffe19316`. This
  rests on words an emulator's output engine read through its Bridge model, so it assumes that model's byte order
  (**inferred**, strongly); a dump of ring memory after the audio ended held only zeros. The first word of a frame is left: a
  stereo AIFF with a 1 kHz left and 3 kHz right tone came back bit-exact for 176,400 frames with the left tone on the left
  host channel, so IRIX writes left into the first word and right into the second (**established** for the ring IRIX
  writes). That the hardware DAC plays the first word as left is **inferred**. The generator object's `+0x1a0` read
  `0x0000ac44_00000000`, 44100 in 32.32 fixed point (what `kdsp_get_clockgen_params` returns for parameter `0x1000000d`,
  `kdsp_di.o` `0x9b9c` to `0x9bbc`); how hardware produces 44.1 kHz from `0xa0`/`0xa4` for that generator is **unknown**.
  Whether position register A counts frames or words is **unknown** (the driver credits frames and reads register A bits
  31:18 into the stream counter `device[0x308]`, which suggests frames; **inferred**).

### Refill point, pointer and position use (IRIX 6.5.30 IP30)

Objects: `rad_dd.o` (SHA-256 `e5fa4e36`), `kdsp_di.o`, a member of `kdsp.a` (SHA-256 `4b9c93c2`), and the n32
`libaudio.so.1` (SHA-256 `41c4c1c0`). Object addresses are `.text` offsets; the library address is a virtual address.
The ring is the 4 KiB analog output ring: 1024 words, 512 stereo frames.

**The driver does not refill a lap behind.** It keeps the write index a short lead ahead of the status-slot pointer.

- **Established.** Each tick consumes every completed status slot and keeps only the newest (`rad_update_subsys`,
  `rad_dd.o` `0x2be8` to `0x2c84`, copy at `0x2f34` to `0x2f44`). `rad_update_dev` takes the pointer and position A from
  that copy, not from BAR0, and stores `(pointer - ring start) >> 2` as the read index (`0x3f1c` to `0x4000`). Position
  registers play no part in choosing where to write.
- **Established.** `kdsp_timercallback` (`kdsp_di.o` `0x74` to `0x90`, `0x3e0` to `0x414`) computes fill as write index
  minus read index, adding the ring size when negative, and moves `lead - fill` words, or nothing when that is negative.
  The lead is 32 words (`rad_create_device`, `rad_dd.o` `0x128c`) plus the clock generator's field `0x1d8` in frames. That
  field is the sample rate divided by 512, rounded down to even (`kdsp_mclk_update_cg`, `kdsp_di.o` `0x75c4` to `0x75e4`;
  96 if zero). At 44.1 kHz stereo the lead is 204 words, 102 frames, 2.31 ms; at 48 kHz it is 216 words, 108 frames,
  2.25 ms. A channel start seeds the write index with the field alone, 86 frames at 44.1 kHz (`rad_start_dma`,
  `rad_dd.o` `0x33e0` to `0x33f8`).
- **Established.** When the source port has too few frames, `transfer_samps` (`kdsp_di.o` `0x62c`) writes zeros to the
  rest of the move (`0xa90` to `0xa9c`), except under two connection flags that clip or skip instead. Which flags an
  ordinary playback connection has is **inferred** to be neither.
- **Established.** Neither routine tests for the pointer having passed the write index. The period is 12500, passed to
  `xthread_periodic_timeout` (`start_kdsp_timeout_thread`, `kdsp_di.o` `0x94e8` to `0x9510`); 1 ms in 80 ns Heart timer
  ticks is **inferred**.
- **Inferred** from that arithmetic: if the pointer seen at one tick has advanced by more than the fill left at the
  last, the fill wraps to nearly a whole ring and the mixer writes nothing until the pointer has almost come round. It
  then resumes at its old index, so about one ring of old samples plays, 512 frames, however small the overrun. Hardware
  whose tick ran that late would replay a lap too; the driver has no path that hides it.

**Status slot period and pointer.**

- **Inferred.** The period is 250 us: the driver programs 8251 (established, see the status DMA register), and its alert
  `RAD thread held off for more than 32 mS` fires on a ring of 128 slots. The clock that counts the field is **unknown**.
- **Inferred.** The slot's pointer is the DMA address the engine has reached: it is a PCI byte address in the ring. The
  driver adds no FIFO or converter allowance. Whether hardware reports the fetch address or the address of the frame at
  the converter is **unknown**. The mixer only appends at its own write index, so a fetch address ahead of the converter
  cannot make it overwrite or skip a lap. A converter address with the engine fetching much further ahead would leave
  that fetch reading unwritten frames.

**Position A and the UST latch.**

- **Established.** The driver returns the media count as its base plus position A's frame count, paired with the time
  extended from the latch (`rad_get_hw_mscust`, `rad_dd.o` `0x4bb0` to `0x4be0`). The port request copies the pair out
  unchanged (`kdspioctl`, `kdsp_di.o` `0x30c0` to `0x30f0`), and `alGetFrameTime` (`libaudio.so.1` `0xd008220`) passes
  both on. No converter delay is added on this path.
- **Inferred.** The count and ring position change within 500 us of the enable: `rad_start_dma` polls position B 50
  times, 10 us apart, before toggling the enable again (`rad_dd.o` `0x35a4` to `0x3600`).
- **Unknown:** whether the count moves per frame, per burst or per DMA fetch, and whether the latch marks the last frame
  fetched or the last frame sent to the converter. Searched: these three objects, the public Linux driver (it uses no
  position register) and the document library (no RAD register specification).

**Unknown:** how Smoke 5.0 schedules its writes. Its binaries were not read. The path above has the application filling a
port ring that the kernel mixer copies from (**inferred**), so it does not choose the hardware ring's refill point.

### Video reference and genlock through the RAD1 registers (6.5.30 IP27 `rad_dd.o`, MediaIO mode 7 and RADICAL)

- Genlock is not a separate PCI function; the object attaches only to `10a9:0005`. `rad_create_mclks` makes two master
  clocks of kdsp kind `0x20000016`, +`0x9d8` at 44100 Hz (`0x49f8` to `0x4a54`) and +`0xb98` at 48000 Hz (`0x4a70` to
  `0x4ac0`), on every board mode. Parameter `0x1000002a` is a boolean on them (`rad_video_sync_paraminfo_vals`
  `0x4b1c` to `0x4bc8`): modes 7 and 13 return values 1 and 0 and store `0xf` at result `+0x4c`, mode 12 returns 1 alone and stores 5.
  `rad_set_mclk_params` (`0x8740` to `0x8838`) writes `value != 0` into `+0x1bc` of both video clocks, copies it into bit 12 of the mux
  word `subsystem[0x7274]` on mode 7 or bit 8 on mode 13, and calls `rad_vl_write_MUX_SEL`; on mode 12 it refuses the parameter.
  `+0x1bc` starts 0 on modes 7 and 13 and 1 on mode 12 (`0x4ac8` to `0x4b18`). What the boolean selects on the daughtercard is **unknown**.
- When `rad_set_clockgen` makes a generator follow +`0x9d8` or +`0xb98` it calls `rad_vl_set_clockgen` (`0x70bc`), on mode 7
  `rad_vl_set_clockgen_MIO` (`0x933c` to `0x9538`), which writes a 0 to 3 field of `0x7274` (mask and shift from a `.rodata`
  table at `gp[-0x77f8] + 0x10` indexed by generator id `clockgen[0x208]`, not read), sends the mux word and calls `rad_update_ksync`
  (field positions **unknown**). A mode-7 path for the analog-output generator (+`0x6680`, only while `subsystem[0x7302]` is clear;
  bring-up sets it at `0x33ac`) clears bit 13 of the mux word, waits 250 us and sets it again (`0x7078` to `0x70e0`); bit 13's role is **unknown**.
- Mux word serial sequence (`rad_vl_write_MUX_SEL_MIO`, `0x9268` to `0x92e8`), **established**: MSB first, each of 16 bits writes
  `0x8c = bit | 2`, then `0x4c` from shadow `0x7248` with bit 27 clear, then again with bit 27 set; it latches with `0x88 = 2` then
  `0x88 = 3` (shadow `0x7268 = 3`) and restores `0x8c` from shadow `0x726c`. `0x4c` carries both the serial clock (bit 27) and
  the analog-input enable (bit 0), the shadow preserving bit 0. On mode 7 `rad_update_subsys` rewrites `0x8c = selector | 2` every 1024
  status passes, alternating the selector bit between 0 and 1 (`0x54b8` to `0x54f4`). On RADICAL the whole word goes to `0x7c` in one write.
- Sync detection: register `0x34` through status slot `+0x74`. On mode 7 every 1024 passes bit 10 goes to `subsystem[0x7305]` or `[0x7306]` depending
  on the selector written on the previous pass (`0x54b8` to `0x54cc`), so one status bit multiplexes two sources; on RADICAL bits 10, 13, 16
  and 19 go to `0x7305` to `0x7308` (`0x53c8` to `0x5410`). Nothing in the object acts on them; `rad_ioctl` command `0x270a` returns them.
  They are **inferred** to be per-input sync-present flags (they fit the two "Video Sync" BNCs and an EL4583 detect output behind the selector). Polarity is
  **unknown**; reading `0x34` on a real MediaIO board with a genlock card, with and without a reference, would settle it.
- Status-slot `+0x78` bits `0x100` and `0x80` are counted into `subsystem[0x2d0]` and `[0x2cc]`; every 1024 passes the elapsed `get_ust_nano` time
  divided by the sum gives nanoseconds per event (`0x535c` to `0x5380`), and `rad_update_ksync` (`0x9698` to `0x998c`) classifies it into
  16,393,442 to 16,949,152 ns (61 to 59 Hz) or 19,607,843 to 20,407,139 ns (51 to 49 Hz). Inside a band it writes fixed `0xa4`/`0xa0`
  pairs (shadows `0x72a0`/`0x7298`) and walks the six clock generators (spaced `0x228` from +`0x6458`), setting bit 8 of `0xa0` for each
  active one (field `+0x20c` nonzero) that follows a video clock (field `+0x220`) and rewriting when the bit changes; outside a band it clears the bit. The bands are the 50 and
  59.94 Hz field rates, so the two slot bits are **inferred**, strongly, to be video field events, perhaps one per parity. **Established** for the
  arithmetic and thresholds. The rate pairs observed on a traced `sfplay` run: `0xa4`/`0xa0` of `0xacfd8f`/`0x4001693`, `0x39ff83`/`0x8001892`,
  `0x54fd8f`/`0x400166b` and `0x11ffe89`/`0x8001866` (immediates at `0x98d4` to `0x98dc`, `0x9710` to `0x971c`, `0x9914` to `0x9934`, `0x9708` to `0x9728`,
  `0x9738` to `0x9740`, `0x96bc`); which band selected each pair was not traced path by path.
- Internal-clock output does not need those slot bits: on one run the status engine completed continuously, every slot read had `+0x78` = 0,
  `subsystem[0x72e8]`, `[0x2cc]` and `[0x2d0]` read 0, IRIX still wrote the analog-output enable and `sfplay` streamed and exited with status 0
  (**observed** on the emulator, internal clock, analog output). Whether a stream that selects a video clock waits on the measurement is untested.
- A genlock-absent system presents no field events and a constant `0x34`; a locked one presents one slot event per field, 16.68 ms at 59.94 Hz or 20 ms at 50 Hz
  (**inferred** from the code paths); retiming the audio to the reference needs more than accepting the `0xa0`/`0xa4` constants.
- Board population read from photographs of one MediaIO card (assembly `030-0880-003`, silkscreen REV E; a second card photographed as REV F; the baseio page has
  the RAD1 and audio-chip marks): the genlock daughtercard silkscreened `030-1101-001` carries an EL4583CS sync separator beside an LM339A, an MM74HC4053M analog mux
  and four BNC connectors in two labelled pairs, "Video Sync" and "Digital". **Established** (read from the images). That the mux word drives the MM74HC4053
  and that `0x34` bit 10 is the EL4583 no-signal output are **inferred**. The `rad_dd.o` driver itself names no external chip.
  The part number `030-0734-002` Rev.K is the BaseIO base board, which has its own IOC3 and no RAD1 marking.


### Receiver checks, master clocks and central control (6.5.30 IP27 `rad_dd.o`)

All **established** (instruction reads); name guesses are **inferred**.

- Status slot receiver state (slot `+0x78` = `subsystem[0x2c0]`, `+0x7c` = `[0x2c4]`, the slot copied to `subsystem + 0x248`): `+0x7c` bit 31
  slot complete (cleared by the driver, set by the engine); bit 19 AES3 receiver has no valid input and makes the rate 0 (`0x8064` to
  `0x80ec`); bits 26:24 AES3 sample-rate code looked up in an eight-entry table at `.data + 0x8e48` (code 0 means no rate); `+0x78` bit 6
  (`0x40`) ADAT input present (`0x62b4`, `0x62d8`, `0x631c`, `0x5cc0`). Plain `0x80000000` therefore already reads as no AES3 input,
  like `0x80080000`; a locked input needs a nonzero rate code.
- The AES3 receiver check runs on each normal status pass (not the ring-drained path at `0x551c`), debounced by a 500-pass counter
  (`subsystem[0x7300]`). On a rate change or loss it caches the rate (`[0x72f8]`), sets the AES master clock's byte `+0x1a8` to 1 and
  restarts the counter (`0x80d4` to `0x80e4`); when the counter reaches zero with the rate unchanged it stores the rate into `+0x198`, sets
  `+0x1a8` to 1 if the rate is 0 and to 0 otherwise, and calls `kdsp_update_mclk_users` (`0x80f8` to `0x8108`). So `+0x1a8` reads 0 once a nonzero rate
  has held for 500 passes; the ADAT check writes the same field of its clock with the other polarity. How the mixer reads it is **unknown**.
- ADAT receiver state machine (`rad_check_adat_rx` `0x6224` to `0x63a8`, state in `subsystem[0x7309]`, driven by slot bit `0x40`; called from the
  status servicer, `rad_update_dev` for types 4 and 7, and `rad_update_adat_mclk`): state 1 (no ADAT) on `0x40` sets the ADAT clock's `+0x1a8` byte to
  1, clears type 4's timestamp-valid flag and goes to state 0 (`0x62b4` to `0x62d4`); state 0 returns to state 1 with the byte 0 if `0x40` is gone
  (`0x6364` to `0x6378`), otherwise writes `0x80` with bits `0xc0` set, then with `0x40` left set, and goes to state 2 (`0x62e8` to `0x6314`);
  state 2 pulses bit `0x80` of `0x80` every 1024th pass (`0x6384` to `0x639c`) and on `0x40` vanishing clears bit `0x40` of `0x80` and returns to state 1
  (`0x6334` to `0x6360`; the absence check runs every pass, `0x6318` to `0x6334`). A 500-pass debounce gates `kdsp_update_mclk_users` for the ADAT
  clock (`0x6254` to `0x62a8`). `rad_start_dma` writes `0x80` with `~0xc0` only when starting type 4 or 7 with no ADAT present (`0x5ca4` to
  `0x5d04`). Bit `0x40` of `0x80` as ADAT receiver enable and bit `0x80` as resync pulse are **inferred**. `rad_update_adat_mclk` (`0x86bc`) starts
  and immediately stops type 4 when the status engine is not running, to bring it up (`0x86ec` to `0x8704`).
- Master clocks (`rad_create_mclks` `0x4824` to `0x4b1c`, six resources `0x1c0` apart, each clock generator tied to one by `rad_start_subsys`
  `0x3130` to `0x31b8`): +`0x2d8` kind `0x2000000a` 44100 Hz; +`0x498` kind `0x2000000a` 48000 Hz, tied to generators of types 0, 1, 3, 5; +`0x658` kind
  `0x2000000c` 48000 Hz, type 4 (ADAT input; flag byte +`0x800`, rate +`0x7f0`); +`0x818` kind `0x2000000b` 48000 Hz, type 2 (AES3 input; flag byte
  +`0x9c0`, rate +`0x9b0`); +`0x9d8` and +`0xb98` kind `0x20000016` 44100 and 48000 Hz, the video reference. Reading the first two as the internal 44.1 and 48 kHz clocks
  and the next two as the clocks recovered from ADAT and AES3 is **inferred**.
- Central control: `rad_set_clockgen` (`0x6e38` to `0x70ec`) writes `0xa4` (shadow `subsystem[0x7288]`, `0x6f94`) and `0xa0` (shadow `[0x7278]`, `0x7004`) and clears bit
  `id + 8` of `0x80` (`0x7008` to `0x7028`). `rad_start_clockgen` (`0x7120` to `0x7154`) only updates the `[0x7240]` shadow of `0x80`. A 64-bit store at displacement `0xa0` in the 6.5-base object (`0x4138`, of `0xffffffc400000000`) is, like the other `sd` stores at that
  displacement (see the access-width correction below), into a driver structure and not the register; only 32-bit stores reach `0xa0` in any object read, and the width
  at which hardware accepts it is **unknown**. `0x80` is written from the `[0x7240]` shadow and holds no DMA enable; it carries ADAT
  receiver and clock-generator control bits; its other bits are undecoded.


### Attach path and analog-input and subcode writes seen from IRIX (IP27, IP30 6.5.30)

- `rad_init` (IP27 `0x76a4` to `0x76d4`) sets vendor `10a9`, device 5, driver class 5 before `pciio_driver_register` and otherwise only calls
  `kdsp_idbg_rad_addfuncs`. `rad_attach` (`0x7568` to `0x75ec`) makes two `pciio_piotrans_addr` calls, sets the PCI priority and calls
  `rad_create_subsys` once; it registers no error handler itself (`rad_create_subsys` does, below). `rad_create_subsys` (`0x248c` to `0x2668`) makes only external calls (`pciio_config_get`,
  `kmem_zalloc`, `kdsp_init_resource`, `pciio_error_register` at `0x2564`, `pcibr_rrb_alloc`, `hwgraph_char_device_add`, `device_info_set`,
  `device_inventory_add`) and ends at `kdsp_add_subsys` (`0x2644`), so the error handler, hardware-graph node and inventory record are built at attach.
  `rad_init_subsys` and `rad_create_ifs` are not in this chain (they run from the deferred subsystem start). **Established.**
- The window requests map PCI space 8 (BAR0, offset 0, `0x2000` bytes, base pointer at struct offset `0x228`) and space 7 (configuration space, `0x20` bytes);
  the Bridge driver maps spaces 8 to 13 to BARs 0 to 5 and space 7 to config space. On an emulator, a BAR0 of `0x20` bytes made the space-8 translation run past
  the BAR, return the error sentinel and fault on the first register write, panicking IRIX; a BAR0 of `0x2000` bytes booted to userspace with RAD1 in hinv. The
  size is a lower bound from the driver, not a measured BAR size. The IP30 PROM reaches the register file with 32-bit accesses including offset `0x1700`.
  **Established** (the emulator A/B shows the driver's behaviour, not the chip's).
- The board mode is the PCI revision byte's high nibble (`(rev >> 4) & 0xf`, struct offset `0x21a`) and the sub-revision the low nibble (`rev & 0xf`, `0x218`), so a
  BaseIO-G reporting hinv "RAD revision 7.0" is revision byte `0x70` (board mode 7, MediaIO, `0x70` **inferred**; the public hinv is
  `archive.irixnet.org/sgistuff/collection/systems/2200.html`). The class code and subsystem id of the MediaIO device are not established.
- IRIX starts the analog input (type 0) when a client records and the AES3-input subcode channel (type 6) when a client asks for AES3 channel
  status. Values logged on an emulator running the IP30 6.5.30 driver: type 0 set A `0x4d0` (stored), `0x510` = `0x81000000`, `0x4d4` = `0xfffff000`, set B
  `0x400` = `0x20ab6000`, `0x404` = `0x81000000`, `0x408` = `0xfffff000`, enable `0x4c` = `0x03000001`; type 6 set A `0x4e0`, `0x518` = `0x81000000`,
  `0x4e4` = `0xfffff030`, set B `0x448` = `0x20ad6000`, `0x44c` = `0x81000000`, `0x450` = `0xfffff030`, enable `0x48` = `0x14`. The control words decode as tag 0
  or 6 with a 4 KiB ring; `0x03000000` is the board-12 analog-input word with bit 0 added, and bit 2 of `0x48` is the input-subcode enable.
  **Established** (what the driver wrote; not a hardware measurement).
- In the linked IP30 6.5.30 kernel (`/unix` SHA-256 `3ac07f94bd514476851f2e0ca4f08ec5c862a3cb5302e7b7cc9fdd1133ec3507`; linked addresses, not object offsets) `rad_update_dev`
  takes each channel's pointer from the last status snapshot, replaces a pointer at or past the ring end with the ring start (`0x8154` to `0x8164`) and does not correct one
  below the start; input paths (`0x8288` to `0x82c8`, `0x834c` to `0x8358`) store `(pointer - ring start) >> 2`, a 32-bit unsigned difference, as the write
  index, so a zero pointer gives an index far outside the ring. For type 6 (`0x826c` to `0x8284`) an advance under `0x100` bytes is no new record; a full
  record is unpacked and passed to `kdsp_update_default_subcode` for three streams (`0x84dc` to `0x855c`), and each record advances a 64-bit per-stream frame count
  by `0xc0` = 192 (`0x8550` to `0x855c`; type 7 at `0x8430` to `0x843c`), consistent with one record per 192-frame AES3 block (**inferred**). A waiting `audiostate`
  sleeps in `psema` on its subcode object's `+0x48` and the mixer tick posts it for each waiter whose `+0x58` word is set; that a full record is what sets it is **inferred**.
  With no AES3 source the receiver reports no valid input. The published audio library header names the resulting rate value ("the AES receiver was unable to lock to the input clock, probably implying that there is no input signal", `AL_RATE_NO_DIGITAL_INPUT`, -9; the `ALgetparams` manual page says "digital input signal not valid"), and the driver side matches it: slot bit 19 set, rate code 0, rate 0 and the AES master clock's byte set to 1 after the 500-pass debounce (see the receiver checks above). Established for the driver and the library; the chip's own lock indication is inferred to be what drives bit 19.
  Only silicon settles whether a physical RAD produces subcode records with no AES3 source, and what the type 2 channel's samples hold. Best reading (inferred): none, because a record is one 192-frame channel-status block and an unlocked receiver has no block framing; the samples of an unlocked input are unknown. Unknown: the analog input's frame layout and what a silent input reads as (a recording with the input shorted), and the meaning of
  `0xa0` bit 25 (a capture of the startup words with it cleared).




## DMA request

- The IP30 driver's memory-to-PCI helper (`Mem_to_PCI_DMA`, `.text` `0x4fb0` to
  `0x4ff4`, which is file offsets `0x7268` to `0x72ac`) converts a kernel address to a physical address, asks the
  PCI I/O layer for a DMA translation with flags `0x50` (`pciio_dmatrans_addr`), and
  returns the result. **Established** from the IP30 `rad_dd.o` object. The helper does not
  itself write the descriptor. That its callers store the returned address in the
  descriptor's low and high words is **inferred**, not re-read here. The Bridge decides the translation that actually applies (direct,
  ATE-translated or 64-bit), as [bridge-family.md](../bridge/family.md) describes.


## Status DMA, analog output and completion (IRIX 6.5.30 IP30 `rad_dd.o`, board 12)

Addresses are relocatable-object `.text` addresses, not linked kernel addresses. All of this is **established** unless marked.

- One-shot status (`rad_one_shot_status`, `0x6f14` to `0x6ff8`): clears slot `+0x7c` bit 31, programs the PCI
  address (`0x500` low, `0x528` high) and limit (`0x504` = `0xfffffffc`), writes `0x40001` to `0x5c`, then polls the
  slot's completion word in memory with 5 microsecond delays, at most 100 times. Success is a real memory transfer.
- Continuous status (`rad_start_status_dma`, `0x5300` to `0x548c`): clears 128 slots of `0x80` bytes, does the
  initial one shot, then writes the same address and limit (`0x78 - count * 0x80`) to `0x4b4`, `0x4b8` and `0x4bc`, which the register
  file reads as descriptor entry 15 (**inferred**; how that entry relates to `0x500`, `0x528`, `0x504` is **unknown**), and starts with
  `(((interval * 33 + 1) & 0x7fff) << 2) + 0x40003`. Interval 250 (stored at `0x4e20` to `0x4e28`) gives `0x480ef`
  with field 8251; reading 8251 as 33 MHz clocks, about 250 microseconds, is **inferred**. `0x1fffc` to `0x5c` stops
  it. Individual bits of `0x5c` are undecoded.
- Consumer (`rad_update_subsys`, `0x4e44` to `0x5300`): polls slot `+0x7c` bit 31, clears it on consuming a
  completion and copies the slot into its snapshot. It needs fresh snapshots throughout playback. Slot
  `+0x44` to `+0x74` mirrors BAR0 `0x04` to `0x34`; slot `+0x6c` supplies analog-output position A and `+0x70` the UST.
  IRIX logs `RAD thread held off` when one reader pass finds 127 consecutive completed slots, about 32 ms
  (127 x 250 us = 31.75 ms; **inferred** from the two numbers above). A real Octane whose CPU stalled for more than
  that while the chip kept clocking would log the same alert (**inferred**; no hardware capture).
- The same alert in the IRIX 6.5.13f IP30 kernel image (SHA-256 `4bea3b9fd0da5acc38e908079dc1d247c19f1fea84427a8db1aa6f90ddc0d59b`): a branch at
  `0xa8000000200df20c` leads to the call that logs it, at `0xa8000000200df5a8`, followed by a stop and restart of the status DMA; the branch compares the slots the pass
  consumed with one less than the ring size (127 of 128). The reader runs from a periodic kernel thread, not a RAD interrupt: the routine that starts the
  thread passes an interval of 12500 at `0xa80000002033d4c8`, unit not checked. **Inferred**: read from a disassembly cited by the QEMU manual page `rad1-audio`; not re-read here.
- The IRIX 6.5.13f IP30 kernel that links the Octane audio driver in (a different image from the one above; SHA-256 `417db52e4ec94249dff6fd023cc35f8324753ba6b8d9fdc34cfc385bfc820e56`)
  has an audio mixer that takes each output's status-slot pointer as the hardware's place in the ring. Its zero-fill loop over the 16 KiB ADAT buffer is at
  `0xa800000020334dcc` to `0xa800000020334e9c`; a zero pointer puts its index far outside the ring, as for the 6.5.30 input paths above. **Inferred**; same source and caveat.
- Analog output registers: set A `0x4f8` (address low), `0x524` (high), `0x4fc` (length and control); set B `0x40c`,
  `0x410`, `0x414`; enable `0x58` bit 0 (idle shadow `0x20000000`, enabled `0x20000001`); position A at `0x2c`
  bits 31:18 (a 14-bit count, bits 17:0 take part in timestamp reconstruction); position B at `0x18` bits 17:4
  (bits 31:18 of `0x18` belong to analog input and must not move because output runs); status slot `+0x38` holds the
  current output PCI byte pointer (low 32 bits). The constructor is `0x3890` to `0x38d4`; its type-1 jump-table entry is
  `.rodata + 0x240` (relocated to `.text + 0x15d8`) and its position row is `.data + 0x18`, 24-byte stride, via
  `.srdata + 0x10`. These table reads separate output B's shift 4 from analog input's shift 18.
- `rad_start_dma` (`0x55ec` to `0x5aa8`) writes both descriptor sets identically; length and control is
  `((type_tag & 0xf) << 3) + ((-length_units) << 7)` in 32 bits, one unit being 128 bytes, so tag 1 with a 4096-byte
  ring gives `0xfffff008`. Descriptor writes precede the committing enable (`0x58dc` to `0x591c`); the routine then
  polls position B with 10 microsecond delays up to 50 times. Register `0x80` does not start this channel.
  `rad_update_dev` (`0x611c` to `0x665c`) takes pointer and positions from the last status snapshot, wraps the pointer
  and updates the ring header's read index in 32-bit words. Continuous circular progress is expected; autonomous
  reload at wrap is **inferred**. Unequal descriptor sets, their alternation and reprogramming while running are
  **unknown**. `rad_stop_dma` (`0x5c6c` to `0x5e90`) clears enable bit 0, reads the control back and asks for a Bridge
  read-response-buffer flush.
- Board-12 initialisation: `0x4c` gets `0x03000000` (`0x3184` to `0x318c`, store at `0x2c00`), `0x90` gets 2
  (`0x31b0` to `0x31c0`) and `0x8c` gets 2 (`0x3190` to `0x319c`). The IP27 reading has board 12 skip the `0x8c` write
  on that platform, so the release and platform matter. These are initialisation writes, not reset values.
- DMA addressing: `Mem_to_PCI_DMA` (`0x7268` to `0x72ac`) obtains the buffer's physical address and calls the PCI
  DMA translation helper with flags `0x50`; the result goes into the descriptor halves. Translation (direct, ATE or
  64-bit) is the Bridge's, as in [the Bridge family page](../bridge/family.md).
- Interrupts: the IP30 object has 81 ordinary undefined entries and nine small-data undefined entries (both sets
  read) and none is a normal interrupt-registration call. Only the PCI error callback and priority and Bridge buffer
  operations appear. The transfer and status paths poll registers or memory. This supports no data or status
  completion interrupt (**established**); it does not show that the silicon has no interrupt capability.
  RAD at device 3 does not alter IOC3 super-I/O input 4 or Ethernet input 2 on IP30 (**inferred**).
- Controlled stalls on an emulator, which are measurements of a model, not of the chip: the alert appears between
  25 and 35 ms of vCPU stall, consistent with the 31.75 ms figure. They are not hardware evidence.


## Startup stores and clock words on IP30 board 12 (IRIX 6.5.30 `rad_dd.o`)

Locators are `.text` addresses of the object (file offsets within `.text`, section address zero). All aligned
32-bit stores unless noted, **established**. The driver keeps control copies in memory and writes the
result, so these show intent, not hardware readback or writable bits.

- Startup range `0x2b08` to `0x3308`. `0x80` is written `0xffffffff`, then its copy is masked to `0xffe3cffe`,
  `0xffe3c0fe`, `0xffe24070` and `0xffe20000` (`0x2b60` to `0x2d70`); clock programming sets and clears a selected
  bit from bit 8 (`0x6c60` to `0x6da4`). `0x74` gets `0x08000010` (`0x2bd0`), `0x78` gets `0x00fac688` (`0x2be0`), `0x48`
  gets `0x10` (`0x2c20`), `0x54` gets `0x40000000` (`0x2c44`; the subcode writer changes its bits 2 and 3 at `0x8330`
  to `0x83a8`), `0x44` gets `0xa0000008` (`0x2c58`), `0x50` gets `0x60000000` (`0x2c78`), `0x70` gets `0x1500`
  (`0x2ca8`; bit 6 is added after subcode initialisation at `0x44ec`, bit 8 cleared at `0x3148` and set on halt at
  `0x71f8`; bit 8 as mute is **inferred**), `0x7c` gets `0xd6d6d6d6` (`0x2db0`; parameter handling packs four
  independently selected gain bytes into it at `0x8d98` to `0x8e38`; gain meaning is **inferred**), `0x88` gets 3
  (`0x32b8`) with halt writing 2 then 0 (`0x721c`, `0x722c`), `0xa0` gets `0x02000001` (`0x2cf0`), and `0xb8` and `0xbc` get
  `0x9fffffff` (`0x2cb8`, `0x2cc0`). Field meanings of `0x74`, `0x78`, `0x88`, `0x8c`, `0x90`, `0xb8` and `0xbc` are **unknown**.
  Parameter handling also writes 3 to `0x90` (`0x8e48` to `0x8e60`).
- The per-device start routine (`0x3914` to `0x39a4`) clears bit 0 for ordinary channels and bit 2 for types 6
  and 7 before writing their interface controls.
- Descriptor low-address words each device's constructor stores at `0x361c`, with the high-address and
  control words that pair with them: analog input `0x4d0` (`0x510`/`0x4d4`), AES3 input `0x4c8` (`0x50c`/`0x4cc`),
  AES3 output `0x4f0` (`0x520`/`0x4f4`), ADAT input `0x4c0` (`0x508`/`0x4c4`), ADAT output `0x4e8` (`0x51c`/`0x4ec`), AES3-input
  subcode `0x4e0` (`0x518`/`0x4e4`), ADAT-input subcode `0x4d8` (`0x514`/`0x4dc`); analog output is `0x4f8`. The
  constructors for types 0 to 5 are at `0x2dc0` to `0x2fd0` and for types 6 and 7 at `0x408c` to `0x4124`; this
  construction path does not write the high or control words.
- Digital input control words. The control-word rule above gives `0xfffff010` for the AES3 input (tag 2, 4096 bytes, 32 units) and `0xffffc020` for the ADAT input
  (tag 4, 16384 bytes, 128 units). The IRIX 6.5.23f Octane2 kernel (SHA-256 `20886b9814cbe39e93b0bc7db4203f07f0dcbc94fcff68efbac11f0906c25b03`) is reported by the
  QEMU manual page `rad1-audio` to program these two words, each with address high word `0x81000000`. **Inferred**: the arithmetic is established from the formula, the
  6.5.23f use is that page's reading, not re-read here.
- Clock-select stores: the offset comes from the `.rodata + 0x00` table `0xb4, 0xb0, 0xac, 0xa8` (relocation at
  `.srdata + 0x08`, indexed load and store `0x6c88` to `0x6cb0`), values limited by software to the low three bits.
  Board 12 builds generators 0 to 3 with table indices 0 to 3 (`0x4b64` to `0x4bbc`); its cases 4 and 5 disable
  programming (`0x4bc0` to `0x4be0`). The 64-bit store at `0x3c9c` is into a software structure, not the BAR, so it
  is no evidence of a 64-bit access at `0xa0`.
- The board-7 serial-load helper (`0x9004` to `0x9084`) uses `0x4c`, `0x8c` and a 2, 3 pair at `0x88`; its dispatcher
  (`0x9090` to `0x90d8`) calls it only for board 7. The shared offsets therefore say nothing about serial-load latch
  behaviour on board 12.
- Clock words IRIX 6.5.30 writes while playing, for generator 1 (each with 1 written to `0xb0`), as `0xa0`/`0xa4`:
  44100 Hz `0x20000603`/`0x0034ff6d`; 22050 `0x20000207`/`0x0068ff6d`; 11025 `0x20000610`/`0x003dff6d`; 8000
  `0x20000617`/`0x0000ffff`; 16000 `0x2000060b`/`0x0000ffff`; 32000 `0x20000605`/`0x0000ffff`; 48000
  `0x20000603`/`0x0000ffff`. All seven decode to the intended rate exactly with the layout in the clock section.
  **Established**, taken from a guest run on an emulator's RAD1 model with the `0xa0` writes logged (the
  words are the driver's; the raw log was not kept). IRIX also writes `0x0200000N` to `0xa0` with no select bit; it loads
  no generator (**inferred**), and bit 25 and flag bits 10:9 of `0xa0` have **unknown** meaning. The drivers use eight divisor bits,
  7:0 ([`clockgen_load`](registers.md#register-clockgen_load)); whether bit 8 belongs to the divisor is **unknown**. Linux brackets each generator
  load with `0x80` = `0xffe20000 | (0x100 << n)` before and `0xffe20000` after, and IRIX does the same
  (**established**); what the bracket does in hardware is **unknown**. The rate before any generator is
  loaded, and what generator 3 clocks, are **unknown**; Linux uses generator 0 for analog input, 1 for analog output and
  2 for AES3 output.
- Output subcode metadata (writers at `0x826c` to `0x83d8` and `0x83d8` to `0x8454`): 64-bit aligned stores. The
  first performs 16 stores at base `0x1100` or `0x1180` (callers `0x6a80`, `0x6b60`, `0x6b70`, `0x6b8c`), plus two
  more doublewords at `0x1200`/`0x1208` or `0x1210`/`0x1218` on conditional paths, and clears `0x1060` with a 64-bit
  store. The second performs 15 stores at `0x1000` or `0x1080` (callers `0x6ae8`, `0x6b14`, `0x6b24`, `0x6b40`) and
  clears `0x10e0` for the first base or `0x1060` for the second, so a write can overwrite a word of the other buffer
  (no hardware effect is claimed). Layout: two ADAT-output buffers `0x1000`-`0x1077` and `0x1080`-`0x10f7`
  (15 doublewords each), two AES3-output buffers `0x1100`-`0x117f` and `0x1180`-`0x11ff` (16 each), and two extra
  AES3 doublewords per buffer at `0x1200`-`0x120f` and `0x1210`-`0x121f`. Holes at `0x1078`-`0x107f` and
  `0x10f8`-`0x10ff`, and bytes beyond `0x121f`, are not used by the driver. The physical subcode packing and narrow-access behaviour are **unknown**.
- Bridge splitting of doubleword stores to the RAD window: `Device(3)` bit 22 set gives one eight-byte cycle,
  clear gives two four-byte cycles with the lower address first; bit 13 swaps programmed accesses independently of the DMA
  swap bits 19 and 20 (*Bridge ASIC Specification* 4.0, Table 36, printed pages 41 to 43; Appendix A Tables 68 and 76,
  printed pages 134 and 138). **Established** for the Bridge. IRIX leaves both bits clear on this slot, so its doubleword
  subcode stores arrive as two word cycles, high half at `+0`. The low word of the Bridge widget control read via
  `0x1f000218` on one emulated Octane2 was `0xffffffff12219006` with bits 22 and 13 clear; that was a model run
  (the eight-byte read touched the reserved upper half and faulted), so it is not silicon evidence.



## PCI Digital Audio Board (revision `0xd0`, board 13)

This is the add-in card the Tezro, Origin 350, Onyx 350, Onyx4 and O2 captures
report as `RAD revision 13.0`. It is a digital card: ADAT and AES3 in and out.
The register file covers the chip; the rows below are what differs for this card
or what the card's documents add.

### Identity and configuration

| Item | Value | Grade |
|---|---|---|
| PCI vendor and device | `10a9:0005` | **established** (driver registration, same as the other boards) |
| Revision byte | `0xd0`: board 13, chip revision 0 | **inferred** from the `13.0` hinv line; no capture shows the raw byte |
| hinv line | `Iris Audio Processor: version RAD revision 13.0, number 1` | **established** (captures) |
| Number with several cards | `number 2` and so on, by attach order; the audio panel names them `RAD 1`, `RAD 2` (board guide, pp. 11 and 14) | **inferred** |
| Driver class and type | inventory class 10, type 5 | **established** |
| Part numbers that report 13 | not recorded. The board guide covers 030-0950-001, 030-0950-002, 030-1649-001 and 030-1441-001 (Table 1-2, p. 8); no capture names its part | **unknown** |
| Part 030-1441-001 (Visual Workstation DA1100) | the board guide's Table 1-2 lists it as designed for the Visual Workstation 320 and 540 and usable on every IRIX platform; a photograph of a DA1100 shows that assembly number and a RAD1 (LSI L2A0470 "RAD1 REV B", date code 9843) at U18. Whether it reports board 13 is not shown. See [the DA1100 section below](#the-da1100-as-a-pci-card-on-the-visual-workstations-host) and [option cards](../../software/visws/option-cards.md#da1100-identity) | **established** (guide) for the assembly; **inferred** (legible marking in one photograph) for the chip, **unknown** for the board number |
| Class code | not recorded for the card. Do not carry the Octane's zero over as the card's value | **unknown** |
| Subsystem vendor and device | not recorded; `hinv` prints vendor and device only | **unknown** |
| Config Status half (bits 31:16) | not read on any board-13 card. The board-12 value `0x0480` is not this card's | **unknown** |
| BAR0 | 32-bit memory, at least `0x2000` bytes mapped by the driver (`BAR0_SIZE`); no other BAR, expansion ROM or capability is known | **inferred** size, **unknown** other BARs |
| Interrupt pin | not recorded | **unknown** |
| PCI priority and read-response buffers | priority 1 and two read-response buffers requested (board 12: priority 2 and three buffers) | **established** (driver) |

### Startup writes that differ from board 12

The register file lists every start value with its board. The writes that differ
for board 13 are:

- `0x4c` starts at `0x05000000` (board 12: `0x03000000`).
- `0x54` starts at `0` (board 12: `0x40000000`).
- `0x50` starts at `0x20000000` (board 12: `0x60000000`); the IP30, IP27 and
  IP35 objects agree (see Not settled).
- `0x84`, `0x88`, `0x8c` and `0x90` are written `0` at start. Board 12 writes
  `0x8c` = 2, `0x90` = 2 and `0x88` = 3 at the end of start, and does not write
  `0x84`.
- No `0x40` write follows enable on board 13 in the IP27, IP30 and IP35 objects;
  board 13 writes `0x40` only in its reset routine (see Not settled and the UST section).

**Established** from the driver objects. Almost none of these registers are read
back by the driver, so their readback behaviour is **unknown**.

### Analog and digital I/O

| Question | Answer | Grade |
|---|---|---|
| Connectors on the card | ADAT optical in and out; a DB15 breakout with AES-3id coaxial in and out and two video reference BNC loops; a feature connector that only Origin 200 servers use. No analog connector appears in the drawing, the specification table or the pinout table | **established** (board guide, pp. 2, 18, 19) |
| Analog interfaces on board 13 | the driver creates no analog input or analog output interface on board mode 13. The board-13 branch skips both, in the IP27 object and in the IP35 interface-creation routine | **established**. In the IP35 `rad_dd.o` (6.5.30, SHA-256 `e19248075cd2bb245f722f6b10792db5629f199eb71b7276eae87ecaec5438fc`) `rad_create_ifs` branches over the analog input and output resources when the board number is 13 (`.text` `0x18a8`) and again over their mapping (`0x1ccc`). It tests only board numbers 7, 12 and 13 and creates the analog resources for 7 and 12, so no other board number has a special path that could add analog. |
| Analog channel registers on the die | types 0 and 1 have register blocks in the file. The ASIC is shared with the analog boards, so the registers are present on the die; the card has no analog circuit to drive | **inferred** |
| Digital-only card | consistent with the connectors and with the missing analog interfaces. The board guide cannot tie this to board 13 directly: its own hinv example (p. 11) reads 12.0 | **inferred** |
| Video reference and genlock | two BNC loops on the card; the driver measures video-field events through status slot bits | **established** (guide) for the loops; **established** (driver) for the field events |

### Status DMA and descriptors

The status ring and the descriptor rules are the same on every board. Two
board-13 points the driver shows:

- After a one-shot start, the driver polls the completion word up to 100 times
  with 5 microsecond delays (`STATUS_ONESHOT_POLLS`, `STATUS_ONESHOT_POLL_US`).
  **Established**.
- The driver reads the other words of a status slot after it sees bit 31 of
  `+0x7c`, so the slot must be complete before that bit is visible. **Inferred**
  from the read order.
- Each status slot carries the current byte pointer of each channel at a fixed
  offset (`status_pointer_slot`: ADAT input `+0x00`, AES3 input `+0x08`, analog
  input `+0x10`, ADAT input subcode `+0x18`, AES3 input subcode `+0x20`, ADAT
  output `+0x28`, AES3 output `+0x30`, analog output `+0x38`). **Established**.
- The driver never stores a 64-bit field in DMA memory. A descriptor address is
  two 32-bit register writes. **Established** for the code the driver reaches.

### UST on board 13

- At load the driver does one 64-bit read of the Bedrock real-time clock control
  register (`0x604200` in the local block). It keeps a flag that is set when
  `(value & 0xf000) == 0x4000` (`UST_BEDROCK_FLAG_MASK`, `UST_BEDROCK_FLAG_VALUE`).
  **Established**. Bit 14 is undefined in the local block
  ([the Bedrock local block page](../bedrock_lb/README.md)).
- The board-13 reset routine raises the interrupt level, then writes `0x40` with
  `6` and then `2` when the flag is set or the brick type is 55, 56, 57, 69 or 81.
  Otherwise it writes `4` and then `0`. It then stores a software UST offset.
  **Established**. The board-12 reset routine returns without a write.
- The tick period is set only in that reset routine. It is either 960 ns
  (`UST_TICK_NS_FIXED`) or `((register >> 4) & 0x3ff) * 10 + 10` from the Bedrock
  register; a field of 79 gives 800 ns. **Established** for both values. The
  condition is the one that picks the `6`/`2` writes: the flag set or the brick type 55, 56, 57, 69 or 81 gives
  960 ns, and any other type reads the Bedrock register and gives the computed tick (IP35 `rad_reset_ust`,
  `0x1148` to `0x1250`, read; established). What a Fuel or Tezro holds at `0x604200` stays
  **unknown**.
- The position read path depends on the same flag and brick type. If the flag is
  set or the brick type is 55, 56, 69 or 81, the driver reads the 32-bit position
  register directly at `BAR0 + index*4 - 0x40`. Otherwise it uses the status-slot
  copy. **Established**. Which path a Fuel or Tezro takes is **unknown**.
- The driver derives a node and widget number from the BAR0 PIO address and calls
  an I/O-brick type lookup. What a Fuel or Tezro returns from that lookup, and what
  they hold at `0x604200`, is **unknown**.


- IP35 `rad_dd.o` (IRIX 6.5.30, SHA-256 `e19248075cd2bb245f722f6b10792db5629f199eb71b7276eae87ecaec5438fc`, `.text`
  addresses of the relocatable object; compared with the IP30 and IP27 objects by routine, and the linked kernel image
  `412a1aae553a348376bc30cacbaf65044de1745d30222f02ec5f88297dcb1dfa` confirms the routines are linked in): the
  board-12 path matches IP30 in offsets, widths, values and order for the PCI identity (registers `10a9:0005`, class 5,
  no interrupt registration; `rad_init` `0x5110` to `0x5158`), BAR mapping (config `0x20` bytes, BAR0 `0x2000` bytes;
  `0x4fd4`, `0x4ff4`), revision split (config `0x08`; `0x5008` to `0x501c`), priority 2 for board 12 and 1 otherwise
  (`0x502c`, `0x5040`), the same 30 startup BAR0 stores (`rad_start_subsys` `0x958` to `0x109c`), status DMA (`0x4ed0`,
  `0x31b0`), output start and stop (`0x34e0`, `0x3b60`), the DMA-address call with flags `0x50` (`0x5238`, `0x5264`),
  UST enable `0x0e` then `0x0a` and disable `0x02` for boards other than 7 and 13 (`0x10ec`, `0x1120`), the liveness check
  (`0x1254`: reads at `0x1274`, `0x127c`) and the board-12 reset that returns without a write (`0x1148`, exit `0x1168`).
  **Established**. Whether an XBridge handles 64-bit address halves, direct versus translated DMA and lane order as
  the Octane Bridge does is **unknown** from this object; the driver sets no swap bit or DMA width.
- Differences in the IP35 object: it asks the system controller which I/O brick it sits in (`rad_create_subsys` `0xa0` to `0xe8`,
  result stored at structure offset `0x7320`, which later selects UST handling variants); it divides by a tick-period
  variable in the small-data area instead of fixed 960 (stored only by `rad_reset_ust`, `0x1188`, `0x1250`, from `0x1228`
  to `0x1250`); for boards 7 and 13 `rad_reset_ust` writes `0x40` with 6 then 2, or 4 then 0, and stores a software UST
  offset (`0x11d8`); `rad_set_ust_offset` keeps only the liveness check, where IP30 stored `time / 960` at structure offset
  `0x72a8`; the BAR0 position-read path is at `0x4160` to `0x41fc` (index and `lw` at `0x4178` to `0x4198`, `0x418c`); the subcode
  writers match IP27 and omit IP30's zero stores at `0x1060` and `0x10e0` (the extra AES3 doublewords at `0x1200`/`0x1208`,
  `0x1210`/`0x1218` remain); an ioctl path (`rad_ioctl`) parses module names with no BAR0 access (purpose **unknown**); the
  IP30 halt-hook variable is absent. **Established**.
- Board-13 values from the same object: priority 1 (`0x502c`, `0x503c`), two read-response buffers (`0x108` to `0x138`; three on
  other boards), `0x4c` = `0x05000000` (`0x9d8` to `0x9e4`, `0xf68`), `0x54` = 0 (`0xa14` to `0xa28`), `0x50` = `0x20000000`
  (`0xa48` to `0xa5c`), `0x84`, `0x88`, `0x8c`, `0x90` all 0 (`0x101c` to `0x104c`; board 12 writes `0x8c` 2 and `0x90` 2 at
  `0xf74` to `0xfa4`), no write of `0x40` in `rad_enable_ust` and `rad_disable_ust` (`0x10fc`, `0x1130`). The rest of the
  startup list was not compared between boards.
- A board-12 RAD on IP35 may divide by zero (**inferred**): `rad_sync_device_ust` (`0x336c`) and the BAR0 branch of
  `rad_update_dev` (`0x41e4`) divide by the tick-period variable without testing the board, each followed by a trap on a zero
  divisor (`0x33d0`, `0x41f4`); `rad_get_hw_mscust` (`0x4e24`) multiplies by it. Only `rad_reset_ust` stores it and it returns
  early for board 12. The consumers are reached through the driver's function table, which was not traced. A run of the
  IP35 driver on a revision `0xc0` part, or a read of whether anything else sets the variable, would settle it.


### Interrupts and DMA

- The driver registers no interrupt. It imports PIO windows, DMA address
  translation and a PCI error handler. Completion and position are polled.
  **Established**.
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

In the published captures revision 12.0 is the Octane and Octane2 onboard part (24 of 29 Octane and 1 of 3 Octane2 captures; **established**, captures), so the 13.0 count above does not include them. In the Tezro captures that show `RAD revision 13.0`, the `10a9:0003` device listed alongside is the dual-serial card (one IOC3, see [dual-serial-pci-card](../dual-serial-pci-card/README.md)) and not audio (**established**, captures).

Analog RAD exists only as the Octane and Octane2 onboard part (board 12) and the
Onyx2 and Origin 2000 MediaIO daughtercard (board 7). A RAD on a Tezro, Origin 350
or Onyx 350 therefore never plays analog.

### The Tezro tower's onboard audio

[drivers.md](../../software/kernel/audio-drivers.md) and [survey.md](../../software/kernel/audio-survey.md) suggest the Tezro
tower's onboard audio is probably a RAD at board 13, which the records do not support. The published Tezro hinv records (11 single-module records from 10 captures that
list adapter IDs and carry an IO9) show the tower's onboard audio is the ICE1724
(`1412:1724`, see [dm8.md](../dm8/README.md)). It sits behind a TI PCI2050 bridge
(`104c:ac28`) with the IO9 bus devices, and `hinv` prints `MAD revision 1, number 1`
for it. The RAD 13.0 seen on Tezro is an optional PCI card. The ICE1724's place
behind the bridge is **inferred** from listing order alone. The raw captures were
not re-read, so the ICE1724 placement stays **inferred** until a
capture settles it.

## The DA1100 as a PCI card on the Visual Workstation's host

The DA1100 is the Visual Workstation 320 and 540's digital audio card, assembly 030-1441-001 (verdict and evidence: [option cards](../../software/visws/option-cards.md#da1100-identity)).
Its ASIC is a RAD1, so the register file, the status DMA and the descriptor rules above are the contract for it, and nothing in them is specific to
the Octane or the Origin. Its Windows driver (`sgirad.sys`) and any capture of its configuration space are not held, so every row that depends on them is **unknown**.
Where a row says the existing record covers an item, it covers it as the IRIX driver uses the chip; the grade says how far that carries to this card.

### What the existing record covers

| Item | Covered by this page and the register file? | Grade for the DA1100 | Gap |
|---|---|---|---|
| Vendor and device `10a9:0005` | yes: `rad_init` registers it in all four builds | **established** for the chip (driver registration); **inferred** for the card (no read) | a configuration dump of a card |
| Revision byte | partly: board 13 is `0xd0`, from the hinv `13.0` line | **inferred** (the "RADICAL" silkscreen matches the driver's board 13 label; no capture shows the byte or which part numbers report 13) | the raw byte on any board 13 card; the chip revision nibble |
| Class code | no: the Octane's onboard RAD reads `0x000000`, a card has not been read | **unknown** | a configuration dump; the model's `0x000000` is inferred |
| Subsystem vendor and device | no: the driver never reads config `0x2c`; the public PCI ID list holds no subsystem line under `10a9:0005` (list of 2026-10-01) | **unknown** | a dump; the Windows INF may match on it |
| BARs and their sizes | partly: BAR0 is mapped as `0x2000` bytes (memory space 8, offset 0); the register file ends at `0x121f` | **established** for what the driver maps; **inferred** that BAR0 decodes at least that and is 32-bit memory | the size the card answers to the PROM's `0xffffffff` sizing write (the VW PROM sizes all six BARs and the ROM register); BAR flags; whether any other BAR or a ROM exists |
| Interrupt pin and line | no: the driver imports no interrupt call and never reads config `0x3c` | **unknown** (pin); whether the silicon can raise an interrupt is **unknown** | a dump; the Windows driver's use |
| Command and cache line or latency setup | yes, new on this page (see PCI configuration above) | **established** for IRIX's writes | which bits the chip implements |
| Descriptor rings and status DMA | yes: sixteen 12-byte descriptor RAM entries, per-channel working descriptors, the status ring and the one-shot transfer | **established** as the IRIX driver's use; **inferred** as the hardware's structure | reset and read-back values; ring limit above 1 MiB; whether the chip drives single-address cycles when the high address word is zero (see the delta below) |
| AES3 receiver | partly: the register side is the AES3 input channel (type 2), its subcode channel (type 6), the rate code in `chip_status0` bits 26:24 and the "no valid input" status bit. The MediaIO daughtercard pairs RAD1 with a CS8412 receiver ([baseio](../baseio/README.md)); which receiver the DA1100 uses is not recorded here | **inferred** (the status names); the DA1100's receiver part **unknown** here | how the receiver's serial port and error flag reach RAD1; whether RAD1 or the host sets the receiver's mode pins; the channel-status capture format. On the MediaIO the split among RAD1 and the receiver is also unknown |
| ADAT paths | partly: ADAT input and output channels (types 4 and 5) with 16 KiB rings, the ADAT subcode channel (type 7), `central_ctrl` receiver enable and resync, the signal-present status bit | **established** (driver use); **inferred** (names) | whether the ADAT receiver and transmitter logic is in RAD1 or on the card; the lock behaviour |
| Optical jacks shared by ADAT and AES | no: both guides say choosing AES on the optical jack turns ADAT off, and no register is identified for the choice | **unknown** (the guides: **established** for the behaviour) | the register or GPIO bit; the `0x7c` word on board 13 is a candidate only |
| Video sync input and the six-pin header | partly: the driver's ksync path reads video-field events from status bits 7 and 8 and `0x7c` is a "mux" word on board 13 | **inferred** | the header's signals and what the card's sync separator feeds |
| Reset | partly: the driver's block-reset sequence on `0x80` (five writes with 1 ms gaps), the UST control writes | **established** (the writes); **inferred** (set bit holds a block in reset) | reset values of every register; what a PCI reset leaves; no software read of a reset value exists |
| Analog section | yes: none; the board 13 driver builds no analog interface | **inferred** | none for this card |

### Delta from the Octane, Origin and Tezro uses to a PC PCI card on the Visual Workstation

The Visual Workstation's PCI host is two bridges inside the Lithium I/O ASIC, 33 MHz, 64-bit slots, universal or 3.3 V cards in the 3.3 V slots
([lithium](../lithium/README.md)); the PROM sizes and assigns every BAR and sets the command bits before the operating system runs
([PCI scan](../../software/firmware/visws/prom-console-path.md#pci-scan-and-resource-assignment)). The IRIX uses are the Octane's Bridge, the Origin 200's and
Origin 2000's Bridge and the Origin 350, Onyx 350 and Tezro's PIC.

| Item | IRIX hosts (Octane, Origin, Tezro) | PC PCI card on the Visual Workstation | Grade and basis |
|---|---|---|---|
| Byte order of sample words in memory | big-endian CPU; the driver leaves the DMA swap bits at whatever the slot held (flags `0x50`, neither byte-stream nor word-values); Linux clears both and exposes 24-bit samples in 32-bit words | little-endian x86, no swapping bridge: a 32-bit word reaches the card with the same numeric value as a swap-clear Bridge delivers | **inferred** that the chip takes numeric 32-bit words and needs no swap setting: the Bridge specification's swap tables (see [Answers, 3](#answers-for-an-nt-audio-driver-design)) and the DA1100 guide's format of 20 or 24 bits left-justified in a four-byte word, which is a native 32-bit word on x86; whether a chip-level swap bit exists in an undecoded register is **unknown** |
| Sample formats other than 24-bit in 32-bit | the IRIX driver converts in software | the DA1100 guide lists 8-bit unsigned, 16-bit, 20 and 24-bit in three or four bytes (Appendix B, pp. 67 to 68): the Windows driver converts too, as no packing control is known | **inferred** (no hardware packing control appears in any register read) |
| Register access | aligned 32-bit loads and stores through the slot window; PIO swap setting unchanged; subcode buffers by aligned 64-bit stores that the Bridge splits | 32-bit accesses are the same numeric words; a 64-bit store becomes two 32-bit cycles in an order the host chooses | **established** for the IRIX accesses; **inferred** for x86; which half lands where for the subcode buffers is **unknown** (physical packing unknown) |
| Bus interface and DMA addresses | Bridge, XBridge or PIC; the driver's DMA addresses are 64-bit with the bridge's attribute bits in the high word, never zero on IP35; two read-response buffers and PCI priority 1 asked of the bridge | Lithium bridge; the host's addresses fit 32 bits, so the high word of each descriptor is zero | **unknown** whether the chip issues a single-address cycle when the high word is zero, and whether Lithium accepts dual-address cycles; a model should treat a zero high word as a 32-bit address |
| Reset | PCI reset from the bridge, then the driver's block-reset sequence | PCI reset from the board, the PROM's scan (command bits, BARs and the interrupt line byte), then whatever `sgirad.sys` writes | **established** (IRIX sequence); **unknown** for `sgirad.sys`. The IRIX sequence is the only start-up on record, so a model should expect it |
| Configuration writes by the host | IRIX writes command `0x0006` and config `0x0c` all ones before first use | the PROM sets command bits 3 and 2, adds the memory bit when it assigns the BAR, and its listed writes include no latency timer; the NT bus driver's writes are not held | **established** (IRIX, and the PROM's writes as read); **unknown** (HAL, `sgirad.sys`, and whether the chip needs the latency timer IRIX asks for) |
| Subsystem ids | not read | the Windows INF or driver may key on them | **unknown** |
| Revision byte as the variant switch | the driver's board number comes from the revision high nibble: 7, 12 and 13 have paths, others none; board 12 on IP35 is a hazard | the same byte presumably chooses the "RADICAL" path in `sgirad.sys` | **inferred**; the DA1100's byte is **unknown**, present `0xd0` |
| Interrupt routing | none connected; completion and position are polled | the HAL maps pin A of slot *n* to Cobalt entry *n* on bridge A (0 to 4) or 8 + *n* on bridge B, and B to D to shared entries 5 to 7 or 13 to 15; a pin of 0 gets no line | **established** (tables, [nt-hal](../../software/visws/nt-hal.md)); the card's pin and whether `sgirad.sys` connects an interrupt are **unknown** |
| Bus number and slot | the Octane's RAD is bus 0, device 3; IP35's is behind a PIC head | the card can sit behind either bridge (bus 0 is bridge B, bus 1 bridge A, devices 0 to 3), so a driver that scans bus 0 only can miss slots | **inferred** (the DA1100 guide's slot figures show two PCI buses; which slots hang off which bridge is **unknown**) |
| Time stamps | board 13 reset reads a Bedrock register and sets the tick period to 960 ns or to a value computed from it; reads the position register or the status copy by brick type | no Bedrock exists, yet the guide promises UST and MSC time stamps; the tick period `sgirad.sys` assumes is not held | **unknown** |
| Video sync | the driver measures field events from the card's video reference path; the Origin 200 media-ready server uses a feature connector | the six-pin header carries the system's internal video sync (composite, S-Video or SDI jack choice in the control panel) from the system board; K-Sync is named in the SD1100 guide only | **unknown** (header signals); the IRIX driver's ksync code exists in all four builds (**established**) |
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

**1. Does the position advance with the status ring off?** Yes for the hardware in the two ways a driver can see it. **Established, two sources, not measured.**
- IRIX: on the first channel start `rad_start_dma` writes the descriptor, sets the channel's enable bit, then waits up to 50 times 10 microseconds for a position register
  (BAR0 + index * 4 - 0x40, the position bank) to change, retrying the enable until it has made six attempts (it then carries on regardless). Only afterwards does it call `rad_start_status_dma`, which is a no-op wait
  (300 microseconds) if the ring already runs. The ring flag starts clear, so on a first start the ring is off while the driver depends on the register advancing. **Established**
  as the driver's dependency; the same code path decides which register it reads, so a channel started with the ring on is the other case. `rad_start_subcode_tx` and the status-error path in `rad_update_subsys` also start the ring, so "the ring is off at the first channel start" holds only when a data channel starts first (not checked).
- Linux: never starts the ring and tracks progress from the running descriptor's control word (`0x4c0 + 8 * n + 4`, upper bits count toward zero), which
  chips already lists as the working descriptors.
- A driver that needs no timestamps can use the running descriptor with no ring, as Linux does. The position bank adds the frame count and a counter splice. Settling the part
  that no source covers (whether the bank advances after the ring was on and then stopped): a register read on an Octane2 (a physical test, needs a proposal first).

**2. Maximum ring size.** The descriptor control word holds the length as a negative multiple of 128 bytes in bits 31:7 (25 bits as both drivers write it, **established** from the driver's arithmetic and Linux's mask `0xffffff80`; that silicon implements all 25 is **established**).
- IRIX uses 4 KiB (analog, AES3) and 16 KiB (ADAT) rings and a 16 KiB status ring (**established**).
- Linux programs one descriptor for up to 1 MiB (4096-byte periods, 256 periods) and warns when the size is not a multiple of 128 (**established**: a driver that ran on Octane hardware).
- The silicon limit above 1 MiB is **unknown**; the field width allows far more. What would settle it: a larger ring on hardware. For a 10 ms tick at 44.1 kHz stereo (8 bytes a frame), 16 KiB (46 ms) is the IRIX ADAT size and is enough.

**3. Bridge DMA swap for a little-endian host.** **Inferred: leave both swap bits clear.**
- Linux on the big-endian Octane clears both DMA swap bits (translated and direct, bits 20 and 19 of the Bridge device register) for RAD1 after setting them for every slot at probe, and exposes the
  samples as big-endian 32-bit words (**established**).
- The IRIX driver passes neither the byte-stream nor the word-values flag when it maps DMA (flags `0x50`, 64-bit addresses and the command-stream hint), so it inherits whatever the slot held;
  what the Octane PROM leaves is **unknown**.
- The Bridge specification's appendix on swapping (rev 4.0, tables 75 and 91) shows that with the swap bit clear a 32-bit word keeps its bit positions between the system bus and PCI in both a big-endian
  and a little-endian system. A little-endian host writing native 32-bit sample words therefore presents the same word values as the Octane does, so the setting is the same: swap clear. The tables cover
  processor-to-PCI transfers; that DMA through the same swapper behaves alike is the specification's text, not a table, and 64-bit data phases (tables 80 and 96) are not settled
  (see [the Bridge page](../bridge/family.md)). The IP35 boards use the PIC's per-address swap controls instead of this bit; what the IRIX driver leaves there was not read.
- What would settle it: a played ramp on a little-endian host with swap clear, or the RAD1 card's own document.

**4. Sample rates beyond 44.1 kHz.** Every rate is a master divided by an integer plus a fraction, per generator (`clockgen_load`, `clockgen_frac`, `clockgen_master_n`).
- Linux divides 176.4 kHz when the rate divides it exactly and 192 kHz otherwise, so it gets 32000, 44100 and 48000 exactly (192000/6, 176400/4, 192000/4) and arbitrary rates between 32 and 48 kHz
  approximately, with the fraction reduced to 16 bits. 22050 and 11025 divide 176400 exactly (divisors 8 and 16) and 8000 and 16000 divide 192000 (24 and 12), though Linux's ALSA limits stop at 32 kHz. **Established.**
- IRIX computes the same split (integer divisor less one in eight bits, remainder and `0x10000 - denominator` in the second word, bit 10 when the fraction is under half) and attaches each generator to one of its master objects:
  44.1 kHz crystal (select 0), 48 kHz crystal (1), ADAT recovered clock (2), AES3 recovered clock (3), plus two video-derived masters (selects 0 and 1 too). The rate is capped at the master. **Established** for the layout and the select values.
- The generator input being four times the object's rate is **inferred** (the factor 4 stored in each object next to the select, and Linux's 176.4 and 192 kHz masters).
- The AES3 input rate codes (STATUS_DONE bits 26:24): the IRIX 6.5.30 IP27 table maps codes 1 to 7 to 48000, 44100, 32000, 48000, 44100, 44056 and 32000 Hz, and code 0 to no rate (**established**: the eight table entries read in full, `rad_dd.o` `.data` 0x8e48, SHA-256 `7928b382`). Linux's table agrees. The upper limit with an eight-bit divisor is the master rate; the lowest rate is the master divided by 256 (**inferred**).
- Unknown: the effect of the two flag bits, whether any generator can run from a rate above 48 kHz (no software tries), and the jitter behaviour. Settle with a capture on hardware.

## Channel types, startup by board mode and data-path details

Read from both IP27 `rad_dd.o` builds (IRIX 6.5-base and 6.5.30), which agree on every point listed here unless a line
says otherwise. Offsets are register offsets in BAR0; locators are the driver's own routines. All **established** (what the driver does), not silicon
measurements, unless a line says otherwise. Board mode is the high nibble of the PCI revision byte (7 MediaIO, 12 Octane,
13 PCI audio board).

### The eight channel types

The driver's channel types are the index into the descriptor RAM and the status-slot pointer words. Each type's tag in the
descriptor control word equals its type number (types 0 to 7). The working-register triplet ("set A") and the descriptor-RAM
entry ("set B", entry n at `0x400 + 12n`, so type n uses entry n) are written with identical values at every start; the engine
is **inferred** to reload from the entry at each lap.

| Type | Channel | Enable (register, bit) | Set A low / high / control | Position A / B | Status-slot pointer | Ring (32-bit words) |
|---|---|---|---|---|---|---|
| 0 | analog input | `0x4c` bit 0 | `0x4d0` / `0x510` / `0x4d4` | `0x14` / `0x18` | `+0x10` | `0x400` |
| 1 | analog output | `0x58` bit 0 | `0x4f8` / `0x524` / `0x4fc` | `0x2c` / `0x18` | `+0x38` | `0x400` |
| 2 | AES3 input | `0x48` bit 0 | `0x4c8` / `0x50c` / `0x4cc` | `0x0c` / `0x10` | `+0x08` | `0x400` |
| 3 | AES3 output | `0x54` bit 0 | `0x4f0` / `0x520` / `0x4f4` | `0x24` / `0x28` | `+0x30` | `0x400` |
| 4 | ADAT input | `0x44` bit 0 | `0x4c0` / `0x508` / `0x4c4` | `0x04` / `0x08` | `+0x00` | `0x1000` |
| 5 | ADAT output | `0x50` bit 0 | `0x4e8` / `0x51c` / `0x4ec` | `0x1c` / `0x20` | `+0x28` | `0x1000` |
| 6 | AES3-input subcode | `0x48` bit 2 | `0x4e0` / `0x518` / `0x4e4` | `0x10` / `0x10` | `+0x20` | `0x400` (base device) |
| 7 | ADAT-input subcode | `0x44` bit 2 | `0x4d8` / `0x514` / `0x4dc` | `0x08` / `0x08` | `+0x18` | `0x400` (base device) |

- Position fields. The driver reads position A at shift 18 and B at shift 18, except type 1's B (shift 4, bits 17:4 of `0x18`)
  and the A of types 6 and 7 (shift 4); every mask is 14 bits (`0x3fff`). A subcode channel therefore shares a register with
  its parent: type 6's position is `0x10` (type 2's B) and type 7's is `0x08` (type 4's B). Analog input and analog output
  share `0x18` as B, the input in bits 31:18 and the output in bits 17:4. The driver table also holds a 32-bit word per type,
  `0x100` for types 0 to 3 and `0x200` for types 4 to 7, whose use is undecoded (**unknown**).
  The shift of 4 for types 6 and 7 is used at start only: `rad_update_dev` takes their running count from bits 31:18 of the
  same word, a fixed shift (**established**; IP30 `rad_dd.o` `0x3f40`).
- Subcode output channels have no DMA: the two output subcode types (the driver's types `-1` and `-2`, parents types 3 and 5) are
  written through BAR0 windows and enabled by `0x70` bit 6 (see [Subcode channels](#subcode-channels)). The start routine
  refuses them with a console error. Enable bit for the data channels is bit 2 for types 6 and 7 and bit 0 for types 0 to 5;
  the stop routine clears the same bit.
- A model must also accept one more write at subsystem start: for types 0 to 7 the driver stores a 4 KiB kernel buffer's DMA
  address into the set-A address-low register (not for the subcode output types).
- Frame width in words (software value read on a running IRIX guest, `device` field read live): analog output and AES3 two
  words per frame, ADAT eight (one word per channel); the type 6 base device 64 words (256 bytes) and the type 7 base 32
  words (128 bytes); the individual subcode stream devices 1 and 0. These are software counts, set outside `rad_dd.o`.
  That the two analog and AES3 words are left then right, 24 bits each, is **inferred** from the analog layout; for ADAT, that
  the eight words are the eight channels in order is **inferred**.

### Startup values by board mode

`rad_start_subsys` writes these in the order shown. Values common to all modes (`0x74`, `0x78`, `0x58`, `0x48`, `0x44`, `0x70`,
`0xb8`, `0xbc`, `0xa0`, the five `0x80` writes) are in the register file; the mode-gated ones are:

| Register | Mode 7 (MediaIO) | Mode 12 (Octane) | Mode 13 (PCI audio board) |
|---|---|---|---|
| `0x4c` | `0x05000000` | `0x03000000` | `0x05000000` |
| `0x54` | `0x40000000` | `0x40000000` | `0` |
| `0x50` | `0x60000000` | `0x60000000` | `0x20000000` (the value loaded for `0x58`; see Not settled) |
| `0x84` | `0` | not written | `0` |
| `0x88` | `2` | `3` on IP30, the last start step after a delay of 1 s; not written in the IP27 start block | `0` |
| `0x8c` | `2` | `2` on IP30 after the `0x80` write that clears bit 14; the IP27 start block does not write it | `0` |
| `0x90` | `2` | `2` | `0` |
| mux word | sent as 0 through the mode's mux routine, shadow `0x7274` cleared, software flag `0x7302` set to 1 | no mux write at all | sent as 0, `0x7274` cleared |
| analog interfaces and types 0 and 1 | created | created | skipped |

In the IP27 start block mode 12 writes only `0x90` (no `0x84`, `0x88`, `0x8c`, no mux write), a narrower set than modes 7 and 13;
the later IP30 writes to `0x8c` and `0x88` in the table come from the IP30 object. Shadow `0x7244` for `0x70` first holds `0x580`
and is then overwritten with `0x1500`. Teardown (`rad_halt`, 6.5-base `0x76d4` to `0x77b8`, 6.5.30 `0x7408` to `0x74e4`; the 6.5.30 figures are file offsets, and that object's `.text` starts at file offset `0x2368`): `0x70`
is written with shadow `0x7244` OR `0x100` for every mode except 13, which writes nothing there; mode 12 writes `0x88` = 2 then 0 as well.
`rad_halt` has the same branch shape in the IP27, IP30 and IP35 objects (a compare with 13 skips the `0x70` store, a compare with 12 reaches the
`0x88` stores), so board 12 writes both in each (from the branch structure; the store targets were not decoded in the readings, and the
earlier 6.5-base reading that put the mode 12 `0x88` writes in place of `0x70` does not fit that shape). **Established**; each register's meaning is in the register file.

### Counters the driver derives

- The media stream counter (MSC) is software: a base `device[0x258]`, cleared at init, plus the live position `device[0x308]`
  that `rad_start_dma` and `rad_update_dev` rebuild from the position registers. UST is `(device[0x1b0] + subsystem[0x72a8])`
  times a scalar, where `device[0x1b0]` takes its low 32 bits from register `0x30` (live, or from status-slot `+0x70`) and its
  upper bits and wrap from the kernel's nanosecond clock divided by a software scalar. `device[0x1b0]` advances only while a
  DMA runs. No RAD1 register holds MSC or UST as such. **Established.**
- A position-A word's low 18 bits are a UST latch: the driver replaces the low 18 bits of its `0x30`-based UST with them,
  handling the borrow (**established** as the driver's use; IRIX 6.5.30 IP30 `rad_dd.o`, SHA-256 `e5fa4e36`,
  `rad_start_dma` `0x36e0` to `0x3740`, `rad_update_dev` `0x3f18` to `0x3fac`, `rad_update_subcode_tx_dev` `0x43bc` to
  `0x4448`). A device that advances a position count should latch `0x30` modulo 2^18 into bits 17:0 of the A word when it
  does. That the latch is sampled at the frame the count names is **inferred**.
- The position-B words `0x08`, `0x10`, `0x18`, `0x20` and `0x28` carry no latch (**inferred**): bits 17:4 are the
  analog-output count (`0x18`), the output subcode block count (`0x20`, `0x28`, with the buffer half in bit 0) or the
  input subcode position (`0x08`, `0x10`), and the driver takes no timestamp from a data channel's B word. The one
  exception is generic code: for the subcode channels (types 6 and 7), whose A word is the parent's B word,
  `rad_start_dma` and `rad_update_dev` splice bits 17:0 of it into UST, overlapping the subcode position. What hardware
  puts in bits 3:0 (apart from the buffer-half bit of `0x20` and `0x28`), and in bits 17:4 of `0x08` and `0x10` while only
  the parent runs, is **unknown**; a read of `0x08` and `0x10` on a board with the channel running would show what those
  two hold.
- Type 1 position B ticks (bits 17:4 of `0x18`) are what `rad_start_dma` waits on after the enable. If B never changes within
  50 polls of 10 microseconds but A has moved, the driver clears and sets the enable again, up to six times, and then carries
  on with its timestamps marked invalid; if neither moves it carries on at once. For types 6 and 7 the retry compares bits
  31:18 of a fresh A read, a fixed shift, with A's start value taken at the table shift, so it compares different bit
  fields. What the retries were meant to catch is **unknown**.

### Ring header and pointer handling

The ring header the driver fills is shared with the audio library above it: header word 0 is the read index and word 1 the
write index, both in 32-bit words from the ring start. `rad_start_dma` zeroes the ring at start. For an output it seeds the
write index with a pre-roll (the generator object's field `0x1d8` shifted by the device's words-per-frame shift); for an input it
seeds 0. Afterwards `rad_update_dev` reads each channel's pointer from the copy of the last completed status slot (not from
live registers); if it equals the last pointer seen it does nothing, otherwise it stores `(pointer - ring start) >> 2` as the read
index of an output or the write index of an input and credits the pointer's advance in frames. The odd words of status-slot
bytes `+0x00` to `+0x38` are not read by the driver and their content is **unknown**. **Established.**

### Sample byte order through the Bridge

The main DMA takes its PCI address from the same `Mem_to_PCI_DMA` call (flags `0x50`) as the status ring. In the traced run the
analog output ring used address low `0x01530000`, high `0x91000000`, a Bridge direct 64-bit address in the window the status
ring uses. IRIX writes each sample as a big-endian 32-bit word, so the device sees the Bridge's byte-lane reversal of that word,
exactly as for the status descriptors. A device reading through a Bridge model therefore sees each word in little-endian
order. **Inferred** for the hardware from the reversal and the captured words; **established** for what IRIX writes
(a 16-bit stereo file played with `sfplay` came back bit for bit through this reversal when bits 23:8 of each word were taken).

### What IRIX did on one traced `sfplay` (emulator run, 6.5.30 IP27, analog output)

Three identical start and stop cycles. Each programmed `0x4f8` and `0x40c` = `0x01530000`, `0x524` and `0x410` = `0x91000000`,
`0x4fc` and `0x414` = `0xfffff008` (tag 1, 32 units of 128 bytes = 4096 bytes); read `0x18` and `0x2c`; wrote `0x58` =
`0x20000001`; read `0x18` 50 times then `0x2c` once; wrote `0x58` = `0x20000000`. It never read `0x14` and never wrote `0x80`.
This is what the driver does against a model, not a chip measurement. The 50 reads of `0x18` are the position-B wait running to
its limit because the model moved only `frames << 18` and left bits 17:4 alone.

### Output subcode, AES3 and ADAT details

- **Subcode half and block count.** For AES3 output the parent's position-B register `0x28` carries two more fields: bit 0 is the
  half of the PIO subcode buffer the hardware is sending, and bits 17:4 are a subcode-block count. The driver reads both through
  the status-slot mirror at `+0x68`, credits `0xc0` = 192 frames per count (one AES3 block, **inferred** from the 192) in
  `rad_update_subcode_tx_dev`, and reads bits 31:18 of the register at subcode start. ADAT output has the same fields in `0x20`
  (mirror `+0x60`). The driver keeps a two-bit history of bit 0 and, when it shows a toggle, refills the idle half; before the
  stream starts it writes both halves. Which half is which and whether other bits matter is **unknown**; the writes into
  `0x1000` to `0x121f` are all stores, nothing in the object reads them back.
- **`0x54` bits 2 and 3.** `rad_write_aes_out_subcode` sets bit 2 when bits 31:24 of the staged subcode doubleword at buffer offset
  `0x28` are all ones and clears it otherwise, sets bit 3 by the same test on the doubleword at offset `0x70`, and writes `0x54`
  only when one of them changes. The staged buffer is three streams of six words per channel, one channel from offset 0 and the
  other from `0x48`, so those offsets fall in the second stream of each channel. Which subcode stream that is, and what the two bits
  do in hardware, is **unknown**.
- **Type 4 and type 5 clocks.** Type 5 follows master clock +`0x498` and type 4 follows +`0x658`, the ADAT clock, whose rate field
  is set to 48000 at creation and never rewritten in the object; `rad_start_dma` does not test ADAT input for type 5, so an ADAT
  output stream needs neither an ADAT input nor an external clock. Type 3 follows +`0x498` by default and type 2 follows +`0x818`.
  IRIX sees ADAT input at 48 kHz unless the mixer changes it (**unknown**).
- **AES3 rate table encoding.** Each entry of the eight-entry table (at `.data + 0x8e48`) is a 64-bit rate in 32.32 fixed point,
  the format of the master-clock rate field (`0xbb80_0000_0000` is 48000). Bit 26 of the status word pairs code n with n + 4 and
  changes the decoded rate in three of the four pairs (0 and 4: none and 48000; 1 and 5: 48000 and 44100; 2 and 6: 44100 and
  44056; 3 and 7: 32000 in both). 44056 Hz is 44100 Hz slowed by 1000/1001 (arithmetic). Presenting a locked 48 kHz input needs
  `+0x7c` = `0x81000000` held for 500 status passes; 44.1 kHz needs `0x82000000`; `0x80000000` and `0x80080000` both present no
  input. What bit 26 means in hardware is **unknown**.

### Subcode channels

- The driver creates sixteen subcode devices (IP30 `rad_dd.o`, `rad_create_subcodes`): the two DMA base devices (type 6 under type 2, type 7 under type 4), three AES3-input
  and four ADAT-input streams, three AES3-output and four ADAT-output streams. The AES3 streams are **inferred** to be channel
  status, user and validity data and the four ADAT streams the four ADAT user bits, from the counts. Each AES3-input stream is
  `0xc0` words and each ADAT-input stream 16 words.
- Input subcode arrives by DMA. `rad_update_dev` services the base devices, copies their positions to the stream devices and
  unpacks each new record: six 32-bit words per stream from the record offsets `+0x00` and `+0x48`, with bytes remapped through a
  driver table; for AES, bit 0 of the record's word `+0xfc` decides whether bytes `+0x90` to `+0x9f` are first copied to `+0x80`
  to `+0x8f`. The record layout beyond those offsets is **unknown**, and so is how many audio frames one record covers
  (one 192-frame AES3 block is **inferred**: six words, 192 bits, per stream per record; type 7 has no equivalent evidence).
- Starting a subcode stream device starts its base device by a recursive call if the base is idle, copies the base's position and
  timestamp fields into the stream device and writes no register for the stream. Starting type 2 or 4 never starts a base. Live,
  `sfrecord -device AESIn` and `-device ADATIn` started types 2 and 4 alone and left the bases idle, so the subcode start was not
  exercised. Whether IRIX starts type 6 without type 2 when an application opens a subcode stream first is **inferred**.
- How hardware moves the position field a subcode channel shares with its parent when only the subcode channel runs is
  **unknown**.

### Interface parameters and names

- `rad_set_digital_if_params` accepts four parameter ids and writes no register; the AES3/ADAT choice is not made there.
  `rad_set_analog_in_if_params` programs only the two input gain bytes of `0x7c` (no input-source register) and for at most
  two channels. `rad_set_analog_out_if_params` sets `0x7c` bytes 2 and 3 (output gain), `0x70` bit 8 when the mute-like parameter
  is above zero, and `0x90` = 2 or 3 when the level parameter selects value 0x10 or 0x12. Each gain byte is a dB value converted
  by the kernel plus `0x48`; the minimum 64-bit value clears the byte to 0, plausibly mute. The get routines return software
  shadows and never touch the register base, so `0x7c`, `0x70` and `0x90` can be treated as write-and-shadow. What the `0x90`
  settings select is **unknown**.
- IRIX names the MediaIO interfaces (`audiostate` on an emulated 6.5.30 guest): six devices, `Analog In`, `AES In`, `ADAT In`,
  `Analog Out`, `AES Out`, `ADAT Out`. Analog In offers `Microphone` (one channel) and `Line In` (two); Analog Out `Line Out`
  and `Headphone/Speaker`; AES In and AES Out `AES Input`/`Optical In` and `AES Output`/`Optical Out`; the ADAT devices
  `Optical In` or `Optical Out` and `None`. Clock names are `48 kHz Internal Clock`, `44100 Hz Internal Clock`, `AES Clock`,
  `ADAT Clock` and two video clocks. The tools take `AESOut`, `AESIn`, `ADATIn`, `AnalogIn`; each of `sfplay -device AESOut`,
  `sfrecord -device AESIn` and `-device ADATIn` started types 3, 2 and 4. The PCI digital audio board names its interfaces
  `AESIn`, `AESOut`, `ADATIn`, `ADATOut`, prefixed `RAD1.` when more than one audio device is installed (SGI, *Video Server
  Toolkit Installation and System Administration Guide*, 007-3622-003, "Identifying Audio Ports", printed p. 49); that the
  board carries the same ASIC is **inferred** from the guide calling its subsystems `RADn`.

### Driver control entry point

`rad_ioctl` is reached through an external dispatcher; nine commands exist and only two reach hardware, each through a routine
described above: `0x2708` stops the status DMA (`0x5c` = `0x1fffc`, gated on the software status-active flag) and `0x270d` and
`0x6b730001` send the mux word (mode-gated). `0x2709` returns the mux word shadow `0x7274`; `0x270a` returns the sync
flags `0x7305` to `0x7308`; `0x270b` clears and `0x270c` reads the two status-slot event counters with a UST nanosecond time;
`0x6b730002` copies in a module name; `0x6d687767` sets the default subsystem priority (modes 7 and 13). Command `0x6b730001`
has two sub-targets not read (a user value of 1, and mode 12). No command touches a register directly. The 6.5.30 object's
dispatch tree was confirmed by header only; the 6.5-base tree was read in full.

### Output channel as the older Octane PROM drives it (IRIX 6.5.7 PROM audio support, read against the Rev 4.17 image)

All **established**: what that code and its own comments say, not a measurement. The register-by-register sequence of the
Rev 4.17 tune is in [the PROM boot tune](../../software/firmware/ip30/prom-boot-tune.md).

- The older PROM writes the master select (`0xb4 - 4n`) before the generator load, as Linux does; Rev 4.17 writes it after.
  Both bracket the load with writes of `0x80`, and both intend 32 kHz, so the chip must apply the select in at least one of the
  two orders; whether it acts when written is **unknown**.
- `0x80` reset release: the older PROM writes all ones but bit 0, then clears bits 10, 12 and 13 together (its comment: take
  generator 2 out of reset; bit 10 matches Linux's `0x100 << n`; the roles of bits 12 and 13 are **unknown**), then one more bit
  for the internal interface, waits, and clears bit 14 (the external analog-output interface). Rev 4.17 reaches `0xffffcbfc` in
  one step.
- `0x58` bit 30 selects clock generator 2 (the PROM's own comment); IRIX and Linux use bit 29 with generator 1. Bit 31, bit
  combinations, and the meaning with none of them set are **unknown**; no source assigns bits 28:26 or 24:1. Bit 25 is set by a
  vendor analog-output diagnostic described there as the line-output multiplexer select (effect **unknown**). The analog output
  is therefore not hard-wired to generator 1.
- `0x7c` volume: 192 is the neutral gain byte; the PROM scales a volume setting of 0 to 80 onto 0 to 192 and 81 to 255 onto about
  192 to 254 (its comment says 193 to 255; its arithmetic gives 192 and 254). `0x70` bit 8 is described as the output mute
  reset and the PROM writes `0x480`.
- The PROM sets the end-of-descriptor bit (bit 2) on a one-shot transfer and waits for `0x58` bit 0 to read clear; every writer
  that sets bit 2 also writes index 0, so that the index is ignored when bit 2 is set is **inferred** only. The "second set" IRIX
  and Linux write is the descriptor-RAM entry the working registers link to for the next lap; the PROM writes none. Each IRIX
  channel links only to its own entry and writes descriptors only when starting a stopped channel.
- The vendor loop-back diagnostic writes the index of a descriptor that points back to itself.

### Negative findings

- No AC-link (AC-97) shaped access exists: no command and status register pair with a slot-tagged frame or codec-ready poll;
  every access in the object is an ordinary PCI register read or write through BAR0 or configuration space. The driver
  treats external digital and analog paths as RAD1's own register state. This is a negative finding from the functions read, not a
  proof that no external codec exists. **Established.**
- `rad_create_device` calls only `rad_destroy_devices` and the DMA-address helper and touches no interrupt setup; the whole object
  has no sleep, no interrupt registration and only microsecond busy-waits. Progress is polled by the mixer tick.
- The recursive-start test in `rad_start_dma` (a compare of the device's word count with 32) selects a sub-device path; it is not
  a 32-slot descriptor bound. The status ring's slot count is capped at 128.

## Not settled

- **The `0x40` writes on board 13.** Read for the IP30 object:
  `rad_enable_ust` (`.text` `0x1050`) writes `0x0e` then `0x0a` to `0x40` only when the board
  is neither 7 nor 13, `rad_disable_ust` (`0x1084`) writes `0x02` under the same test, and
  the `4` then `0` writes for boards 7 and 13 are in `rad_reset_ust` (`0x10ac`). The board 12
  reset routine writes nothing to `0x40` because the board test skips it. The `4`-then-`0` pair therefore belongs to `rad_reset_ust`, not
  to `rad_enable_ust`. In the IP35 object `rad_enable_ust` (`0x10ec`) and `rad_disable_ust` (`0x1120`) skip modes 7 and 13 exactly as the IP30 ones do, and `rad_reset_ust` (`0x1148`) writes 6 then 2 for modes 7 and 13 on a recognised platform and 4 then 0 otherwise (established).
- **The `0x50` start value on board 13.** The IP30 object's `rad_start_subsys` (`.text` `0x950` to `0x9c0`)
  loads `0x20000000` into a register for `0x58`, then picks `0x60000000` with a conditional move only when the board
  mode is not 13, so on board 13 the same register, `0x20000000`, is stored to `0x50`. The IP27 and IP35 readings agree.
  **Established** (all three objects).
- **Halt on board 13.** The IP30 `rad_halt` (`.text` `0x4ed4`) compares the board mode with 13 before the `0x70` store
  and skips it, and writes `0x88` (2 then 0) only for mode 12. So board 13 gets neither write, in agreement with the IP27
  reading; the register file's halt notes now say which modes write. **Established.**
- Which part numbers report board 13.
- The Status half of config `0x04` on any board-13 card.
- What `0x604200` holds on a Fuel or Tezro (the condition that chooses the 960 ns or computed tick is now read; see the UST section).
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
