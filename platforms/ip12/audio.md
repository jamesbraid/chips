# R3000 Indigo (IP12): audio

Where the R3000 Indigo's audio hardware sits, how the PROM finds it and where the "Audio processor, revision N" number comes from. The block is the same one the
[R4000 Indigo](../ip20/audio.md) has, so this page records only what was read on this board.

Labels are **established**, **inferred** and **unknown** per [AGENTS.md](../../AGENTS.md). Tags: **[public]** the HP-1 CPU board schematic 032-8044-003 revision C (sheets 29 to 36);
**[binary]** PROM 4.0.1 Rev C (070-8088-003: its 16-bit byte sum 0x8653 matches the service parts list's checksum for that part, see [prom-images.md](../../references/prom-images.md); sha256 `00b95651...54c01`; addresses are its own) and the IRIX 5.3 R3000-board kernel (identified in [ip12-binaries.md](../../references/ip12-binaries.md)).
Nothing was measured on a board.

## Which board

Audio is on the CPU board, not on an option board. [public, established] Sheets 29 to 36 draw, on the Indigo CPU board: a DSP56001 (U32, booted in normal expanded mode) with three 32K x 8 static RAMs
(U41, U31, U36, the 24-bit by 32K DSP memory); an Actel A1020 gate array (U22, drawn as "ACTEL glue logic", sheet 36) that carries the converter controls, the digital-audio receiver and
transmitter interface and the crystals' clock selection (22.5792 MHz on U48 and 24.576 MHz on U47); the analogue and digital parts on sheets 30 to 34 (the AD7118 and CS5336 on the input sheet, a YM3434 on the line-out sheet fed by the gate array's `AUD.FIL` signals, a YM3436 and a YM3437 on the digital
interface sheet, AD712 and LM2877 amplifiers, a headphone jack and a mono speaker; each part's role is printed on the drawing, [below](#the-audio-sheets-read-from-the-drawing-2026-12-09)); and the
DSP's host interface to the HPC1's peripheral bus (`PBUS.*`, `AUD.CE-`, `DSP.IRQA-` and `DSP.IRQB-`). The IP20 audio pages call the gate array HAL1, a name the R4000 PROM carries in its
configuration node. The IP12 PROM carries no such name, but it loads the same DSP program and reads the same revision key (below), so the gate array's register interface is the one the
[HAL1 page](../../devices/hal1/README.md) describes. That the part is the same silicon is **inferred**: the R4000 pages call theirs a custom gate array and the R3000 schematic draws an Actel A1020.
No earlier audio board exists in what is held; "HAL1 or earlier" is therefore answered for the Indigo CPU board only. What the Personal IRIS (id bit 15 clear) board has is on [the board revisions page](board-revisions.md#the-personal-iris-boards-id-bit-15-clear) and [below](#a-board-with-no-audio-part-and-the-personal-iris).

The headphone gain converters at HPC1 `+0xd30` and `+0xd34` (the fourth block of the serial window) are one AD7528 dual multiplying DAC (U16, sheet 30). [public, established] Its chip select is the net
`SCC.CE3-` (the fourth peripheral-bus chip enable; the two Z85C30 chips use `CE0-` and `CE1-`), its write strobe `SCC.WR-`, its data lines `PBUS.DATA` and its channel-select input `PBUS.ADDR`. The mapping of `+0xd30` to `SCC.CE3-` is **inferred** from the block spacing; no decoder was traced. Its reference inputs are the two `AUD.UBLO` levels and its outputs go through an AD712 and an LM2877 to the headphone jack and speaker. So the block is not a serial chip, and the PROM's
byte stores of zero to `+0xd33` and `+0xd37` (Rev C `0xbfc00554`, `0xbfc00560`) set both channels' codes to zero, which is a mute. **Established** for the roles and the order, from the IRIX 6.5.7 Indigo PROM source: its HPC initialisation turns off "the left headphone" converter at the block's first word and "the right headphone" at its second, each with a byte store of zero. The multiplying-DAC effect of a zero code (silence) is **inferred** from the part. At run time the kernel does not touch them: the audio DSP applies the volume the host passes in its communication area (PROM boot-tune code comment), so a model needs the two cells only as write-accepting storage for the DSP's writes.
There is no third Z85C30: the `CE2-` block at `+0xd20` has no chip on the Indigo (the schematic ties that `DUART2` interrupt input high), so the PROM's resets there reach nothing.

## Where the revision is read

[binary, established] The PROM's audio probe is the routine at `0xbfc02440` (Rev C). It does not read an HPC1 register for the revision. It runs this sequence:

1. Store `1` to the HPC1 DSP control word at physical `0x1fb801b0` (DSP held in reset), then `0xffffffff` to DSP SRAM word 0 (`0x1fbe0000`).
2. Read the environment variable `volume` (string at `0xbfc319f0`) into SRAM word 2, zero for the probe-only call, and the tune number into word 3.
3. Copy a 1584-byte table (396 words) from `0xbfc31140` to DSP memory at `0x1fbe8000` onward, then 80 pairs of words (640 bytes at `0xbfc31770`): the first word of each pair continues after the table (`0x1fbe8630` onward) and the
   second goes to the same offset plus `0x10000`. These 2224 bytes are the DSP program.
4. Store `8` to `0x1fb801b0` (reset released) and make a delay call (`0xbfc17354`) with argument 50 (unit not established).
5. Read SRAM word 0 masked to 24 bits. If it is 1 or 2, read word 1 (`0x1fbe0004`). If bit 7 of word 1 is clear, the audio part is present and the revision is the low byte of word 1.
   The routine then creates an inventory node of class 10 with that byte as its key (`0xbfc119a0`, arguments 10, 0, 0, 0, key). Anything else means no audio.

The DSP program is what reads the gate array: it pulses the converter-control registers and reads register index 5 of the part, then publishes that byte in SRAM word 1, as the
[R4000 page](../ip20/audio.md#what-the-prom-does) decodes. So the revision key is a register of the gate array read by the DSP through port B, and the host only sees it in SRAM word 1 at `0x1fbe0004`.
The Rev C table is byte for byte the table in both held R4000 PROMs (4.0.5D at image offset `0x43360`, 4.0.5G at `0x46480`; sha256 of the 2224 bytes starts `8f969d80`), and Rev D carries the same bytes
(offset `0x31cf0`). The PROM for the 4D/35 (070-8086-002, "Rev C GR1/GR2/LG1, Feb 14 1992") uses a different table (390 words at `0xbfc33930`, the same 80 pairs layout at `0xbfc33f48`) that was not decoded.

The probe has four call sites, none conditional on the board id: `0xbfc00f00` (power-on, tune 0), `0xbfc01158` (probe only), `0xbfc011f0` (tune 1) and `0xbfc03210` (tune 2, only when a self-test status bit 1 is set; that status is the graphics check's, [below](#why-the-audio-processor-line-can-print-twice)).
A board that never runs the DSP program leaves word 0 at `0xffffffff` and gets no audio node. The start-up banner prints the node as `System option: Audio processor, revision %d` (string `0xbfc34dc0`, printed from the node's
key field by the routine at `0xbfc163b0`). The IRIX 5.3 kernel's `get_dsp_hinv_info` (`kernel.o 0x4ff4`) reads the same node back from the PROM's inventory and `hinv` prints `Iris Audio Processor: revision N`.

The one PROM access to HPC1 `+0x5f` (`0xbfc02ce4`, a discarded byte read, then `0x5a` stored to `+0x5b`) is in the peripheral-bus self-test beside the SCSI and real-time-clock checks, not in the audio path; the
[HPC1 page](../../devices/hpc1/README.md) puts those two bytes with the Ethernet FIFO.

## Why the audio processor line can print twice

[binary, established] unless marked; addresses are Rev C's.

- **One node per successful probe.** The PROM's append routine (`0xbfc119a0`) stores a class 10 node in a 32-entry array and does not look for an existing one. The start-up listing walks that array a node at a time (iterator `0xbfc12100`, dispatch on the node class at `0xbfc15b3c`, class 10 to the print at `0xbfc163b0`), so each node prints one "System option: Audio processor, revision N" line.
- **When the probe runs again.** `0xbfc00f00` runs on every power-on and sets the flag at `0xa0380010` afterwards; `0xbfc01158` runs only while that flag is clear, so it does not follow a power-on probe; `0xbfc011f0` (tune 1) is on a reset-time path that starts at `0xbfc00390` (its entry was not traced); `0xbfc03210` (tune 2) follows the self-test's graphics check (`0xbfc03960`) whenever that returns a value with bit 1 set. The graphics check returns 1 with no graphics board, 0 for a board that passed and became the console, and 2 for a board that answered and failed one of its tests ([graphics page](graphics-gr2.md#the-proms-graphics-power-on-test)). So a power-on with no board, or with one that passes, makes one probe and prints one line; a board that fails its power-on test makes two probes and prints two lines with the same revision.
- **On an Express board** the test that fails when the board never raises HQ2 status bit 2 after the PROM's pixel transfer is the "CPU to bitplanes DMA test", which sums into the check's result. Any other failing sub-test (DAC, VC1, XMAP) does the same. That the second line of a given run comes from this path and not another is **inferred** from the code, not seen in a capture; fixing the failing test removes it.
- **Other readers of SRAM word 1 (`0x1fbe0004`).** None reads the revision. In the PROM only the probe forms the `0xbfbe0000` base (no other `lui` of `0xbfbe`, `0x9fbe` or `0x1fbe`). In the IRIX 5.3 kernel objects there is none in `kernel.o`; the DSP driver's init (`hdsp.o` `hdspinit`, offset `0x0`) reaches the SRAM through its address table (entry at `+48` is `0xbfbe0000`) and touches words 0 and 1 only when the kernel found no PROM audio node: it saves both, writes the patterns `0x555555` and `0xaaaaaa`, checks and restores. With a PROM node it adds an inventory node from the saved revision instead.
- **IRIX prints it once.** `get_dsp_hinv_info` (`kernel.o` `0x4ff4`, called from `0x2770`) walks the PROM's list and keeps the key of the last class 10, type 0 node in `dsp_rev_level`, so a second PROM node changes nothing; `hdspinit` adds one node from it, and the kernel's add routine (`0x256dc`) first calls `find_inventory` with the class, type, controller, unit and state and returns when it finds a match. What `find_inventory` matches on was not read, so that a second kernel node cannot appear is **inferred**.

## What a model needs

- DSP SRAM at `0x1fbe0000` (32K words, 24 bits kept) and the control word `0x1fb801b0`; on the store that releases reset, write word 1 a revision byte with bit 7 clear and word 0 the value 1
  (or 2 when word 2 is zero), synchronously, since the PROM makes a delay call with argument 50 (unit not established). The same minimal model as the R4000 board passes the R3000 PROM. qtest: store `1`, `0xffffffff` to word 0, store `8` to
  `+0x1b0`, read words 0 and 1.
- The revision value: published captures show 3 or 10 on R3000 Indigos (see the [IP12 page](README.md#parts-that-vary-between-boards-settled-as-far-as-software-shows)). The parts lists link 3 to the HAL1 gate array of the first board revision and 10 to AUD1 (**inferred**, [board revisions](board-revisions.md)); what the genuine hardware returns for each is unknown.
  The gate array is an Actel A1020 on this board; those parts are programmed once, so a different value means a different programming of the part, not a runtime setting (**inferred**). Route: a `hinv`
  capture taken together with a read of the board id word `0x1fbd0000`, or an Indigo hardware guide's parts list for each board revision (none held).
- The AD7528 block needs only two byte-wide write-only (or read-back) cells at `+0xd33` and `+0xd37`; no software read was found. A model that ignores them loses nothing the PROM or kernel can see.

## The DSP program against the R4000 board's and the 4D/35 PROM's

Compared word by word on 2026-12-04, with the 396 program words decoded by the shared DSP56300-family disassembler (it reads the DSP56001 program words used here) and the 80 pairs taken as raw words.
[binary, established]

| Image | Program table | Pairs | Result against the Rev C table |
|---|---|---|---|
| PROM 070-8088-003, "SGI Version 4.0.1 Rev C LG1/GR2, Jul 9 1992" (this board) | `0xbfc31140`, 396 words | `0xbfc31770`, 80 pairs | the reference |
| PROM 4.0.1 Rev D, 070-8088-002 | `0xbfc31cf0` | `0xbfc32320` | 0 of 396 words and 0 of 160 pair words differ |
| PROM 4.0.5D, 070-8116-004 (IP20) | `0xbfc43360` | `0xbfc43990` | 0 of 396 and 0 of 160 differ |
| PROM 070-8086-002, "Rev C GR1/GR2/LG1, Feb 14 1992" (4D/35) | `0xbfc33930`, 390 words | `0xbfc33f48` | pairs equal; table differs as below |

The 2224 bytes of table and pairs are the same sequence in Rev C, Rev D and 4.0.5D (sha256 `8f969d80d97b7c0a3a9e477c0b57a9e2ffd65e10af79d8242b6b95b30b70304b`). So the R3000 board's DSP program is the R4000 board's,
and Rev C and Rev D differ only in the host code around it. The 4.0.5G image (070-8116-005) is held (gr2 root firmware/ip20prom-070-8116-005-4.0.5G.bin), and its 2224-byte DSP program equals 4.0.5D's and Rev C's (sha256 prefix `8f969d80`); [the IP20 page](../ip20/audio.md) records its table as identical to 4.0.5D's.

The 4D/35 image's table is the same program minus six words. Its word 15 onward lacks the three port B stores `0x6600`, `0x2600`, `0x6600` that the other three carry between the port C setup and the stores for
register 2, which are one write of zero to HAL1 register 6 (the `sim` register: register field in bits 11:8, write strobe in bit 14, as [the HAL1 page](../../devices/hal1/README.md#how-software-reaches-the-registers)
decodes). The 23 other differing words are absolute program addresses (jump and load operands) each exactly 6 lower, the relocation that six missing words cause; 367 words are equal. The February build therefore
never writes register 6, and the March and July builds do. Why is **unknown**: the register's function is unknown, and a PAL or gate array that needed the zero would be a hardware change in step (inferred only as a
possibility; the board lists show the audio gate array changing later, [board revisions](board-revisions.md)).

## The IRIX 5.3 `hdsp` object, IP12 against IP20

Both objects (IP12boot `hdsp.o` sha256 `5c8067e4...fdd4`, IP20boot `hdsp.o` `37ccd66a...84da`) were disassembled with relocations. [binary, established]

- **Same registers, same order.** The `.data` address table at the head of the object is word for word the same: entries for `+0x180`, `+0x184`, `+0x188`, `+0x18c`, `+0x190`, `+0x198`, `+0x19c`, `+0x1a0`, `+0x1a4`, `+0x1b0`, `+0x1b4` and the SRAM base
  `0xbfbe0000`. The count of each relocation kind per function is equal in all fifteen functions. A symbolic walk that follows loads from that table finds the identical sequence of accesses in the ioctl routine
  (31 accesses) and, once the IP20 object's branch-likely scheduling is allowed for, in the attach routine and the interrupt handler.
- **The `+0x1b0` sequence.** Three stores in the IP12 object, three in the IP20 one, in the same places: `9` at attach (hardware reset held, 32K SRAM) and `9` again in two ioctl cases (the second followed by `us_delay(50)`);
  and `8` on the boot ioctl, stored after the SRAM image is in place and after bit 0 of a flag word at the head of the table is set (the sleeper's wake condition), in the delay slot of the `splhi` call that precedes the sleep.
  The PROM's own stores are `9`, `1` and `8` ([above](#where-the-revision-is-read)).
- **The handshake.** The handler reads `+0x1a0`. Bit 1 (the DSP wrote the transmit word) is cleared by storing `0xfffffffd`; then `+0x198` is read: a value below 30 selects the client whose byte at offset 61 equals it and calls that
  client's handler, a value of 30 or more clears bit 0 of the flag word and wakes the sleeper. Bits 2 and 0 are cleared by read-modify-write. The walk found no access through the table entry for `+0x19c`, so these drivers never store the handshake receive word. Identical in both objects.
- **The vector and mask.** `hdspinit` calls `setlclvector` with vector 12, the handler and a zero argument, then stores `6` to `+0x1a4` (bits 1 and 2 enabled, end of DMA not). Identical.
- **Does it read the revision?** Neither object reads the part. `hdspinit` takes the revision from the kernel's `dsp_rev_level` (the PROM's audio node key, [above](#where-the-revision-is-read)) and adds an inventory node of class 10
  with it, or, when the kernel found no node (the variable is -1), writes `0x555555` and `0xaaaaaa` to SRAM words 0 and 1, reads them back through a 24-bit mask, restores both and clears its "exists" flag on a mismatch.
  `hdspopen` fails with ENODEV (19) when the flag is clear or `dsp_rev_level` is -1, and otherwise never looks at the value.
- **What differs.** Instruction scheduling (the IP12 object has 151 `nop`s, the IP20 object 43 and uses branch-likely forms; text is `0x2200` bytes against `0x20a0`) and the `.bss` base, which moves every offset into
  the client table. No register access, value or order differs. **Established** that the two objects agree in the accesses read; the walk follows table loads only, so a store through a pointer built another way would be missed
  (none was seen in the full listing of the interrupt handler and the init routine, both read to the end).

## Does software behave differently by revision?

No difference was found in anything held. [binary, established for the objects named; nothing else read]

- The kernel's `get_dsp_hinv_info` (`kernel.o 0x4ff4`) sets `dsp_rev_level` to -1, takes the PROM restart block's list head from `0x80000408`, walks it for a node of class 10 and type 0 and keeps its word at offset 16.
  Only `hdspopen` (test against -1) and `hdspinit` (copy into an inventory node) use it. `hinv` prints the value.
- The PROM tests only bit 7 of SRAM word 1 and keeps the low byte; the DSP program passes the byte through. The IRIX microcode (IP20 5.3 and 6.5 copies, [microcode page](../ip20/audio-microcode.md)) reads register 5 once and
  discards it. The IP12 5.3 copy of the microcode was not read.
- The shipped audio diagnostic refuses to run on a revision of 1 or less (a [source] statement on [the HAL1 page](../../devices/hal1/README.md)); 3 and 10 both pass.

## Which board or PROM gives revision 3 and which gives 10

The PROM does not decide: Rev C and Rev D load the identical DSP program, which only passes along what the gate array returns. The board does: see [the board revisions](board-revisions.md). The first assembly (-003) carries the HAL1
part, later ones AUD1, and the R4000 board always AUD1. **Inferred** that revision 3 is HAL1 and 10 is AUD1. A model that offers both values should tie 3 to the -003 board's other early parts (WD33C93A, PROM 070-8088-001) and 10
to the later ones, and keep them independent settings, because the published captures show crossovers the list does not explain.

## The audio sheets, read from the drawing (2026-12-09)

Sheets 19, 13, 21 and 30 to 36 of schematic 032-8044-003 revision C (31 October 1991, a published scan titled "HP-1 Schematic") were viewed as page images, with
the net names and part labels transcribed below. The scan's text layer is unusable, so each item is a reading of the drawing; sheet 29 (the audio power supply) was not read. [public, established
for what the drawing prints; the role of a net inferred from its name is marked]

- **Converters.** Input: two AD7118 audio attenuators (U6 left, U5 right) ahead of one CS5336 delta-sigma A/D converter (U4), with an AD712 op-amp and a PMI SSM-2402 analogue switch (U3) that
  picks line or microphone. Output: a YM3434 digital filter (U17, 16 or 18 bit) feeds an AD1864 dual 18-bit D/A converter (U9), then AD712 and NE5532 stages to the line-out jack. Digital: a
  YM3436 AES/EBU receiver (U21) and a YM3437 transmitter (U27) with a transformer-coupled IEC 958 jack. Headphone and speaker level: one AD7528 dual multiplying D/A (U16) and LM2877 amplifiers.
  The drawing labels every one of these by function, so the earlier "inferred from net names" grade is replaced by established.
- **Left input latch.** The left AD7118 and the select switch are driven by one 74HCT374 latch (U11) whose clock is `AUD.ANIN.LSTB` from the gate array; the right latch (U10) uses `AUD.ANIN.RSTB`. DSP data
  bits 7 to 2 reach the attenuator's six inputs (bit 7 the most significant) and bit 1 and bit 0 of the left latch become `AUD.MIKEIN.SEL` and `AUD.LINEIN.SEL`. That is the layout the diagnostic's
  select-and-gain byte has ([HAL1 page](../../devices/hal1/README.md): select in bits 1:0, gain in 7:2, 1 line and 2 microphone), so the board wiring agrees with the software expectation. Which register index
  pulses which strobe is not on the drawing (**inferred**: 0 left, 1 right, from the diagnostic's use).
- **DSP.** U32, a DSP56001 in the 20 MHz grade (QFP). A note on the sheet says it boots with IRQA low and IRQB high, "normal expanded mode". Its clock input is the net `CLK.20`: sheet 19 divides a 40 MHz
  oscillator (U66) by two in a 74ACT74 stage (U60) and by two again for `CLK.10`, which the INT2 chip uses. The DSP's EXTAL input is fed 20 MHz (CLK.20, sheet 19/35); the internal clock is not verified. Its three static RAMs
  are Sony CXK58258AJ, 32K x 8 (U41 the -30 grade, U31 and U36 the -35), one per byte of the 24-bit data bus, selected by `AUD.CE-` from the HPC1 and read and written by `PBUS.RD-` and `PBUS.WR-`. The DSP's
  address and data buses are the HPC1's peripheral-bus nets (`PBUS.DATA*`, `PBUS.ADDR*`, with `PBUS.BR-` and `PBUS.GNT-` for bus request and grant), and its X/Y pin goes to the HPC1's `/XY` input: the DSP and
  the CPU share the SRAM through the HPC1, as the host window needs.
- **Port B and the gate array.** Port B bits 7:0 are the gate array's 8-bit data lines (`AUD.DSPBD*`), bits 12:8 five address lines (`AUD.DSPBA*`), bit 13 `AUD.DSPBR-` and bit 14 `AUD.DSPBW-`. So the register
  index is wired five bits wide, not four: the programs only ever drive bits 11:8, and whether the gate array decodes the fifth line is unknown. Port B has fifteen pins, so bit 15 does not exist. The six SSI
  pins (`SCK`, `SC2/TXFS`, `SC0/RXCK`, `SC1/RXFS`, `STD`, `SRD`) all go to the gate array and nowhere else, so the sample clock and frame syncs come from it, as the programs' external-clock setting assumes.
- **Gate array.** Actel A1020PL84C (U22, PLCC84, "ACTEL glue logic"). Its other inputs are `DSP.RST-` (from the HPC1), the 22.5792 MHz and 24.576 MHz oscillators (U48 and U47, enable `PU14`), `SCC.CLK` (the
  3.672 MHz serial-controller clock of sheet 19) and the receiver's status nets (`LR`, `LOCK`, `VFL`, `EMP`, `ERR`, `FS0`, `FS1`, `CDO`); it also takes `VID.VSYNC` and `AUD.CKVID` from the backplane connector (sheet 23). Its outputs include
  the two attenuator strobes, the A/D converter's mode and clock nets, the receiver's and transmitter's control nets (`AUD.AESR.*`, `AUD.AEST.*`), the digital filter's three serial nets (`AUD.FIL.BCI`, `SDSY`, `DIN`) and
  **`DSP.IRQB-`** (pin 74, the part's `PRA`), the line that interrupts the DSP. Whether each net is a register bit or a pass-through is not drawn.
- **The CPU interrupt.** `DSP.IRQA-` and `DSP.RST-` come from the HPC1, and the HPC1's CPU interrupt output (`HPC.CPU.INT-`) goes to INT2's `DSPINT\` input (U53 pin 13, sheet 21). So the line the kernel
  takes as vector 12 enters INT2 on its own named input, active low; the pin-to-bit order of INT2 is not printed, and "local 1 bit 4" is the software's expectation ([below](#the-dsp-interrupt)).
- **Revision key.** The drawing has nothing for it beyond the gate array being a programmable Actel part. Which programming reads 3 and which 10 is unknown (final): no shipped binary, published specification or capture decides it, and no hardware measurement is planned.
- **Not read.** The drawing of assembly -006 (032-8044-004) is not held; the R4000 board's audio sheets are not held, so that its port B is wired like this one is **unknown**, though both PROMs load the same DSP program.

## The HPC1 DSP block against the R4000 board's

- **Same registers in both boards' software.** The IRIX 5.3 headers for both boards carry the same names and offsets for `+0x180` to `+0x1b4` and the same bit names for the DMA control, interrupt status and the misc register
  (including the handshake pair `+0x198` and `+0x19c` and status `+0x1a0`); the two `hdsp.o` objects read above make the same accesses. The PROM's table and probe are the same. So software expects the same block. [binary, established]
- **Pre-1.5 HPC1.** No shipped IP12 software reads the revision bits, and the parts lists give every Indigo board the 1.5 part ([board revisions](board-revisions.md)), so no board is known that has a pre-1.5 HPC1 and a DSP. Whether the
  first-generation HPC1 has the handshake registers or the DSP interrupt is **unknown**; no document and no shipped object separates the two.

## The DSP interrupt

[binary, established] The kernel's `setlclvector` (`kernel.o 0x28d8`) takes a vector below 8 to the local 0 mask at `0x1fb801c7` and 8 to 15 to the local 1 mask at `0x1fb801cf`, bit (vector - 8); it enables by ORing the bit and
disables by clearing it, and `hdspinit` registers vector 12. That is bit 4 of local 1 (`LIO_DSP`, `0x10`, the header's `VECTOR_DSP` is 12), with a set mask bit enabling it: the same decode and the same polarity as the R4000 kernel's
`setlclvector` (read in the IP20 5.3 object: local 1 mask at `0x1fb801cf`, `sllv`/`or`). The source of the line (the HPC1's `+0x1a0` and `+0x1a4` block) is the header's statement; the drawing puts the HPC1's CPU interrupt output on INT2's `DSPINT\` input ([above](#the-audio-sheets-read-from-the-drawing-2026-12-09)); the pin-to-bit order is not printed. *[settled-unknown 2026-12-12 (final); route was: the drawing's sheet 21 pin list, the kernel's `setlclvector` and `hdspinit`, the IP20 object's local 1 mask decode, and the header]* Unknown (final): no shipped binary, published specification or capture decides which INT2 status bit `DSPINT\` lands on. No INT2 specification is held, and the bit is visible only in a board's status read with the DSP interrupt raised. No hardware measurement is planned. Also searched: the public MAME IP12 and IP20 drivers (commit 5eb6e822) connect no source to the INT2 local-1 bit that the INT2 model names DSP (bit 4, commented as hpc), and the IP12 driver lists its DSP as unfinished; a peer model's silence is not evidence, and no hardware measurement is planned.

## A board with no audio part, and the Personal IRIS

- The PROM can only report no audio in two ways: SRAM word 0 never becomes 1 or 2 (the DSP never ran or the SRAM is absent), or word 1 has bit 7 set. The kernel then runs its own SRAM pattern test (above).
- Whether a board with the DSP but no gate array reads bit 7 set is **inferred** yes: the only statement is the comment in the public source of the program that the pins float high, and nothing shipped contradicts it. The Personal
  IRIS boards ([board revisions](board-revisions.md#the-personal-iris-boards-id-bit-15-clear)) are the held case: the parts list gives them the DSP, its three RAMs and the oscillators but no gate array and no converters, and
  their PROM carries the six-word-shorter program. So the 4D/35 PROM runs the program on a board whose port B reads float: the probable "no audio" case. The earlier statement that the
  Personal IRIS has no DSP is withdrawn. Whether those boards' port B floats high (and so whether the PROM reports no audio there) is **unknown**; no capture of a 4D/35 start-up is held.

## Still unknown, and what would settle it

- What the genuine gate arrays return as revision 3 and 10, and which assembly gives which. *[settled-unknown 2026-12-12 (final)]* Unknown (final): no shipped binary, published specification or capture decides it, and no hardware measurement is planned. Not run: a catalogue naming the programming of 070-8053-003 and 9700847. Also searched: the Library title search for the Indigo Owner's Guide and for the Personal IRIS guide found no such guide, and the "Indigo" search returned brochures and third-party datasheets with no parts notes, so the parts notes are not held; no hardware measurement is planned.
- Register 6 (`sim`): what it does and why the February PROM did not write it. Route: a HAL1 or AUD1 data sheet or a trace of a board.
- Whether the first-generation HPC1 has the DSP block. Route: the HPC1 specification, or a board with a pre-1.5 part.
- Which INT2 status bit `DSPINT\` is. *[settled-unknown 2026-12-12 (final)]* Unknown (final): no INT2 specification is held, and no hardware measurement is planned.
- Whether the Personal IRIS reports audio and what its word 1 holds. Route: a 4D/35 start-up capture.
- Whether the IP12 5.3 microcode matches the IP20 one. Route: read it from the 5.3 digital-media packages.
