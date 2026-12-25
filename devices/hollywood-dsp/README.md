# SGI Hollywood DSP audio block (HPC-attached 56000-family DSP)

Also known as: Hollywood, HDSP (Indigo), the Indigo DSP audio system, the audio processor of the IP12 and IP20 Indigo, the HPC1/HPC1.5 DSP block, `hinv` audio class "Indigo DSP system" (type 0), the `hdsp` driver. The audio gate array the DSP drives is [HAL1](../hal1/README.md), the PROM's name for it (QEMU manual page `docs/system/mips/sgi/hardware/hal1.rst` on `sgi-origami`). "HPC0" below is the shipped headers' name for the first HPC on the board (physical `0x1fb80000`); the [HPC1](../hpc1/README.md) and [IP20 audio](../../platforms/ip20/audio.md) pages call the same chip HPC1 and use the same offsets.

Not the Sonic Solutions HDSP PCI audio card (PCI 1263:05DC), which is a different product; its driver interface is summarised in the section "The shipped programmer interface" below.

Scope: the audio subsystem of the first-generation Indigo workstations, a Motorola 56000-family DSP whose host interface, DMA engine,
interrupt logic and SRAM live inside the first-generation peripheral controller (HPC1 and HPC1.5), not behind a PCI or GIO device of
its own. This page records where the block sits, which registers the host uses, how the host and the DSP talk, and what is not known.
The software that drives it, its ioctl surface and ring-buffer protocol are in kudzu (`docs/hollywood-dsp-driver.md` there). Labels as in
[AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**; a fact read only from driver or header code is **established**.
Behaviour read from the held driver, microcode and diagnostics is on [the IP20 audio page](../../platforms/ip20/audio.md), [the ring protocol](../../platforms/ip20/audio-rings.md) and
[the microcode page](../../platforms/ip20/audio-microcode.md); where they are more specific than the grades here, they win.

## Short answers (IRIX hdsp driver and the boot)

Also called: HDSP (Indigo), the HPC1 DSP block, the audio processor of the IP12 and IP20 Indigo. Details and instruction addresses: [the IP20
audio page](../../platforms/ip20/audio.md#irix-hdsp-driver-and-dsploader).

- **What the driver waits for after loading microcode.** The audio loader's first control call stores 9 to `+0x1b0` (reset), waits 50 microseconds, fills the first six
  SRAM words (command-ring address and size, reply-ring address and size) and word `0x18`, stores 8 to `+0x1b0` (run) and then sleeps in the
  kernel until the DSP interrupt arrives. It reads no SRAM word and polls no register while it waits. The interrupt handler reads `+0x198`: a value of 30 or more is the "DSP is
  up" word that wakes the sleeper; a smaller value is a ring id. **Established** (5.3 and 6.5 driver objects).
- **Timeout.** None. The wait is an untimed sleep at a priority a signal does not break, so a model cannot let it expire: without the interrupt the loader, and with it the
  boot at the audio start-up script, wait forever. **Established.**
- **Smallest DSP-side response that lets it proceed.** After the run store, set DSP-to-host handshake word `+0x198` to a value of 30 or more (the shipped microcode writes `0xffff`
  as its first act) and raise host interrupt status bit 1 at `+0x1a0` with the DSP interrupt unmasked (the driver stores 6 to the mask at `+0x1a4`). The driver then clears bit 1 itself. The interrupt is INT2 local 1 bit 4. This is the microcode's first act, decoded but not run, so it is a stand-in (inferred), not DSP behaviour: the command ring is never answered, so any client that sets an audio parameter then blocks.
- **Does a normal boot need it?** No, if the PROM presents no audio node: the driver refuses to open (`ENODEV`), the loader prints one console line and exits, the boot continues and `hinv` shows no audio. On that path the driver first runs a pattern test on SRAM words 0 and 1 (`0x555555`, `0xaaaaaa`) and then marks itself absent ([IP20 audio page](../../platforms/ip20/audio.md#what-hdspo-does-53)). If the PROM presents the node but the DSP never
  answers, the boot hangs at the audio start-up script. **Established** (5.3 objects).
- **A second reader of the revision word (SRAM word 1)?** None: the PROM probe is the only reader; the kernel takes the revision from the PROM's saved inventory node. **Established** for the objects read. The word's writer is the DSP program the PROM loads, which puts the gate array's revision there (**established**); that bit 7 reads set when no audio part answers is **inferred** ([HAL1 page](../hal1/README.md#common-questions-answered)).
- **Pre-1.5 HPC1 and IP12.** The IP12 headers and `hdsp` object touch the same registers as the IP20's; whether the first-generation part has the `+0x198`/`+0x1a0` pair and the DSP interrupt is
  **unknown** (no board is known with such a part and a DSP). See [IP12 audio](../../platforms/ip12/audio.md#the-hpc1-dsp-block-against-the-r4000-boards).

## Evidence and its limits

- The driver object for this block **is held**, which an earlier revision of this page denied: IRIX 5.3 `usr/cpu/sysgen/IP20boot/hdsp.o` and `IP12boot/hdsp.o`, and in IRIX 6.5 the IP20 `indigo_dd.o` (no `hdsp` object exists in the 6.5 IP20 or IP22 directories).
  The register accesses it makes, the microcode loader and the wait for the DSP are on [the IP20 audio page](../../platforms/ip20/audio.md#irix-hdsp-driver-and-dsploader). The 6.5.22 configuration trees for IP27, IP30 and IP35 carry the
  `master.d/hdsp` entry, which says only: character device, prefix `hdsp`, major 53, comment "Hollywood DSP". **Established**
  (read in full).
- The register facts below started from three shipped developer headers (the IP20 board header, the controller header and the driver's
  private header) and one public emulator source file for the controller (cited below without the project name, as the repository rules
  require). A fact that only a header or the emulator states is **inferred**. The held binaries now confirm part of the table at instruction
  addresses, and the Label column says which rows: the 5.3 `hdsp.o` touches only `+0x198`, `+0x1a0`, `+0x1a4` and `+0x1b0`
  ([addresses](../../platforms/ip20/audio.md#what-hdspo-does-53)); the Diagnostics 5.2 `ide.IP20` image drives the DMA registers `+0x180` to `+0x190`
  ([addresses](../../platforms/ip20/audio.md#hpc1-dsp-registers-what-the-diagnostics-add)); the shipped microcode `hdsp.lod` programs the DSP-side mirror
  ([addresses](../../platforms/ip20/audio-microcode.md#the-hpc1-interface-as-the-dsp-programs-use-it)). Those are software expectations: what the programs need, not a measurement.
- A public NetBSD driver for this block exists: `haud` (`sys/arch/sgimips/hpc/haud.c` and `haudreg.h`, revision 1.1 of 2026-06-11; every register constant's use, the probe, the boot routine and the interrupt handler were read). It uses the register numbers of the table below, writes a 24-bit value to SRAM word 0 after a reset and requires the same value back, and starts the DSP with the same reset, fill and run steps as the IRIX loader: store 9, wait 100 microseconds, load the image into SRAM (one 24-bit word per 32-bit slot) and fill the first six words with the command and reply ring addresses and sizes, clear the status, store 6 to the mask, store 8. It then waits for the DSP interrupt, but gives up after 10 ms where the IRIX loader waits without a limit; its handler stores 0 to the whole status register and reads `+0x198`, where the first value after boot is `0xffff`. It never touches the DMA registers, the counter or the burst register. **Established**: a public driver, not a hardware measurement, and whether its author ran it on an Indigo is not stated.
- Published SGI owner and hardware guides: searched again in the Library on 2026-12-17. No HPC1 or HPC1.5 specification and no Indigo hardware guide is held.
  The Indigo workstation owner's guide (007-9065-050) and the HPC3 specification were read for the DSP and the folded mode and say nothing about either. No Indigo hardware guide is held, so this stays open (open question 7 in [the questions file](../../questions/README.md)).

## Which machines carry it

| Item | Finding | Label |
|---|---|---|
| Indigo, R3000 (board IP12) | A DSP56001 (U32) at 20 MHz (40 MHz oscillator divided by two) with three 32K x 8 SRAM chips forming 32K x 24 bits, drawn on the CPU board's sheets 29 to 36 ([IP12 audio](../../platforms/ip12/audio.md), [HAL1 page](../hal1/README.md#common-questions-answered)). The DSP register block at HPC0 offset `+0x180` is named by the IP20 header and the IP12 `hdsp` object touches the same offsets. | **established** (board schematic) for the parts and clock; **inferred** for the register block on this board |
| Indigo, R4000/R4400 (board IP20) | The IP20 board header lists the DSP register addresses, its interrupt bit and vector, and the DSP-memory window. The kernel board code calls the VME-based board variant "V50" and says it has no audio; it decides that by the PROM presenting no audio node ([IP20 audio](../../platforms/ip20/audio.md#does-every-ip20-board-carry-the-dsp)). | **inferred** (header names the registers); **established** for the V50 rule, hardware difference **unknown** |
| Inventory class | `hinv`'s audio class has type 0 for "Indigo DSP system"; `sbin/hinv` prints `Iris Audio Processor: revision %d` for it. | **established** (hinv binary, see [audio-drivers.md](../../software/kernel/audio-drivers.md); header comment for the product name) |
| Indy, Indigo2, Power Indigo2 (IP22, IP26, IP28) | The IP22 and IP26 board headers mention no DSP; these machines use the HAL2 audio chip (inventory type 3). | **inferred** (absence in headers; not proven by a binary) |
| Octane, O2, Origin, Onyx2, Origin 300 | None. Their audio drivers are RAD, A3 (MACE), MAD, USB, EMU; see [audio-drivers.md](../../software/kernel/audio-drivers.md). | **established** for the objects held |

Whether the 6.5.22 or 6.5.30 kernel ever ran this driver on IP12 or IP20 hardware is **unknown**. The 6.5.22 IP20
installation kernel (`6.5.22/miniroot/unix.IP20` in the reference root) does link it: its symbol table defines `hdspintr`
(`0x114` bytes), `dsp_probe`, `dsp_init`, `dsp_activate` and `dsp_rev_level`, while the 6.5.22 IP22 and IP26 kernels hold no
`hdsp` symbol. **Established.** The 6.5.30 media ship no IP12 or IP20 kernel (the miniroot holds IP27, IP30, IP32
and IP35 only) and neither release ships an IP12 one. The emulator's source comments mention IRIX 4.0.5 and 5.3 as the
releases used on IP12.

## Where it sits

The DSP is a bus master and a slave of HPC0, the primary controller. HPC0 is at physical `0x1fb80000` (the IP20 header names the HPC ID
words for HPC0 to HPC3 at `0x1fb80000`, `0x1fb00000`, `0x1f980000`, `0x1f900000`); only HPC0 hosts the DSP. **Inferred** (header).

- Host registers: HPC0 `+0x180` to `+0x1b7`, 32-bit word slots with 16-bit or narrower data in the low bits. The interrupt controller
  (INT2) sits in the same HPC window at `+0x1c0` and the serial-memory and LED control at `+0x1bc`, so the DSP block is wedged between
  the SCSI/parallel blocks below it and INT2 above it. **Inferred.**
- DSP SRAM: physical `0x1fbe0000`, 24 bits by 32K words, each 24-bit word in its own 32-bit slot, so the window is 128 KB and ends where
  the boot PROM begins at `0x1fc00000`. A control bit selects 8K or 32K of SRAM (below); every held store that runs the DSP sets that bit, and what 8K does to the window is **unknown**; the HPC1 specification (not held) or a test on a physical Indigo would settle it. The top byte of each slot is outside the contract: the diagnostic masks its readback to 24 bits ([IP20 audio page](../../platforms/ip20/audio.md#hpc1-dsp-registers-what-the-diagnostics-add)), that it reads zero is **inferred** ([HPC1 page](../hpc1/README.md)), and what a store to it does is **unknown**; the HPC1 specification (not held) or a test on a physical Indigo would settle it. **Inferred** (header and emulator agree).
- DSP side: the DSP sees the same registers as memory-mapped words near the top of its Y space (table below), the SRAM at the upper half
  of its 64K-word space (the driver's private header gives the SRAM size as a 32768-word floor and a 65536-word ceiling in DSP words; the 5.3 loader's placement rule puts Y address `0x8000` at SRAM word 0, **established** on the [IP20 audio page](../../platforms/ip20/audio.md#what-runs-at-boot)),
  and an on-chip serial port. The serial port, with port B, goes only to the HAL1 gate array; the converters and AES transceivers sit behind HAL1. For the R3000 board this is read from the board schematic ([HAL1 page](../hal1/README.md#common-questions-answered), row on sheets 29 to 36), **established** for that board. The R4000 board's converters are **unknown**; settled by its schematic (not held). **Inferred** for the layout.
- Peripheral bus: the DSP can also reach the HPC peripheral bus (20-bit address, 16-bit data), which holds the boot PROM, the serial
  controllers, the real-time clock and, per the emulator source, left and right headphone gain converters at HPC0 `+0xd30` and `+0xd34` (the DSP's `y:$fffc` and `y:$fffd`), one AD7528 dual DAC on the R3000 board
  (**established**, schematic sheet 30, [IP12 audio](../../platforms/ip12/audio.md)). On the R4000 board the PROM clears both words and the microcode writes both converters (**established**, [IP20 audio](../../platforms/ip20/audio.md)); the part is not named there, so the AD7528 is **inferred**.

## Host-side register table (HPC0 base `0x1fb80000`)

All offsets are from the HPC0 base; widths are the valid bits of the 32-bit slot. The names are the ones the shipped headers use.

| Offset | Name | Width | Meaning | Label |
|---|---|---|---|---|
| `+0x180` | DMA word count | 16 | Number of SRAM words to move in one DMA run. | established (diagnostics image stores 0x30; the DSP microcode never exceeds 1024) |
| `+0x184` | GIO address, low half | 16 | Low 16 bits of the main-memory-side byte address of the DMA. | established (diagnostics image) |
| `+0x188` | GIO address, high half | 12 | Next 12 bits of the same address, 28 bits in all; the diagnostic masks to `0xfff`, the register's own width is not shown. | established (diagnostics image); width inferred |
| `+0x18c` | Peripheral-bus address | 16 | SRAM word address on the DSP side of the DMA, counted in the DSP's Y-space view. | established (diagnostics image stores `0xc030`) |
| `+0x190` | DMA control | 3 used | Bit 0 starts the run; bit 1 selects direction (0 is main memory to DSP; the public NetBSD header's comment says the opposite but its name for the bit contradicts the comment, no code uses it, and the microcode and diagnostics stores of 1 and 3 fit the reading here); bit 2 selects folded mode (1) or normal mode (0). The header comment says "2 bit" but defines three bits: **conflict**, bit 2 is trusted because the driver's ring types use a folded mode. No program sets bit 2: the diagnostics store 1 and 3, as does the microcode. Whether bit 0 clears itself when the run ends is **unknown**, and the HPC1 specification (not held) would settle it: every program writes it afresh and waits on status bit 0 ([microcode page](../../platforms/ip20/audio-microcode.md#the-hpc1-interface-as-the-dsp-programs-use-it)). | established for bits 0 and 1 (diagnostics image `+0x190` stores 1 and 3); inferred for bit 2 |
| `+0x194` | Counter | 24, read-only | A free counter. The driver's register list omits it. The R3000 board's kernel reads it as a cycle counter ([IP12 platform page](../../platforms/ip12/README.md)); a public diagnostic's comment calls it the GIO bus clock ([HPC1 page](../hpc1/README.md)). The rate and the reset value are unknown. | established for the kernel's accesses (binary); that it counts the GIO clock is inferred; rate and reset unknown |
| `+0x198` | Handshake transmit | 16 | The word the DSP writes for the host; a DSP write raises interrupt source 2. Unknown: what a host store does. No held code makes one, and no held source settles it; the HPC1 specification (not held) or a test on a physical Indigo would. | established (5.3 `hdsp.o` reads it once per interrupt; the diagnostics image reads it) |
| `+0x19c` | Handshake receive | 16 | The word the host writes for the DSP; a DSP read of it raises interrupt source 4. | established (diagnostics image stores it; `hdsp.o` never does) |
| `+0x1a0` | CPU interrupt status | 3 | One bit per source: 1 end of DMA, 2 DSP wrote the transmit word, 4 DSP read the receive word. Software clears a bit by storing 0 to the register (the diagnostics, the public NetBSD driver), by storing the value read with that bit cleared (6.5), or by storing all ones but that bit (5.3 `hdsp.o`); a bit stays set until then. The 5.3 store only works if a stored 1 leaves a bit alone, so write-zero-to-clear is **inferred** ([IP20 audio](../../platforms/ip20/audio.md)); the other behaviour, a plain read-write bit, is not excluded by the 6.5 and diagnostic stores. | established (diagnostics image at `0x8851f1d0` and `0x8851f328`; 5.3 `hdsp.o` `hdspintr`); the register's hardware clear rule unknown, settled by the HPC1.5 specification or a store of 1 to a set bit on an Indigo |
| `+0x1a4` | CPU interrupt mask | 3 | Same three bits; 1 enables the source. Both IRIX drivers store 6 (see [the audio page](../../platforms/ip20/audio.md#what-hdspo-does-53)). | established |
| `+0x1b0` | Miscellaneous control and status | 8 | Bit 0 hard-resets the DSP; bit 1 forces the DSP's IRQA input at the polarity in bit 2 (1 is high); bit 3 selects 32K (1) or 8K (0) of SRAM; bits 6:4 select how a narrow peripheral-bus read is widened to 32 bits (`0x70` 8-bit signed, `0x60` 16-bit signed, `0x40` 24-bit signed, `0` unsigned). Bit 7 has no stated meaning in any held source: **unknown**, and the HPC1 specification (not held) would settle it. | established for the stores (9 and 8 in `hdsp.o`, PROM and diagnostics 1, 9, 8, `0x48`; the microcode, through its own copy of the register, stores 8 and `0x48`, never bit 0); the bit meanings are header text, inferred |
| `+0x1b4` | Burst control | 16 | The DMA "ballistics" register: burst length and spacing of the DMA on the GIO bus. Field layout not stated. | inferred (fields unknown) |

HPC0 also has a byte-wide endian register at `+0xc3` (big-endian CPU) with a DSP-little-endian bit (`0x10`) and a two-bit revision field in
bits 7:6, value 1 for the HPC1.5. **Inferred** (IP20 header). Whether the HPC1 (first generation, IP12) has the endian register at all is
**unknown**.

Agreement check, afterwards: the emulator source lists the same twelve host addresses with the same names, and in addition the DSP-side
mirror (Y-space words, 16 bits): `0xffe0` word count, `0xffe1`/`0xffe2` GIO address halves, `0xffe3` peripheral-bus address, `0xffe4` DMA
control, `0xffe6`/`0xffe7` handshake transmit and receive, `0xffe8` interrupt status, `0xffe9` interrupt mask, `0xffea` interrupt
configuration, `0xffeb` interrupt polarity, `0xffec` miscellaneous, `0xffed` burst control, and `0xfffc`/`0xfffd` the left and right headphone
converters. The DSP-side addresses are not an emulator-only fact: the shipped microcode and diagnostics use them, and [the microcode page](../../platforms/ip20/audio-microcode.md#the-hpc1-interface-as-the-dsp-programs-use-it) grades each (the address and use are **established** for `0xffe0` to `0xffe9`, `0xffec` and `0xffed`, though the fields of `0xffed` are **unknown**; `0xfffc` and `0xfffd` are on [the ring page](../../platforms/ip20/audio-rings.md)). That page also lists two registers the host table above lacks, interrupt configuration (`0xffea`, host `+0x1a8`) and interrupt polarity (`0xffeb`, host `+0x1ac`), which no shipped IRIX header names; their bits are **inferred** or **unknown** there. The held programs store `0x61` or `0x3e1` to the configuration, and nothing reads it back ([microcode page](../../platforms/ip20/audio-microcode.md#the-hpc1-interface-as-the-dsp-programs-use-it)).

## DMA

- Direction and mode: one DMA engine, one run at a time, moving SRAM words between the DSP's SRAM and main memory over the GIO bus.
  Normal mode moves one 24-bit DSP word per 32-bit memory word; folded mode pairs two DSP words with one memory word (the driver's ring-buffer
  types are "folded" and "unfolded", with a separate sign-extension bit). **Inferred.** How two 24-bit words fold into 32 bits (which bits
  survive) is **unknown**: no shipped program sets the folded bit ([microcode page](../../platforms/ip20/audio-microcode.md#folded-dma-mode-and-the-unexplained-hpc1-bits)).
  Would be settled by the HPC1 specification, or a DMA with bit 2 set from a known SRAM pattern on an Indigo.
- Completion: the end-of-DMA interrupt source (bit 1 of status and mask). No chaining; each run is started by software. **Inferred**
  (no descriptor registers exist in the list).
- The 5.3 `hdsp.o` never touches the DMA registers `+0x180` to `+0x194`, `+0x19c` or `+0x1b4` (complete scan, **established** as an absence,
  [IP20 audio page](../../platforms/ip20/audio.md#what-hdspo-does-53)): the DSP microcode programs the DMA through its own mirror of the registers.
  The host-side order the IDE diagnostic uses is count, address low, address high, SRAM address, then the control word with bit 0 set
  (**established**, diagnostics image); the DSP-side use of the registers is on [the microcode page](../../platforms/ip20/audio-microcode.md#the-hpc1-interface-as-the-dsp-programs-use-it).
  Whether the hardware needs any order is **unknown**.

## Interrupts

- The DSP block's three sources are merged by the HPC and arrive at INT2 as the "DSP interrupt" bit `0x10` of local-I/O status register 1
  (mask bit the same); the IP20 header gives it local vector slot 12, and the 5.3 driver hooks its handler there with `setlclvector(12, ...)` ([IP20 audio page](../../platforms/ip20/audio.md#what-hdspo-does-53)), **established**. The merge of the three sources is **inferred**. Register 1 feeds CPU cause bit 11 (IP3); the
  routing and the register's other bits are on [the IP20 interrupt page](../../platforms/ip20/interrupts.md#local-1-status-0x1fb801cb-mask-0x1fb801cf).
- The driver's private header defines the mask bits the driver programs: end of DMA, DSP wrote transmit, DSP read receive.
  **Inferred.**

## Host-to-DSP protocol (what the headers imply)

- Two mailbox words (handshake transmit and receive) carry commands and replies; the driver keeps two ring buffers in main memory for
  them: a command ring the host fills for the DSP, and a reply ring the DSP fills for the host. The header limits them to 300 and 20 locations (named
  command and reply buffer sizes). The 5.3 and 6.5 drivers create them one location larger, 301 and 21 words ([ring page](../../platforms/ip20/audio-rings.md#rings-and-their-ids)). **Established** for direction and size; the word framing is on the ring page.
- Five DSP commands are numbered: create a host ring buffer (1), acquire a sample ring buffer (4), free it (5), change a sample ring
  buffer (6), change the audio parameters (7). Numbers 2 and 3 are unused in the header. **Inferred** (header only; wire format **unknown**).
- Shared SRAM words the host reads or writes at fixed word offsets: a monitor pass-through enable at 24, error flags at 28 (per-ring),
  error types at 32, error lengths at 36, error locations at 40, and left and right monitor attenuation at 48 and 49. Units are
  presumably DSP words. **Inferred.**
- DSP state machine in the driver: reset with no microcode, initialising (microcode loading), running. The microcode reaches the DSP by
  word-by-word stores through the SRAM window: the loader `dsploader` stores each 24-bit word to the mapped window, then asks the driver to
  reset and run the DSP (**established** for the 5.3 object, [IP20 audio page](../../platforms/ip20/audio.md#what-runs-at-boot)). The image is
  `hdsp.lod`, held in the 5.3 and 6.5 `dmedia_eoe` audio packages and decoded on [the microcode page](../../platforms/ip20/audio-microcode.md). The wire format of the
  command and reply rings is on [the ring page](../../platforms/ip20/audio-rings.md).

## What the DSP does for audio (inferred)

The driver's old-style parameter table (recovered in kudzu's page from the shared audio object, which kept the old table) lists what the
host can set: input source (line, microphone, digital), left and right input attenuation, input and output sample rate (48000 Hz
default), left and right output gain, monitor control, speaker mute, a system channel mode, a microphone mode, and a digital-input rate.
That is the user-visible hardware: stereo line and microphone in, digital in (S/PDIF-class, rate read from the stream), stereo out, a
headphone/speaker mute and gain. The converters themselves, the digital receiver and how the DSP feeds them are **unknown**.

## The shipped programmer interface (`hdsp.h`, `hdsp_kern.h`)

Also searched as: Sonic HDSP driver interface, `sys/hdsp.h`, `sys/hdsp_kern.h`, HDSP ioctl numbers. Read in full from the IRIX 6.5
base-set developer headers (`hdsp.h` revision 1.87, 668 lines; `hdsp_kern.h`, 183 lines). **Established** as header content (established of the driver, not a hardware fact). These two headers belong to this SGI audio framework, not to the Sonic Solutions PCI card:
they say nothing about PCI, base address registers, a memory-map offset or an i960 messaging unit. Where the Sonic card's own driver
(a different object, `sonic_HDSP_.o`) is read, it is in the stonewire repository's Sonic HDSP kernel interface page. Its headline results,
**established** there from the IP30 object: ioctl requests with a nonzero low nibble go to a DMA-map handler (1 create, 2 release, 3 add
buffer, 4 remove, 5 dump, 6 drain), `0x10` returns system time, `0x20` and `0x40` turn driver messages on and off; the memory-map offsets
are `0xA2000000` (a 0x40F8000-byte window on the first BAR window, so the card's BAR must be at least 128 MiB), `0x01000000` (accepted, maps
nothing) and `0x08000000` (a 16 KiB shared address table); the driver touches no message-unit register and its interrupt handler is empty.

**Control requests** (the second argument of `ioctl`, case numbers of the driver's switch):

| Number | Name | Number | Name |
|---|---|---|---|
| 0 | `HDSP_RESET` | 15 | `HDSP_GET_MINMAX` |
| 1 | `HDSP_ACTIVATE` | 16 | `HDSP_GET_NAME` |
| 2 | `HDSP_FIND_MINOR` | 17 | `HDSP_GET_DEFAULT` |
| 3 | `HDSP_ACQUIRE_AUDIO_RB` | 18 | `HDSP_ACQUIRE_DIRECT_AUDIO_RB` |
| 4 | `HDSP_SET_AUDIO_PARMS` (old style) | 19 | `HDSP_GET_RB_USTMSC` |
| 5 | `HDSP_GET_AUDIO_PARMS` (old style) | 20 | `HDSP_GET_RESOURCE` |
| 6 | `HDSP_GET_HRBSTATUS` | 21 | `HDSP_SET_DEVICE` |
| 7 | `HDSP_SET_HRBSTATUS` | 22 | `HDSP_CONNECT` |
| 8 | `HDSP_SET_RB_INFO` | 23 | `HDSP_DISCONNECT` |
| 9 | `HDSP_GET_ALL_RB_INFO` | 24 | `HDSP_SET_PARAMS` (new style) |
| 10 | `HDSP_SET_RB_TYPE` | 25 | `HDSP_GET_PARAMS` (new style) |
| 11 | `HDSP_GET_RB_MSC` | 26 | `HDSP_QUERY_VALUES` |
| 12 | `HDSP_FLUSH` | 27 | `HDSP_GET_PARAM_INFO` |
| 13 | `HDSP_PORTCTRL` | 28 | `HDSP_GET_RES_BY_NAME` |
| 14 | `HDSP_QUERYPARAMS` | 29 | `HDSP_SET_RB_FORMAT` |

Event requests: 101 get, 102 put, 103 peek, 104 check; 110 allocate queue, 111 dump, 112 set source mask, 113 unset source mask, 116
flush, 117 get info, 118 pending (numbers 105 to 109, 114 and 115 are unassigned). Return codes: -1 queue empty, -2 queue full. On the
IP20 driver only requests 0 to 17 are dispatched (the 18-entry table on [the IP20 audio page](../../platforms/ip20/audio.md)); later numbers
belong to the 6.5 framework.

**Structures** (all fields as named in the header): the ring-buffer header is four ints (head, tail, interrupt request, fill point); the
acquire request carries a location count and a direction byte; the set-info request a 20-byte name and an AL version; the get-info reply the
name, owner process id, type, internal id, version, error count, channel count, head, tail and location count; the status reply an error
count, error type, length, and a two-word 48-bit start location; the media-stamp reply a 64-bit stream counter, head, tail and a 64-bit
unadjusted system time; parameter info a resource, parameter, value type, element type, two maximum element counts, a 32-byte name, initial,
minimum, maximum and delta values, a special-values mask, an operations mask and 15 spare words; the value union is a 64-bit integer, a
pointer or an int. A parameter message for the old-style calls is an int array: length, then subcode and value pairs.

**Parameter and type spaces.** Old-style parameters are small numbers (input source 0, input attenuation 1 and 2, input rate 3, output rate 4,
speaker gains 5 and 6, input and output ring counts 7 and 8, monitor control 12, monitor attenuations 13 and 14, and so on to 21 for lock
state). New-style parameters are numbered under bit 28 (`0x10000000`) and resource types under bit 29 (`0x20000000`); the type list names
subsystems for the Indigo DSP generation, the RAD, A1, A2, A3 and DIVO audio hardware, so the framework is shared across audio
hardware generations. Ring-buffer flags: to-MIPS 0, from-MIPS 1, folded 2, sign extension 4, plus kernel-only user-space 8, split 0x10, no-defer
0x20, master 0x40, direct 0x80, dormant 0x100. Maximum ring buffer length is 4096 x 400 bytes.

**Kernel-private header.** The Hollywood DSP driver record holds pointers to the HPC register slots named above (transfer count, GIO
address low and high, peripheral-bus address, DMA control, handshake send and receive, interrupt status and mask, miscellaneous control, burst
control, DSP memory), two command ring pointers and the audio parameters. Limits: DSP memory 32768 to 65536 words, 30 ring buffers, 12
clients; command ring 300 and reply ring 20 entries. States: reset 0, initializing 1, running 2. Interrupt mask bits: end of DMA 1,
handshake send 2, handshake receive 4. Shared-memory word offsets: monitor flag 24, ring error flags 28, error types 32, lengths 36,
locations 40, left and right monitor attenuation 48 and 49. DSP commands: create ring 1, acquire sample ring 4, free 5, change 6, change
audio parameters 7.

## Reset values

Unknown: no document held states the reset value of any host register or of the DSP-side SRAM; would be settled by the HPC1 and HPC1.5 specifications (not held: the Library search of 2026-12-13 for the part and the register names finds only the Challenge S owner's guide, which does not describe this block) or by a read of the block before first write. Unknown: whether a host store that leaves bit 0 of `+0x1b0` clear, when it was already clear, restarts the DSP. Every held host release is a change from set to clear (the DSP's own stores of 8 and `0x48` while it runs evidently expect no restart); no held source settles it, and the HPC1 specification (not held) or a test on a physical Indigo would. Established: the IRIX loader does not rely on a reset state; it stores 9 to the miscellaneous register (hard reset), waits 50 microseconds and fills SRAM before releasing the DSP (see [short answers](#short-answers-irix-hdsp-driver-and-the-boot)).

## Byte order

Inferred (IP20 header): the byte-wide endian register at HPC0 `+0xc3` has a DSP-little-endian bit (`0x10`); the DSP side is word-oriented (24-bit words, one per 32-bit slot) so the question is how narrow peripheral-bus reads are widened, which bits 6:4 of the miscellaneous register select (see [the register table](#host-side-register-table-hpc0-base-0x1fb80000)). How the folded mode packs two DSP words into one memory word is unknown (open question 3).

## Error behaviour

Inferred (driver header): errors the DSP detects are reported through shared SRAM words, not interrupts: per-ring error flags at word 28, error types at 32, lengths at 36 and locations at 40 ([protocol](#host-to-dsp-protocol-what-the-headers-imply)). Unknown: what the HPC does on a DMA error or a bus error during a run, and whether the interrupt status bits are cleared by a write or a read at the hardware level. The driver's handler and the diagnostics only show that software clears a bit by storing 0 or a read-modify-write ([register table](#host-side-register-table-hpc0-base-0x1fb80000)); neither drives a DMA or bus error. Would be settled by the HPC1.5 specification, or by a deliberate bad-address DMA on an Indigo.

## Timing and ordering

Established (5.3 and 6.5 driver objects, [short answers](#short-answers-irix-hdsp-driver-and-the-boot)): hard reset store (9), 50 microsecond wait, fill the first SRAM words, run store (8), then an untimed wait for the DSP interrupt. DMA register write order: the host never programs it in the driver, see [DMA](#dma).

Unknown: how long a DMA run takes, and whether the DSP keeps running during it. No held source gives a transfer rate; the HPC1 specification that would is not held.

## Algorithms

The microcode image `hdsp.lod` is held (IRIX 5.3 and 6.5 `dmedia_eoe` packages) and decoded in the registers and ring protocol it uses, its start-up, scheduler and timer: see [the microcode page](../../platforms/ip20/audio-microcode.md), [the ring page](../../platforms/ip20/audio-rings.md) and [the DSP56001 page](../../platforms/ip20/audio-dsp56001.md). The sample-path arithmetic is covered there only as far as those pages decode it. What they give: the input gain steps of 1.5 dB (index 0 to 44), and the output volume as a linear 8-bit value with 128 as the nominal (the microcode page, Converters and gain). The mapping from a client's decibel gain to that value is built by the kernel at attach time and was not extracted. Mixing and sample-rate conversion in the microcode are not decoded; **unknown**, and settled by finishing the disassembly against the DSP56000 family manual (`dsp56000-dsp56001-users-manual-1990.pdf`, held in the Library).

## Errata and driver workarounds

No erratum is published for this block in anything held. Driver behaviour that works around the hardware: the 50 microsecond wait after reset, the untimed wait for the first DSP interrupt, and the interrupt handler's rule that a handshake value below 30 is a ring id and 30 or more means the DSP is up ([short answers](#short-answers-irix-hdsp-driver-and-the-boot)); all software expectations.

## Open questions

Recorded in [the open questions](../../questions/README.md) as "Hollywood DSP audio block".

## Sources

- Shipped developer headers: the IP20 board header (HPC IDs, DSP register addresses and bits, interrupt bit and vector, DSP memory window),
  the HPC1 controller header (HPC1 numbering, SCSI only), the driver's two headers, and the inventory header (type 0). 6.5.22 developer
  sysroot.
- 6.5.22 `var/sysgen.IP27`, `IP30`, `IP35` `master.d/hdsp` and `master.d/kdsp` (read in full).
- Public emulator source for the HPC1 controller and the IP12 and IP20 boards, master branch as fetched 2026-11-11: register addresses,
  DSP-side addresses, SRAM chips, DSP part and clock, V50 remark. Third-party; used only to report agreement and for the facts marked
  single-source.
- Read since: the IP20 and IP12 audio pages of this repository, which hold the driver, loader, microcode and diagnostics reads.
- Not held: the HPC1 and HPC1.5 specifications and an Indigo hardware guide (see Evidence and its limits; the Indigo owner's guide 007-9065-050 holds no DSP text). Linux: the sound menu in the master tree (fetched 2026-12-17) offers SGI O2, HAL2 (Indy and Indigo2) and N64 audio only, so Linux has no driver for this block (**established** on that listing, not a search of every file). NetBSD: see the `haud` driver under [Evidence and its limits](#evidence-and-its-limits); OpenBSD was not checked.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Host-side register table](#host-side-register-table-hpc0-base-0x1fb80000) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Short answers](#short-answers-irix-hdsp-driver-and-the-boot) (loader order) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA](#dma) and [Host-to-DSP protocol](#host-to-dsp-protocol-what-the-headers-imply) (command and reply rings) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Which machines carry it](#which-machines-carry-it) and the HPC1 against HPC1.5 point in [short answers](#short-answers-irix-hdsp-driver-and-the-boot) |
| software expectations | [The shipped programmer interface](#the-shipped-programmer-interface-hdsph-hdsp_kernh) and [short answers](#short-answers-irix-hdsp-driver-and-the-boot) |
| pixel formats and arithmetic | Not applicable: an audio block with no pixels; the 24-bit sample word and its folded packing are under [DMA](#dma) |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Where it sits](#where-it-sits) (HPC0 window, peripheral bus, INT2 source) |

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 10 gaps fixed, 4 hardware-only, 18 model approximations listed below.

- The QEMU HPC1 model at `sgi-origami` d21ddde88792 resets every register and SRAM word to zero; the page calls reset values unknown. Partial: each register's reset value and the power-on SRAM contents.
- The model clears `+0x1a0` bits by write-zero-to-clear; the page leaves the hardware clear rule unknown. Partial: whether a plain read-write bit fits the held stores.
- The model keeps 32 bits of `+0x180` and `+0x1b4`; the page gives 16 valid bits for each.
- The model keeps 16 bits of `+0x188`; the page gives 12 (inferred).
- The model counts `+0x194` on the R3000 board at 30030 ps, or 40000 ps with two Entry graphics boards; on the R4000 board a host read gives zero, and with the DSP core on the DSP reads a 25 MHz count. Partial: the counter's rate and reset value.
- The model reads `+0x190` bit 0 as zero after a store. Partial: whether bit 0 clears itself after a run.
- A host store that sets the go bit is logged and starts nothing, so the host never sees end of DMA for it; the DSP side completes a transfer at once. Partial: how long a DMA run takes.
- Folded DMA (`+0x190` bit 2) is refused and logged; the page leaves the packing unknown.
- Host stores to `+0x198` are refused and logged. Partial: what a host store does.
- The model drops bit 7 of `+0x1b0` and gives bits 1, 2 and 3 no effect; of the values of bits 6:4 only `4` acts, sign-extending DMA to memory. Partial: bit 7's meaning, what the 8K setting does to the window and what the other widening values do.
- A store that clears bit 0 of `+0x1b0` from set releases the DSP; a store that leaves it clear does nothing. Partial: whether a store leaving bit 0 clear restarts the DSP.
- Without the DSP core the interrupt line follows status bit 1 and ignores the mask at `+0x1a4`; the QEMU manual says the driver leaves the mask at zero, while the held objects leave it at 6, as the short answers say.
- Host accesses to `+0x1a8` and `+0x1ac` are not modelled: reads return zero and stores are logged. From the DSP side both are stored, and only a change of polarity bit 7 acts. Partial: the bits of both, which the page grades inferred or unknown.
- Without the DSP core, the release reply is `0xffff` at `+0x198` plus status bit 1, and the model reads the release source from SRAM word 0 (all ones means the PROM), a rule the page does not state. Partial: what the microcode does after its first act.
- Without the DSP core, the model answers the R4000 board's probe by writing revision 10 to SRAM word 1, the value every published R4000 Indigo shows.
- The R3000 board always runs the DSP core, with the handshake pair and the DSP interrupt; the page leaves whether a first-generation part has them. Partial: whether a first-generation HPC1 has the `+0x198` and `+0x1a0` pair.
- A DSP transfer that cannot reach memory moves nothing and still sets end of DMA, and one that runs past the 32K words wraps to word 0. Partial: what the hardware does on a DMA error or past the end of SRAM.
- SRAM top bytes read zero and drop writes. Partial: what the top byte reads.
