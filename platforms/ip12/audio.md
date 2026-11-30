# R3000 Indigo (IP12): audio

Where the R3000 Indigo's audio hardware sits, how the PROM finds it and where the "Audio processor, revision N" number comes from. The block is the same one the
[R4000 Indigo](../ip20/audio.md) has, so this page records only what was read on this board.

Labels are **established**, **inferred** and **unknown** per [AGENTS.md](../../AGENTS.md). Tags: **[public]** the HP-1 CPU board schematic 032-8044-003 revision C (sheets 29 to 36);
**[binary]** PROM 4.0.1 Rev C (070-8088-xxx, sha256 `00b95651...54c01`; addresses are its own) and the IRIX 5.3 R3000-board kernel (identified in [ip12-binaries.md](../../references/ip12-binaries.md)).
Nothing was measured on a board.

## Which board

Audio is on the CPU board, not on an option board. [public, established] Sheets 29 to 36 draw, on the Indigo CPU board: a DSP56001 (U32, booted in normal expanded mode) with three 32K x 8 static RAMs
(U41, U31, U36, the 24-bit by 32K DSP memory); an Actel A1020 gate array (U22, drawn as "ACTEL glue logic", sheet 36) that carries the converter controls, the digital-audio receiver and
transmitter interface and the crystals' clock selection (22.5792 MHz on U48 and 24.576 MHz on U47); the analogue and digital parts on sheets 30 to 34 (the AD7118 and CS5336 on the input sheet, a YM3434 on the line-out sheet fed by the gate array's `AUD.FIL` signals, a YM3436 and a YM3437 on the digital
interface sheet, AD712 and LM2877 amplifiers, a headphone jack and a mono speaker; what each part does is read from its sheet title and net names, **inferred**); and the
DSP's host interface to the HPC1's peripheral bus (`PBUS.*`, `AUD.CE-`, `DSP.IRQA-` and `DSP.IRQB-`). The IP20 audio pages call the gate array HAL1, a name the R4000 PROM carries in its
configuration node. The IP12 PROM carries no such name, but it loads the same DSP program and reads the same revision key (below), so the gate array's register interface is the one the
[HAL1 page](../../devices/hal1/README.md) describes. That the part is the same silicon is **inferred**: the R4000 pages call theirs a custom gate array and the R3000 schematic draws an Actel A1020.
No earlier audio board exists in what is held; "HAL1 or earlier" is therefore answered for the Indigo CPU board only. The Personal IRIS (id bit 15 clear) has no audio hardware that the PROM or kernel
finds (below).

The headphone gain converters at HPC1 `+0xd30` and `+0xd34` (the fourth block of the serial window) are one AD7528 dual multiplying DAC (U16, sheet 30). [public, established] Its chip select is the net
`SCC.CE3-` (the fourth peripheral-bus chip enable; the two Z85C30 chips use `CE0-` and `CE1-`), its write strobe `SCC.WR-`, its data lines `PBUS.DATA` and its channel-select input `PBUS.ADDR`. The mapping of `+0xd30` to `SCC.CE3-` is **inferred** from the block spacing; no decoder was traced. Its reference inputs are the two `AUD.UBLO` levels and its outputs go through an AD712 and an LM2877 to the headphone jack and speaker. So the block is not a serial chip, and the PROM's
byte stores of zero to `+0xd33` and `+0xd37` (Rev C `0xbfc00554`, `0xbfc00560`) set both channels' codes to zero, which is a mute (**inferred**: the DAC multiplies its reference by the code).
There is no third Z85C30: the `CE2-` block at `+0xd20` has no chip on the Indigo (the schematic ties that `DUART2` interrupt input high), so the PROM's resets there reach nothing.

## Where the revision is read

[binary, established] The PROM's audio probe is the routine at `0xbfc02440` (Rev C). It does not read an HPC1 register for the revision. It runs this sequence:

1. Store `1` to the HPC1 DSP control word at physical `0x1fb801b0` (DSP held in reset), then `0xffffffff` to DSP SRAM word 0 (`0x1fbe0000`).
2. Read the environment variable `volume` (string at `0xbfc319f0`) into SRAM word 2, zero for the probe-only call, and the tune number into word 3.
3. Copy a 1584-byte table (396 words) from `0xbfc31140` to DSP memory at `0x1fbe8000` onward, then 80 pairs of words (640 bytes at `0xbfc31770`): the first word of each pair continues after the table (`0x1fbe8630` onward) and the
   second goes to the same offset plus `0x10000`. These 2224 bytes are the DSP program.
4. Store `8` to `0x1fb801b0` (reset released) and wait 50 microseconds.
5. Read SRAM word 0 masked to 24 bits. If it is 1 or 2, read word 1 (`0x1fbe0004`). If bit 7 of word 1 is clear, the audio part is present and the revision is the low byte of word 1.
   The routine then creates an inventory node of class 10 with that byte as its key (`0xbfc119a0`, arguments 10, 0, 0, 0, key). Anything else means no audio.

The DSP program is what reads the gate array: it pulses the converter-control registers and reads register index 5 of the part, then publishes that byte in SRAM word 1, as the
[R4000 page](../ip20/audio.md#what-the-prom-does) decodes. So the revision key is a register of the gate array read by the DSP through port B, and the host only sees it in SRAM word 1 at `0x1fbe0004`.
The Rev C table is byte for byte the table in both held R4000 PROMs (4.0.5D at image offset `0x43360`, 4.0.5G at `0x46480`; sha256 of the 2224 bytes starts `8f969d80`), and Rev D carries the same bytes
(offset `0x31cf0`). The 4.0.1 PROM for the 4D/35 (070-8086-002) uses a different table (390 words at `0xbfc33930`, the same 80 pairs layout at `0xbfc33f48`) that was not decoded.

The probe has four call sites, none conditional on the board id: `0xbfc00f00` (power-on, tune 0), `0xbfc01158` (probe only), `0xbfc011f0` (tune 1) and `0xbfc03210` (tune 2, only when a self-test status bit 1 is set; that status is the graphics check's, [below](#why-the-audio-processor-line-can-print-twice)).
A Personal IRIS, which has no DSP, leaves word 0 at `0xffffffff` and gets no audio node. The start-up banner prints the node as `System option: Audio processor, revision %d` (string `0xbfc34dc0`, printed from the node's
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
  (or 2 when word 2 is zero), synchronously, since the PROM waits 50 microseconds. The same minimal model as the R4000 board passes the R3000 PROM. qtest: store `1`, `0xffffffff` to word 0, store `8` to
  `+0x1b0`, read words 0 and 1.
- The revision value: published captures show 3 or 10 on R3000 Indigos (see the [IP12 page](README.md#parts-that-vary-between-boards-settled-as-far-as-software-shows)). Which board revision gives which is **unknown**.
  The gate array is an Actel A1020 on this board; those parts are programmed once, so a different value means a different programming of the part, not a runtime setting (**inferred**). Route: a `hinv`
  capture taken together with a read of the board id word `0x1fbd0000`, or an Indigo hardware guide's parts list for each board revision (none held).
- The AD7528 block needs only two byte-wide write-only (or read-back) cells at `+0xd33` and `+0xd37`; no software read was found. A model that ignores them loses nothing the PROM or kernel can see.
