# GBE

The register header for GBE is canonical in the crime repository (`GBE.h` and `GBE_DECODE.h`); this repository does not generate one. `gbe.h` here is an empty stub because no census has been run for GBE.

Mode: **spec-backed** (see [references/documents/specs.md](../../references/documents/specs.md)).

O2 display back end. Spec: GBE ASIC spec, revision 1.1 (18 July 1996). Builds: IP32.

Also known as: the O2 graphics back end, the O2 display engine, the O2 video-out and framebuffer chip. Linux calls the driver `gbefb`, NetBSD and OpenBSD `crmfb` and `gbe`. The revision 2 part is named Arsenic in the IRIX 6.5.7 source (names from public source are fine here). Pair it with CRIME, which carries the GBE interrupt latches and the drawing engine that writes the same frame buffer: [crime repository, GBE pages](https://github.com/jamesbraid/crime/tree/main/devices/gbe).

Census config: [`tools/configs/gbe.json`](../../tools/configs/gbe.json) (a stub; no census has been run, so there is no `census/` directory).

Entries below carry a label (established, inferred, unknown) and a derivation, per AGENTS.md; prose also tags a fact **established** when it says what shipped software does rather than what the chip does. Each entry starts with
the physical address the register has in the GBE window (the offset from `0x16000000` is in brackets), then the
specification's name, section and page. Offsets are the specification's.

## Early stop routine (`early_gbe_stop`, IP32 `kernel.o`)

Established (read from the IRIX 6.5.30 IP32 `kernel.o` disassembly; the per-register entries below are rated by their specification pages). The routine is 564 bytes at `kernel.o` offset 0x8504 (n32, 141 words), read in full. It takes no
arguments and sets no return value. It first reads the normal-planes DMA enable (`FRM_2` bit 0). If that bit is
clear it reads the overlay DMA enable (`OVR_1` bit 0) and the DID DMA enable (`DID` bit 16); if all three are clear
it returns without a store. Otherwise it clears the shadow enables (`FRM_3` bit 0, `OVR_2` bit 0, `DID_SHADOW`
bit 16), adds 32 to the three shadow words, polls the live registers until their enables read clear (or 400000
passes run out), then polls until each live word equals the value its shadow was given. It then stores
0x80000000 to `VT_0`, clears bit 20 of `DOTCLK` and returns. A call to `flushbus` follows each store except the
`VT_0` store. Inferred:
the purpose is to stop scan-out at a blanking boundary, with the shadow copies taking effect at the next blanking.

- `0x16000004` (`0x4`): DOTCLK, dot clock PLL control (spec section 3.2.1, p. 36). Established.
  The routine loads the word at `kernel.o` 0x86d4, clears bit 20 with a mask built by `lui 0x10` and `nor`, and stores
  it back at 0x86e4 in the delay slot of the `flushbus` call. The fields M (7:0), N (13:8) and P (15:14) are not
  touched. The register table leaves bit 20 without a name (`20 - - -`); the field figure on p. 32 labels that position BYP,
  "bypass/power down" (section 2.13.1: the PLL powers down and the clock to the pixel logic stops, and re-enabling needs 10 ms).
  Linux, OpenBSD and the IRIX loader call it RUN and set it to start the clock, with an 11 ms wait after the set, which fits the
  specification's 10 ms re-enable wait and so reads as set = clock running (inferred). Whether the hardware's sense matches the name
  BYP is unknown; a measurement of the dot clock with the bit clear and set would settle it.

- `0x16010000` (`0x10000`): VT_0, video timing x and y counters (spec section 3.2.2, p. 38). Established. Linux and the IRIX kernel call it VT_XY; this page uses the specification's name.
  `early_gbe_stop` stores 0x80000000 at `kernel.o` 0x86cc. Bit 31 is `vt_freeze`, which the specification gives a
  reset value of 1, and the x and y fields (11:0 and 23:12) are written as zero. The specification says `vt_x` counts
  only while `vt_freeze` is 0, so the store halts the raster counters and zeroes them.
  A second reader is the routine at offset 0x0 of IP32 `mvp.o`, which the debug name table calls `gbe_too_late` and the symbol table does not name. It
  loads the word, shifts out bits 23:12 (`vt_y`), and returns 1 when `vt_y` is below 1024 and 0 otherwise
  (instructions 0x0 to 0x2c). `mvptransfer_start_dma` is its only caller ([reading](../mace/readings/IP32-mvp.o.md)).

- `0x16020004` (`0x20004`): OVR_1, overlay tile pointer and overlay DMA enable (spec section 3.2.3, p. 42). Established.
  Only read. Five loads in `early_gbe_stop` (`kernel.o` 0x85dc, 0x8604, 0x8680, 0x86ac, 0x870c). Bit 0 is tested at
  the entry check (0x870c) and in the first poll loop (0x85e0 and 0x860c). In the second poll loop the whole word is
  compared with the value stored to `OVR_2` (0x8680 and 0x86ac).

- `0x16020008` (`0x20008`): OVR_2, shadow of the overlay registers, copied at the start of blanking (spec section
  3.2.3, p. 42). Established.
  Stored twice. The first store at `kernel.o` 0x8580 writes the loaded word (read at 0x856c) with bit 0 cleared.
  The second store at 0x8644 writes the word read at 0x8638, after the first store, with 32 added.

- `0x16030008` (`0x30008`): FRM_2, normal-planes tile pointer and DMA enable (spec section 3.2.4, p. 43). Established.
  Only read, at five sites in `early_gbe_stop` (`kernel.o` 0x8518, 0x85b4, 0x85cc, 0x8674, 0x86a0). The first read
  tests bit 0 at 0x8528 and selects between the stop sequence and the entry check. The second poll loop compares the
  whole word with the value stored to `FRM_3` (0x8678 and 0x86a4).

- `0x1603000c` (`0x3000c`): FRM_3, shadow of the normal-planes registers (spec section 3.2.4, p. 43). Established.
  Read at `kernel.o` 0x8554 and stored at 0x8564 with the loaded word masked by 0xfffffffe, so bit 0 clears. Read
  again at 0x8628, 32 added, and stored at 0x8634. The entry check does not touch it.

- `0x16040000` (`0x40000`): DID, DID table base and DID DMA enable (spec section 3.2.5, p. 44). Established.
  Only read, at five sites (`kernel.o` 0x85ec, 0x8614, 0x868c, 0x86b8 and 0x8720). The entry check at 0x8720 shifts
  the word left by 47, so bit 16 becomes the sign bit that `bltz` at 0x8728 tests. The first poll loop tests bit 16
  with a mask of 0x10000 (0x85f0 and 0x8618). The second poll loop compares the whole word with the value stored to
  `DID_SHADOW` (0x868c and 0x86b8).

- `0x16040004` (`0x40004`): DID_SHADOW, the DID base and DMA enable held for the next blanking (spec section 3.2.5,
  p. 44). Established.
  Read at `kernel.o` 0x858c and stored at 0x859c with bit 16 cleared through the mask `0xfffeffff`. Read again at
  0x8650, 32 added, and stored at 0x865c.

## Line-compare interrupts and the shadow copy: what shipped software arms

Added so the interrupt registers below can be modelled from this page alone. The software side was read in the IRIX 6.5.30 IP32 kernel objects `crime_retrace.o`, `crime_init.o` and `crime.o`, and in PROM 4.18; the crime repository's GBE page (`devices/gbe/gbe.md`, "Interrupts") has the longer account.

- **What the specification gives (established, GBE specification rev 1.1, printed pp. 7 and 20).** `VT_8` and `VT_9` hold four line numbers; each interrupt fires when the vertical counter `vt_y` equals its line. GBE has no interrupt clear register: the interrupt reaches CRIME as a message whose four bits set latches in CRIME, and software clears a latch only by writing CRIME (the Hardware Interrupt register at CRIME `+0x28`, bit 16 for line 0 to bit 19 for line 3; the Interrupt Status register at `+0x10` is the OR of it and the software register, CRIME 1.5 specification p. 5-18). `vt_y` can be read at any time through `VT_0` (`+0x10000`, bits 23:12).
- **What IRIX arms (established, read from the 6.5.30 kernel disassembly; `gbeCacheVtInfo` at `crime_retrace.o` `0x6c`, `crimeRetraceHandler` at `0xb80`).** For each mode it takes `F20`, the line where the mode's vertical blanking starts (halfword at `+0x20` of the timing record; the kernel stores it in bits 23:12 of `VT_4`, `vt_vblank_on`, with the blanking end `F22` in bits 11:0, so `F20` is the `VT_4` line that begins vertical blanking), and `F1e`, the frame's line total (`+0x1e`). Line 1, the "pre-blank" interrupt, is `F20 - 32` (`addiu -32` at `0x160`); line 0, the "retrace" interrupt, is `F20 + 4`, reduced by `F1e` when it reaches it (`0x168` to `0x190`). It stores `line1 | line0 << 12` to `VT_8` (`sw` at `0x1a4`) and `0xffffff` (both fields at `0xfff`, past any visible line) to `VT_9` at start-up and when no display is open (`0x138`). `crimeRetraceHandler` clears CRIME `+0x28` bit 16 and rewrites `VT_8` from the cached halves each frame (store at `0xbf4`). The handler for line 1 (`crimePreblankHandler`, `0x10d4`) re-reads `VT_0`; if the beam is within 4 lines of `F20` it moves the cached line 1 four lines earlier for the next frame, so a line compare is only ever reprogrammed to an earlier line, never to the line the beam is on. Lines 2 and 3 are handed out to kernel clients through a small scheduler (`crime_hli_sched` and its siblings, `0x2a64` to `0x316c`), reached from CRIME inputs 18 and 19; no object held calls it, so lines 2 and 3 stay parked.
- **PROM 4.18.** It never reads or writes `VT_8` or `VT_9`, and its power-on diagnostic stores 0 to the CRIME interrupt enable (`+0x18`), so no GBE line interrupt reaches the PROM.
- **Edge or level (unknown).** The specification says only that a match raises the interrupt. CRIME treats what GBE sends as edge sensitive and clears a latch by writing 0 to its Hardware Interrupt register (CRIME 1.5 specification p. 5-22). That describes CRIME's latch, not the compare on the GBE side. The kernel never programs a line equal to the line the beam is on, so no software separates an edge on the counter's step into the line from a level on equality. Model it as one latch set per frame on the step into the line. Settled by a hardware test that writes a line equal to the beam line and watches CRIME `+0x28`, or by a specification text on the compare.
- **Shadow copy edge (the specification text is established; the reading of which edge is inferred).** The specification says the live words follow `FRM_3`, `OVR_2` and `DID_SHADOW` "at the beginning of blanking" and that the tile-pointer lists are fetched at the start of vertical blanking. `crimePreblankHandler` writes the next `FRM_3` (`+0x3000c`) and `OVR_2` (`+0x20008`) words only when the beam is more than 4 lines short of `F20`, and moves its own line earlier when it is not, which only makes sense if the copy happens once per frame at line `F20`, not at every horizontal blanking start. `gbeStop` waits up to 20,000 polls of 10 microseconds for the live words to follow, which fits a frame-long wait. Unknown: whether the copy fires on the first horizontal blanking start of vertical blanking, on the counter reaching `F20` at any x, or at the first blanked pixel of that line, and whether a shadow written in the same clock as the edge is taken. A silicon test would settle it: with timing running, write `FRM_3` at a known line and read `FRM_2` every line to find where it changes. Model guidance: copy once per frame at the first pixel of line `F20`, that is, the line in `VT_4` bits 23:12.

## Display register map (published specification)

Each entry below records one register of the GBE rev 1.1 map as the published specification describes it, with the
reset state of each field. Shipped software's use of the registers in the early stop routine is detailed above; their layouts are repeated here. The source is [the specification](../../references/documents/specs/gbe-specification.pdf), section 3.2
(pages 36 to 48). Use of these registers by shipped software is covered by the entries above, where the early stop
routine reads them, and is otherwise not part of this page.

- The CRIME address map assigns the GBE a 16 MiB CPU aperture, `0x16000000` to `0x16ffffff`; the register block occupies a smaller span at its start (CRIME 1.5 address map as cited on the CRIME page; the specification gives 0x16000000 to 0x17000000 as the range of all registers and RAMs (p. 34), the register-block extent is inferred from that map, and the CPU-visible window of this O2's fitted revision is not read).
- `0x16000000` (`0x0`): CTRLSTAT, general control (references/documents/specs/gbe-specification.pdf, section 3.2.1, p. 36). Established.
  Bits 3:0 hold the chip revision (reset 0001), and bit 4 is a read-only sense_n input from the monitor. The specification gives no reset for bit 4 (p. 36). The ten general
  purpose I/O pins io_0 to io_9 occupy bits 7:6 through 25:24, each pair a data bit with an active-low output-enable bit
  above it. Bit 26 (half_phase) sets the flat panel clock phase against the falling edge of blank_n, and bit 27 makes
  csync active low. Bits 29:28 choose the dot clock: 00 external TTL pclk, 01 external differential pclk, 11 the internal
  dot clock PLL.

- `0x16000004` (`0x4`): DOTCLK, dot clock PLL control (references/documents/specs/gbe-specification.pdf, section 3.2.1, p. 36). Established.
  Bits 7:0 hold M, 13:8 N and 15:14 P, reset to zero. Bit 22 (oor) and bit 23 (ool) are PLL out-of-range and out-of-lock
  status, and bits 25:24 (tdwni, tupi) are the PLL test inputs, reset to zero. The specification gives no reset for bits 22 and 23 (p. 36). Bit 20 is BYP in the field figure and RUN in
  the drivers, see the early stop routine above; the other bits 21:16 are unnamed. The specification's lock table (p. 32) reads oor = 1 and ool = 1 as
  "in range and phase locked", oor = 1 and ool = 0 as "in range, out of lock" and oor = 0 and ool = 0 as "out of range and out of lock",
  the reverse of what the names suggest; the polarity is unconfirmed (the range and lock thresholds are TBD in the specification) and no IRIX code tests the bits. Unknown: the polarity, the reset of bits 22 and 23 and the lock thresholds; would be settled by reading DOTCLK after power-on and by a dot-clock measurement with the PLL out of range, then locked.

- `0x16000008` (`0x8`): I2C, CRT I2C control (references/documents/specs/gbe-specification.pdf, sections 2.11 and 3.2.1, p. 37). Established.
  Bit 0 is sda and bit 1 is sdc, both open-drain with reset state 1. A write drives the sda_out and sdc_out pins, and a
  read returns the level actually on the bus, which can differ from the output state. Section 2.11 says the CPU
  drives this interface directly for DDC2 monitor reads, and that it is the only I2C master on the bus. The outputs drive external open-collector drivers (p. 22), and the specification gives reset states but not the bus level a 1 bit produces. Unknown: that level; would be settled by a scope on SDA and SCL with the bits set and clear, or by the board schematic.

- `0x1600000c` (`0x0c`): SYSCLK, system clock PLL control (references/documents/specs/gbe-specification.pdf, section 3.2.1, p. 37). Established.
  Bits 0 to 3 are the PLL test and mode inputs tdwni, tupi, tm(1) and tm(0), reset to 0, 0, 0 and 1. Bits 9:8 hold vgain,
  11:10 cgain and 14:12 divsel, each reset to zero. Bits 7:4 are unused.

- `0x16000010` (`0x10`): I2CFP, flat panel I2C control (references/documents/specs/gbe-specification.pdf, section 3.2.1, p. 37). Established.
  The layout matches I2C: bit 0 is the flat panel sda line and bit 1 the flat panel sdc line, both open-drain and reset
  to 1. This bus is separate from the CRT bus that I2C controls.

- `0x16000014` (`0x14`): DEVICE_ID, device id and chip revision (references/documents/specs/gbe-specification.pdf, section 3.2.1, p. 37). Established.
  Bits 31:0 read 0x00000666 after reset. The specification says this is the same identifier the device exposes through
  its JTAG device ID register.

- `0x16010000` (`0x10000`): VT_0, video timing counters (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 38). Established.
  Bits 11:0 hold vt_x and bits 23:12 hold vt_y, both reset to zero. Bit 31 is vt_freeze, reset to 1: vt_x counts only
  while it is 0. Software use is under the early stop routine above.

- `0x16010004` (`0x10004`): VT_1, maximum x and y counts (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 38). Established.
  Bits 11:0 hold vt_maxx and bits 23:12 hold vt_maxy, both reset to zero. vt_x resets to zero when it equals vt_maxx,
  and vt_y resets to zero when it equals vt_maxy. The register diagram on p. 21 puts vt_maxx in bits 23:12, the reverse of the table on p. 38; the table is used here.

- `0x16010008` (`0x10008`): VT_2, vertical sync window (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 38). Established.
  Bits 11:0 hold vt_vsync_off and bits 23:12 hold vt_vsync_on, both reset to zero. The first field is stated outright:
  vsync goes inactive when vt_y equals vt_vsync_off. The specification's sentence for bits 23:12 repeats vt_vsync_off,
  which reads as a typo. The description of vsync on p. 19 gives the field-name reading: vsync turns on when vt_y equals vt_vsync_on and off when it equals vt_vsync_off. Linux, NetBSD and the IRIX stand-alone library all write the sync start line to bits 23:12 and the end line to bits 11:0 and report correct display (inferred from software; the drivers do not show which compare the chip makes). A later revision of the specification, or a scope trace of vsync against a programmed `vt_vsync_on`, would confirm it.

- `0x1601000c` (`0x1000c`): VT_3, horizontal sync window (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 38). Established.
  Bits 11:0 hold vt_hsync_off and bits 23:12 hold vt_hsync_on, both reset to zero. hsync goes inactive when vt_x equals
  vt_hsync_off and active when vt_x equals vt_hsync_on.

- `0x16010010` (`0x10010`): VT_4, vertical blank window (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 38). Established.
  Bits 11:0 hold vt_vblank_off and bits 23:12 hold vt_vblank_on, both reset to zero. Blanking ends when vt_y equals
  vt_vblank_off and begins when vt_y equals vt_vblank_on.

- `0x16010014` (`0x10014`): VT_5, horizontal blank window (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 38). Established.
  Bits 11:0 hold vt_hblank_off and bits 23:12 hold vt_hblank_on, both reset to zero. Horizontal blanking ends when vt_x
  equals vt_hblank_off and begins when vt_x equals vt_hblank_on.

- `0x16010018` (`0x10018`): VT_6, sync polarity and forced sync levels (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 39). Established.
  All seven bits reset to zero. Bit 0 (vt_vdrv_invert) inverts vsync, and bit 1 (vt_vdrv_low) holds vsync at 0, or at 1
  when the invert bit is set; the spec says this is the DPMS power-saving path. Bits 2 and 3 do the same for hsync.
  Bits 4 and 5 (vt_sync_high, vt_sync_low) force sync_n to 1 or 0 to disable sync on green. Bit 6 (vt_f2rf_high) forces
  f2rf to 1, which the spec describes as the left and right synchronisation signal.

- `0x1601001c` (`0x1001c`): VT_7, field toggle point and frame lock preset (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 39). Established.
  Bits 11:0 hold vt_f2rf, which toggles f2rf when vt_y equals it, and bits 23:12 hold vt_frmlock, the value vt_y takes
  on the rising edge of frmlock. Both reset to zero. The spec says the frame-lock preset takes effect at the next vt_x equal to vt_maxx after the rising edge (p. 20).

- `0x16010020` (`0x10020`): VT_8, interrupt lines 0 and 1 (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 39). Established.
  Bits 11:0 hold vt_intr1 and bits 23:12 hold vt_intr0, both reset to zero. GBE raises interrupt 1 when vt_y equals
  vt_intr1 and interrupt 0 when vt_y equals vt_intr0.

- `0x16010024` (`0x10024`): VT_9, interrupt lines 2 and 3 (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 39). Established.
  Bits 11:0 hold vt_intr3 and bits 23:12 hold vt_intr2, both reset to zero. GBE raises interrupt 3 when vt_y equals
  vt_intr3 and interrupt 2 when vt_y equals vt_intr2.

- `0x16010028` (`0x10028`): VT_10, flat panel horizontal drive edges (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 39). Established.
  Bits 11:0 hold fp_hdrv_off and bits 23:12 hold fp_hdrv_on, both reset to zero. The flat panel horizontal drive clears
  when vt_x equals fp_hdrv_off and sets when vt_x equals fp_hdrv_on.

- `0x1601002c` (`0x1002c`): VT_11, flat panel vertical drive edges (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 39). Established.
  Bits 11:0 hold fp_vdrv_off and bits 23:12 hold fp_vdrv_on, both reset to zero. The flat panel vertical drive clears
  when vt_y equals fp_vdrv_off and sets when vt_y equals fp_vdrv_on.

- `0x16010030` (`0x10030`): VT_12, flat panel data enable edges (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 40). Established.
  Bits 11:0 hold fp_de_off and bits 23:12 hold fp_de_on, both reset to zero. fp_de clears when vt_x equals fp_de_off
  and sets when vt_x equals fp_de_on.

- `0x16010034` (`0x10034`): VT_13, horizontal internal pixel enable (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 40). Established.
  Bits 11:0 hold vt_hpixen_off and bits 23:12 hold vt_hpixen_on, both reset to zero. The internal pixel enable clears
  when vt_x equals vt_hpixen_off and sets when vt_x equals vt_hpixen_on. The horizontal and vertical pixel enables are logically OR'ed to form the pixel enable (p. 20). Unknown: whether the silicon combines them that way; the signal is internal, so a hardware test of which dots and lines scan out under given windows would settle it.

- `0x16010038` (`0x10038`): VT_14, vertical internal pixel enable (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 40). Established.
  Bits 11:0 hold vt_vpixen_off and bits 23:12 hold vt_vpixen_on, both reset to zero. The internal pixel enable clears
  when vt_y equals vt_vpixen_off and sets when vt_y equals vt_vpixen_on.

- `0x1601003c` (`0x1003c`): VT_15, colour map write enable on the x counter (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 40). Established for the compare, inferred for the name.
  Bits 11:0 hold vt_hcmap_off, which clears the colour map write enable when vt_x equals it. Bits 23:12 are printed as
  vt_vcmap_on, repeating the VT_16 name, but the spec's description compares them with vt_x, the horizontal counter, and sets the write enable on that compare.
  This entry takes the compare as written and reads the name as a typo for vt_hcmap_on, the name Linux, NetBSD and the IRIX stand-alone library use for the field (established). Both fields reset to zero.

- `0x16010040` (`0x10040`): VT_16, colour map write enable on the y counter (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 40). Established.
  Bits 11:0 hold vt_vcmap_off, which clears the colour map write enable when vt_y equals it. Bits 23:12 hold
  vt_vcmap_on, which sets the enable when vt_y equals it. Both reset to zero.

- `0x16010044` (`0x10044`): VT_17, display ID counter preset (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 40). Established.
  Bits 11:0 hold did_startx. When vt_x equals it, did_x is preset to zero. Bits 23:12 hold did_starty, which presets
  did_y when vt_y equals vt_vblank_on. Both reset to zero. Page 20 gives other presets, did_x to did_startx when vt_x equals vt_maxx and did_y to did_starty when vt_y resets to zero; this entry follows the register table on p. 40. Unknown: which preset the silicon uses; would be settled by a hardware test that moves a DID run boundary.

- `0x16010048` (`0x10048`): VT_18, cursor position preset (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 40). Established.
  Bits 11:0 hold crs_startx. When vt_x equals it, crs_x is preset to binary 111111100000 (0xfe0). Bits 23:12 hold
  crs_starty, which presets crs_y when vt_x minus crs_x_offset and vt_y equals vt_vblank_on (p. 40). The table gives no compare value for the x term. Unknown: that compare; would be settled by a hardware test that moves the cursor preset. The spec defines
  crs_x_offset as vt_hblank_on plus binary 100000 (32). Both fields reset to zero.

- `0x1601004c` (`0x1004c`): VT_19, video capture origin preset (references/documents/specs/gbe-specification.pdf, section 3.2.2, p. 41). Established.
  Bits 11:0 hold vc_startx. When vt_x equals it, vc_x is preset to zero. Bits 23:12 hold vc_starty, which presets vc_y
  when vt_y equals vt_vblank_on. Both reset to zero.

- `0x16020000` (`0x20000`): OVR_0, overlay plane tile geometry (references/documents/specs/gbe-specification.pdf, section 3.2.3, p. 42). Established.
  Bits 4:0 hold ovr_rhs, the width of the right-hand tile in 32-byte units. Bits 12:5 hold ovr_width_tile, the overlay
  width in whole tiles. Bit 13 is a diagnostic FIFO reset that the spec says not to modify. All fields reset to zero.

- `0x16020004` (`0x20004`): OVR_1, overlay tile pointer and enable, live copy (references/documents/specs/gbe-specification.pdf, section 3.2.3, p. 42). Established.
  Bits 31:5 hold ovr_tile_ptr, the pointer to the overlay tile descriptor list, and bit 0 holds ovr_dma_enable (0 off, 1 on).
  All reset to zero. The specification names no field in bits 4:1. Shipped software masks the pointer with
  0xffffffe0, so the list base is 32-byte aligned and the pointer is a byte address (established).

- `0x16020008` (`0x20008`): OVR_2, shadow of OVR_1 (references/documents/specs/gbe-specification.pdf, section 3.2.3, p. 42). Established.
  The same layout as OVR_1. Software writes this word; GBE copies it into OVR_1 at the beginning of blanking.

- `0x16030000` (`0x30000`): FRM_0, normal plane tile geometry and depth (references/documents/specs/gbe-specification.pdf, section 3.2.4, p. 43). Established.
  Bits 4:0 hold frm_rhs (right-hand tile width in 32-byte units) and bits 12:5 hold frm_width_tile (width in whole tiles).
  Bits 14:13 select the pixel depth: 00 for 8 bit, 01 for 16 bit and 10 for 32 bit. Bit 15 is a diagnostic FIFO reset.
  All fields reset to zero, so the depth resets to 8 bit.

- `0x16030004` (`0x30004`): FRM_1, normal and overlay plane height (references/documents/specs/gbe-specification.pdf, section 3.2.4, p. 43). Established.
  Bits 31:16 hold fb_height_pix, the height of the normal and overlay planes in pixels, reset to zero. The table names
  no field in bits 15:0.

- `0x16030008` (`0x30008`): FRM_2, normal planes tile pointer and enable, live copy (references/documents/specs/gbe-specification.pdf, section 3.2.4, p. 43). Established.
  Bits 31:5 hold frm_tile_ptr, the pointer to the normal-planes tile descriptor list, and bit 0 holds frm_dma_enable. All
  reset to zero. The specification names no field in bits 4:1; Linux defines bit 1 as a "linear" flag and writes it as 0, and
  writes the pointer shifted by 9, which the list's 32-byte alignment allows (established).

- `0x1603000c` (`0x3000c`): FRM_3, shadow of FRM_2 (references/documents/specs/gbe-specification.pdf, section 3.2.4, p. 43). Established.
  The same layout as FRM_2, copied into it at the beginning of blanking.

- `0x16040000` (`0x40000`): DID, display ID table pointer and enable, live copy (references/documents/specs/gbe-specification.pdf, section 3.2.5, p. 44). Established.
  Bits 15:0 hold did_base, the pointer to a 64 KiB DID table block, which is the upper 16 bits of the table's physical address
  (the table is 64 KiB aligned; established from IRIX, which writes a 16-bit tile number here). Bit 16 holds
  did_dma_enable (0 off, 1 on). All reset to zero. Bits 31:17 are unnamed.

- `0x16040004` (`0x40004`): DID_SHADOW, shadow of DID (references/documents/specs/gbe-specification.pdf, section 3.2.5, p. 44). Established.
  The same layout as DID, copied into it at the beginning of blanking.

- `0x16048000` (`0x48000`): WID, the window ID table, 32 words (references/documents/specs/gbe-specification.pdf, section 3.2.5, p. 44). Established.
  Each word holds buf in bits 1:0 (01 lower half, 10 upper half, 11 both), typ in bits 4:2 (000 I8, 001 I12, 010 RG3B2,
  011 RGB4, 100 RGB5, 101 RGB8), cm in bits 9:5, gm in bit 10 (0 enables gamma, 1 disables) and aux in bits 12:11,
  which drive the digital pixel bus. The spec says cm is the upper five bits of the colour map index in I8 mode and the
  direct visual map value for RGB8 pixels when it is nonzero. The words run from 0x48000 to 0x4807C at a stride of 4. The specification gives no layout for a half, so how a half maps onto pixels is unknown (p. 16); a hardware test with a half-selected window would settle it. p. 18 says the gm field is in the DID, while pp. 16 and 44 put it in the window entry, which this page follows.

- `0x16050000` (`0x50000`): CMAP, colour map RAM, 4608 words (references/documents/specs/gbe-specification.pdf, section 3.2.6, p. 45). Established.
  Each word holds blue in bits 15:8, green in bits 23:16 and red in bits 31:24. The table names no field in bits 7:0.
  The words run from 0x50000 to 0x547FC at a stride of 4. Overlay pixels index only the last 256 entries, 4352 to 4607 (spec p. 14 and 17).

- `0x16058000` (`0x58000`): CMFIFO, colour map FIFO status (references/documents/specs/gbe-specification.pdf, section 3.2.6, p. 45). Established.
  Bits 5:0 hold cm_fifo, the number of free entries in the colour map FIFO, reset to zero. The table names no field
  above bit 5. An empty 64-entry FIFO has 64 free entries, which six bits cannot hold, and the specification does not say what an empty FIFO reads; it only says the true free count may be greater than the value read, never less (p. 18, p. 45). Unknown: that value; would be settled by a hardware read after the FIFO drains.

- `0x16060000` (`0x60000`): GMAP, gamma map RAM, 256 words (references/documents/specs/gbe-specification.pdf, section 3.2.6, p. 45). Established.
  Each word holds blue in bits 15:8, green in bits 23:16 and red in bits 31:24. The table names no field in bits 7:0.
  The words run from 0x60000 to 0x603FC at a stride of 4.

- `0x16070000` (`0x70000`): CRS_0, cursor position (references/documents/specs/gbe-specification.pdf, section 3.2.7, p. 46). Established.
  Bits 15:0 hold crs_posx, the cursor x position, and bits 31:16 hold crs_posy, the cursor y position. Both reset to zero. The table gives 16-bit fields, but the text on p. 21 gives the position as 12 bits. Unknown: the width the silicon decodes; would be settled by a hardware write of a position with bits above 11 set. The position is offset by (31, 31), so that (0, 0) shows only the glyph's lower-right pixel at the screen's upper left (p. 21).

- `0x16070004` (`0x70004`): CRS_1, cursor mode (references/documents/specs/gbe-specification.pdf, section 3.2.7, p. 46). Established.
  Bit 0 is crs_enable, where 1 enables the cursor. Bit 1 is crs_crosshair, where 1 selects crosshair mode. Both reset to zero. In crosshair mode the glyph is ignored, the crosshair is drawn in cursor colour index 1 about the position, and the cursor should be disabled while the glyph RAM is written (p. 22).

- `0x16070008` (`0x70008`): CRS_CM, cursor colour map entries 1 to 3, three words (references/documents/specs/gbe-specification.pdf, section 3.2.7, p. 46). Established.
  Each word holds blue in bits 15:8, green in bits 23:16 and red in bits 31:24. The table names no field in bits 7:0.
  The words run from 0x70008 to 0x70010 at a stride of 4.

- `0x16078000` (`0x78000`): CRS_GLY, cursor glyph RAM, 64 words (references/documents/specs/gbe-specification.pdf, section 3.2.7, p. 46). Established.
  Each word holds two-bit pixels: crs_pix0 in bits 31:30 is the leftmost pixel of the glyph row and crs_pix15 in bits 1:0
  is the rightmost. The memory map gives the range as 0x78000 to 0x780FC at a stride of 4. The register table prints the
  upper bound with an extra digit, 0x0780FC, which is a typo.

What IRIX programs into the video capture registers below, what it assumes about the captured pixels, and the
`VC_3` status and latching questions are in [GBE video capture](video-capture.md).

- `0x16080000` (`0x80000`): VC_0, video capture left and right edges (references/documents/specs/gbe-specification.pdf, section 3.2.8, p. 47). Established.
  Bits 11:0 hold vc_left and bits 23:12 hold vc_right. Both edges are inclusive and reset to zero.

- `0x16080004` (`0x80004`): VC_1, video capture top and bottom edges (references/documents/specs/gbe-specification.pdf, section 3.2.8, p. 47). Established.
  Bits 11:0 hold vc_top and bits 23:12 hold vc_bottom. Both edges are inclusive and reset to zero.

- `0x16080008` (`0x80008`): VC_2, video capture mode (references/documents/specs/gbe-specification.pdf, section 3.2.8, p. 47). Established.
  Bit 0 is vc_dmavideo, which enables video capture DMA when 1, reset 0. Bit 1 is vc_flick, the flicker filter enable,
  reset 1. Bit 2 is vc_autofield, which advances the odd and even field sequence at the end of a field when 1, reset 1.
  When it is 0 the field type has to be set by programmed I/O. Bit 3 is vc_fullscreen, reset 0. Bit 4 is vc_cscbypass,
  which enables RGB555 mode without colour space conversion, reset 0 and intended for diagnostics only.

- `0x1608000c` (`0x8000c`): VC_3, video capture field and DMA status (references/documents/specs/gbe-specification.pdf, section 3.2.8, p. 47). Established.
  Bit 0 is vc_field, which selects the field to capture (0 even, 1 odd), reset 0. Bit 1 is vc_discdmaenb, the descriptor
  list DMA enable, reset 0. The spec says this feature does not work on revision 1.1 and the list must be written by
  programmed I/O. Bit 2 is vc_fieldcorrupt, set when the current field is corrupt and cleared by software. Bit 3 is vc_eof,
  set when the last field finished its DMA and cleared by software. Bit 4 is vc_oddeven, read only, the field type
  being DMAed, reset 1. Bits 31:5 hold vc_descr_ptr, the pointer to a 32-byte descriptor list, reset zero.

- `0x16080010` (`0x80010`): VC_4, first two video capture tile addresses (references/documents/specs/gbe-specification.pdf, section 3.2.8, p. 47). Established.
  Bits 31:16 hold vc_Tileaddr#1, the first tile address in the descriptor list, and bits 15:0 hold vc_Tileaddr#2, the
  second. Both reset to zero.

- `0x16080014` (`0x80014`): VC_5, third and fourth video capture tile addresses (references/documents/specs/gbe-specification.pdf, section 3.2.8, p. 48). Established.
  Bits 31:16 hold vc_Tileaddr#3 and bits 15:0 hold vc_Tileaddr#4, the third and fourth tile addresses in the descriptor list. Both reset to zero.

- `0x16080018` (`0x80018`): VC_6, fifth and sixth video capture tile addresses (references/documents/specs/gbe-specification.pdf, section 3.2.8, p. 48). Established.
  Bits 31:16 hold vc_Tileaddr#5 and bits 15:0 hold vc_Tileaddr#6, the fifth and sixth tile addresses in the descriptor list. Both reset to zero.

- `0x1608001c` (`0x8001c`): VC_7, seventh and eighth video capture tile addresses (references/documents/specs/gbe-specification.pdf, section 3.2.8, p. 48). Established.
  Bits 31:16 hold vc_Tileaddr#7 and bits 15:0 hold vc_Tileaddr#8, the seventh and eighth tile addresses in the descriptor list. Both reset to zero.

- `0x16080020` (`0x80020`): VC_8, ninth and tenth video capture tile addresses (references/documents/specs/gbe-specification.pdf, section 3.2.8, p. 48). Established.
  Bits 31:16 hold vc_Tileaddr#9 and bits 15:0 hold vc_Tileaddr#10, the ninth and tenth tile addresses in the descriptor list. Both reset to zero. The specification marks this register write only, while the register table in the configuration lists it read and write. This entry records the specification's marking and leaves the table as it is. No shipped software read has been found: the O2 video driver (`mvp.o`) only stores to it, and the 6.5.30 kernel and X module never reach the capture block (established, from the crime repository's readings). A model may log a read but need not fail it.

## Behaviour summary

Short answers with ratings; the crime repository ([GBE page](https://github.com/jamesbraid/crime/blob/main/devices/gbe/gbe.md)) owns the long accounts and the IRIX window-ID, timing-record and dot-clock tables, and this page does not repeat them. Source key: [spec] is the GBE specification, revision 1.1, 18 July 1996 (printed page numbers).

- **Reset values.** Revision 1.1: `CTRLSTAT` holds chip revision 1 in bits 3:0 and every I/O pin pair at 11 (all inputs), `DEVICE_ID` reads `0x666`, `VT_1` (the counter limit register) resets to zero, the display, overlay and DID control words have every DMA enable clear, the pixel-clock select is 00 (external TTL clock), and `vt_freeze` is set so the timing counters sit stopped (established, [spec] pp. 36 to 47; the per-register values are in the [register map](#display-register-map-published-specification)). Window table, colour map, gamma map and cursor RAM have no stated reset: the specification marks their reset state `-` and says undefined bits read undefined values (p. 34), so what a read returns before the first write is unknown. Shipped software never depends on it: IRIX and the PROM write all 32 window entries, all 256 gamma entries and the cursor RAM before display (established). A read of the powered-up RAM on hardware would settle it. Revision 2: unknown; would be settled by a revision 2 specification or errata, none held.
- **Bring-up order.** The probe accepts the part when `DEVICE_ID` reads `0x666`, selects the internal dot clock in `CTRLSTAT`, and writes 0 to `VT_0` when its freeze bit reads set so the counters start. The timing start-up then parks the horizontal and vertical pixel-enable windows, writes the counter limits (`VT_1`), pulses the two FIFO reset bits, writes the frame, overlay and DID control words with their enables set, waits for the live words to follow the shadows, waits for `VT_0` to cross the blanking line and finally writes the pixel-enable windows. The PLL is loaded by clearing bit 20 of `DOTCLK`, writing the value with bit 20 set and waiting about 11 ms. Established from the IRIX 6.5.30 kernel (`gbeProbe`, `gbeStartVideoTiming`), PROM 4.18 `display_init` and the public Linux and NetBSD drivers; the specification gives the shadow rule but no ordered procedure. Full sequence: crime repository [register values and start-up order](https://github.com/jamesbraid/crime/blob/main/devices/gbe/gbe.md#register-values).
- **Interrupts.** Four line-compare interrupts, one per `vt_intr0` to `vt_intr3` field of `VT_8` and `VT_9`, fire on a `vt_y` match and are one-shot latches in CRIME (CRIME interrupt status bits 16 to 19); GBE has no clear register (established, [spec] pp. 7 and 20). Edge or level on the compare is [unknown](#line-compare-interrupts-and-the-shadow-copy-what-shipped-software-arms). The detail is in that section.
- **DMA and descriptors.** GBE is a bus master. It reads pixel, tile-list and DID-table data from system memory and writes captured video back to it (spec pp. 6 to 7, 23; CRIME 1.5 specification p. 4-25). The normal and overlay planes use tile-pointer lists of 16-bit entries (the upper 16 bits of a 64 KiB tile's physical address, raster order), read into on-chip RAM at the start of vertical blanking; a tile is 128 rows of 512 bytes. The video-capture block's descriptor list in memory has 16 entries, pointed to by `VC_3`; `VC_4` to `VC_8` hold ten of them by programmed I/O, and the list DMA enable does not work on revision 1.1 (established, [spec] pp. 4 to 7, 13 to 17, 28, 29, 47 and 48). IRIX writes only the ten ([field sizes and the ten-tile limit](video-capture.md#field-sizes-and-the-ten-tile-limit)). The overlay list starts on a 32-byte boundary, must not cross an 8 KiB boundary, and an entry of 0x0000 fetches nothing and gives 0x00 pixels (spec p. 14). The normal fetch is described as behaving nearly identically (p. 16), so those rules are inferred for its list. The address view is CRIME's: the CRIME 1.5 table (pp. 3-5 to 3-6, Table 3-3) gives GBE 1 GB of memory at 0x40000000 to 0x7fffffff and reserves 0x00000000 to 0x3fffffff and 0x80000000 and up. Unknown: whether a fitted O2's CRIME answers the low gigabyte for GBE; would be settled by a hardware read through it. The request limits disagree: p. 6 gives 256-bit alignment, a 16-entry request queue and one outstanding DMA write, and p. 7 gives 512-byte alignment and eight outstanding requests while saying both that one DMA write is outstanding and that two may be pending. Unknown: which limits the silicon enforces, and the bus response to a fetch outside populated memory; both would be settled by a hardware test. The display-ID table is one 64 KiB block at did_base (bits 15:0 of DID, enabled by bit 16), packed with 32-bit frame-table entries (block in 25:19, offset in 18:11, yend in 10:0) and 16-bit line-table entries (did in 15:11, xend in 10:0). A line table starts at did_base + 512 x block + 2 x offset, must not cross a 512-byte boundary and holds at most 256 entries; its last entry should have xend 2047 (spec pp. 15 to 16). The did field indexes a 32-entry window table of 13-bit entries (p. 16). Unknown: whether the hardware fetches past the line-table entry it consumes; would be settled by a hardware trace of DID reads. Layout by depth: [tile and pixel layout](https://github.com/jamesbraid/crime/blob/main/devices/gbe/gbe.md#tile-and-pixel-layout-by-depth-and-what-a-little-endian-processor-stores-2026-11-27).
- **Byte order.** Register and RAM access is 32 bits, uncached, big-endian on the bus (established, [spec] pp. 5, 7 and 34); pixels in a tile are big-endian within the 256-bit word with the lowest-address word leftmost, read from the specification's wording and agreed by IRIX, Linux and NetBSD (established for the layout, inferred for the reading of the specification's sentence). In bus bit numbering the leftmost pixel is the first bytes of the 32-byte group, at the most significant end of the word, and pixel x of a row sits at byte x times bytes per pixel. The specification's literal sentence (least significant word is leftmost) would put it at the other end; software that displays correctly on O2 silicon contradicts that reading (inferred). Little-endian CPU access swaps lanes; the crime repository records the rule.
- **Error behaviour.** The registers define no display-DMA underrun or error status. The status bits are the dot-clock out-of-range and out-of-lock bits, the colour-map FIFO count, the capture bits `vc_fieldcorrupt` and `vc_eof` in `VC_3` (set by hardware, cleared by software) and the read-only `vc_oddeven` field type (spec p. 47), the monitor sense input, and the revision 2 `bist` word, whose layout is unknown (established: no IRIX code tests the dot-clock bits). Unknown: what an unmapped offset inside the 16 MiB window returns, and what a read of the write-only `VC_8` returns (spec p. 48); both would be settled by hardware reads. The effect of writing the FIFO reset bits while DMA runs is unknown; would be settled by a hardware test. The crime repository has the full list ([board strap and errors](https://github.com/jamesbraid/crime/blob/main/devices/gbe/README.md#board-strap-and-errors)).
- **Timing and ordering.** Shadow words (`FRM_3`, `OVR_2`, `DID_SHADOW`) are copied into their live twins at the start of blanking (established, [spec] pp. 42 to 44); the exact edge is unknown and is the first section's open question, with a model guidance of once per frame at the first pixel of the vertical blank line (inferred). The counter period equals the programmed totals (inferred; the counter sketch on p. 19 resets at the maximum, one count more than the programmed total). A model should use the programmed totals (inferred, the reading the rest of the page follows). Which of the two the silicon counts is unknown; a scope of the line and frame period on a real part against the programmed totals would settle it. Unknown: whether `vt_freeze` changes the clock phase or interrupts; p. 38 says only that vt_x counts while vt_freeze is 0, and a hardware test that freezes and resumes the counters would settle it. Colour-map writes drain through a 64-entry FIFO during horizontal and vertical blanking, and software must keep no more than 64 writes pending; reading the colour map during active video disturbs the picture (p. 18).
- **Revision differences.** Revision 1.1 is the specified part. Revision 2 (Arsenic) has a 63-entry colour-map FIFO that reads 63 when empty, a larger colour map (6144 entries against 4608: the public Linux `gbe.h` declares `cmap[6144]`, and the IRIX window tables are consistent with it; established for the header, inferred for the hardware), `config` at `+0x18` and `bist` at `+0x1c` (the same Linux header gives both those offsets and marks them "revision 2 and later"; established for the header, inferred for the hardware, and the revision nibble comes from the low bits of `ctrlstat`), a 1024-entry `gmap10`, possibly window types 6 and 7 and a different reference crystal; none of those has a specification. The list is in the crime repository ([revision 2 additions](https://github.com/jamesbraid/crime/blob/main/devices/gbe/gbe.md#revision-2-additions-and-differences)).
- **Software expectations.** IRIX 6.5.30 kernel and X module, the PROM, Linux `gbefb` and NetBSD or OpenBSD `crmfb` all program the same registers; their agreements and differences (the colour-map FIFO sense, the pixel-clock reference) are in the crime repository's driver tables and the [early stop routine](#early-stop-routine-early_gbe_stop-ip32-kernelo) above.
- **Pixel formats.** Window-ID types 0 to 5 (I8, I12, RG3B2, RGB4, RGB5, RGB8), gamma and aux bits, overlay and cursor pixels, colour-map and gamma word layouts: [register map](#display-register-map-published-specification) (`WID`, `CMAP`, `GMAP`, `CRS_*`) and the crime repository's pixel layout table. Per pixel, the cursor wins when opaque, then the overlay when non-zero, then the normal planes (spec p. 17). Cursor pixels bypass the gamma map, overlay pixels always pass it, and other pixels pass unless the gm bit of their window entry is set (pp. 17 to 18). Normal layouts (p. 13): RGB8 red 31:24, green 23:16, blue 15:8, with an 8-bit alpha field in 7:0 (the alpha pins are marked for future use, p. 3); RGB5 red 14:10, green 9:5, blue 4:0; RGB4 red 15:12, green 11:8, blue 7:4; RG3B2 red 7:5, green 4:2, blue 1:0. I12 is a 12-bit index in 11:0 and I8 an 8-bit index in 7:0. I12 pixels index colour-map entries 0 to 4095, and I8 pixels index a 13-bit entry made of the 5-bit cm field and the 8-bit index (p. 17). Components of 2 to 5 bits widen by bit replication (p. 18). Dither, rounding and the rest of the compositing arithmetic are not described by the specification: unknown; would be settled by a revision 2 or implementation-level specification.
- **Algorithms.** The window-ID matching key and the dot-clock PLL coefficients (read from the shipped format files; the equation is below) are in the crime repository ([coefficients](https://github.com/jamesbraid/crime/blob/main/devices/gbe/gbe.md#dot-clock-coefficients-of-the-shipped-formats), [matching key](https://github.com/jamesbraid/crime/blob/main/devices/gbe/gbe.md#the-window-id-matching-key)); the specification states the equation, output = input x M / (N x 2^P), the 20 MHz crystal and that M and N are dividers, and the registers hold each one less (section 2.13.1, pp. 30 and 31; established). With register values m and n the output is 20 MHz x (m + 1) / ((n + 1) x 2^P), and the register P holds the exponent itself. The maximum dot clock is 140 MHz (spec pp. 1 and 10; established). The shipped coefficient table lists dividers, not register values: the IRIX loader writes M - 1 and N - 1 (established, crime repository), and the table's values give each format's clock within 1.3 percent.
- **Errata and workarounds.** One workaround is known: the IRIX kernel and the PROM load a bit-reversed gamma table when the board strap reads 0. In the kernel, `crimeInitInfo` combines `CTRLSTAT` bits 12, 14, 16 and 18 and, while the flag `gbe_gammawar` is set, replaces it with 1 if all four read 0 and with 0 otherwise (`IP32boot/crime.a(crime_init.o)` 0x148 to 0x190); `crimeSetGammaRamp` passes each byte through a bit-reversal table when the flag is set (`crime_retrace.o` 0x28b8 to 0x2914); and `crime_init` clears the flag when the board-record byte at +0x2e is 0x82 to 0x84 (`crime.o` 0x5388 to 0x56ac). Established. The PROM's version, which differs for one panel code, is in [board strap and the gamma ramp](../../software/firmware/ip32/prom-firmware-gbe.md#board-strap-and-the-gamma-ramp). No erratum sheet is held. Unknown: workarounds in other drivers; would be settled by SGI revision notes for the part.
- **Board wiring.** The ten I/O pins `io_0` to `io_9` carry a four-bit board strap on `io_3` to `io_6` (bits 12, 14, 16, 18 of `CTRLSTAT`); 56 of 56 published `gfxinfo` captures show board number 2 (established on that population, fixed wiring inferred). `io_0` to `io_2` and `io_7` to `io_9` are unknown; would be settled by a board schematic. The flat-panel bus and the dual-channel option port are described in [the crime repository](https://github.com/jamesbraid/crime/blob/main/devices/gbe/flat-panel-1600sw.md) and in the register entries for `I2CFP` above.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Display register map](#display-register-map-published-specification) |
| reset values | Unknown: revision 2 reset values (revision 1.1 is in the [display register map](#display-register-map-published-specification) and the [behaviour summary](#behaviour-summary)); settled by a revision 2 specification or errata |
| bring-up sequence | [Behaviour summary](#behaviour-summary) and the [early stop routine](#early-stop-routine-early_gbe_stop-ip32-kernelo) |
| interrupts | [Line-compare interrupts and the shadow copy](#line-compare-interrupts-and-the-shadow-copy-what-shipped-software-arms) |
| DMA and descriptor formats | [Behaviour summary](#behaviour-summary) |
| byte order | [Behaviour summary](#behaviour-summary) |
| error behaviour | Unknown: the bus response to a display fetch outside populated memory and the effect of the FIFO reset bits during DMA (known parts in the [behaviour summary](#behaviour-summary)); settled by a hardware test or a revision 1.1 page on read errors |
| timing and ordering | [Line-compare interrupts and the shadow copy](#line-compare-interrupts-and-the-shadow-copy-what-shipped-software-arms) and [behaviour summary](#behaviour-summary) |
| revision differences | [Behaviour summary](#behaviour-summary) |
| software expectations | [Behaviour summary](#behaviour-summary) and [early stop routine](#early-stop-routine-early_gbe_stop-ip32-kernelo) |
| pixel formats and arithmetic | [Behaviour summary](#behaviour-summary) and [display register map](#display-register-map-published-specification) |
| algorithms | [Behaviour summary](#behaviour-summary) |
| errata and driver workarounds | [Behaviour summary](#behaviour-summary) |
| board wiring | Unknown: what `io_0` to `io_2` and `io_7` to `io_9` drive (the rest is in the [behaviour summary](#behaviour-summary)); settled by a board schematic |

Checklist: complete

## Cold read

Last read at b2da868a4cdb on 2026-12-24: 2 gaps fixed, 18 hardware-only, 47 model approximations listed below.

- CTRLSTAT bit 4 (sense_n) reads 1 after reset; the spec gives no reset. Partial: the level sense_n takes at reset.
- DOTCLK bit 20 starts the clock when set, the drivers' sense, not the BYP name. Partial: which sense bit 20 has.
- DOTCLK oor and ool: out of range sets both bits and locked clears both, the reverse of the p. 32 table. Partial: the sense the silicon uses.
- DOTCLK oor and ool reset to 1; the spec gives no reset. Partial: their power-on values.
- PLL lock window is the Linux VCO range, 80 to 220 MHz; the spec leaves the thresholds TBD. Partial: the lock thresholds.
- No 140 MHz limit: rates above the spec's maximum run. Partial: what the silicon does above 140 MHz.
- Counter period is the programmed total, one count fewer than the p. 19 sketch. Partial: which period the silicon counts.
- Freeze keeps the counters and clock phase, credits no frozen time and raises no interrupt on unfreeze. Partial: the freeze effect on phase and interrupts.
- VT_6 bits 1 and 3 force the sync low even when the invert bit is set; the spec gives the invert level (pp. 19, 39).
- Composite sync ignores CTRLSTAT bit 27 (p. 36) and is the XOR of the syncs unless VT_6 forces it.
- Each vertical event pulses once when its line starts. Partial: edge or level on the compare.
- vt_frmlock at or above vt_maxy: above is ignored, equal selects line 0. Partial: that case on the silicon.
- A rising frame-lock edge leaves at most one preset pending until the next line wrap, with no input synchroniser modelled. Partial: the synchroniser delay, so which wrap takes an edge that arrives near one.
- Shadow copies and the list fetch happen on the first dot of the vt_vblank_on line. Partial: which edge copies the shadows.
- Pixel enable ANDs the horizontal and vertical windows, not the OR of p. 20. Partial: how the silicon combines them.
- The horizontal pixel-enable window starts 19 dots after the VT_13 on value and runs 2 dots longer than programmed. Partial: the pipeline offset.
- Plane pixels are one stream through the pixel-enable window, so a window of another length from the plane width wraps rows. Partial: how the silicon maps the window to plane rows.
- Dots outside the pixel-enable window show the colour of pixel value 0 for their DID, and the cursor is still drawn. Partial: what the silicon outputs outside the window.
- DID presets follow p. 40, with DID x 0 falling 20 dots after the VT_17 x match and 1 added to DID y. Partial: which preset and offset the silicon uses.
- DID fetch reads only the consumed prefix of each line table. Partial: whether hardware reads further.
- FIFO-reset bits hold a plane at zero and discard its fetched list. Partial: assert time and effect during DMA.
- Live writes to OVR_1, FRM_2 and DID change the live word at once and are overwritten at the next blank; before then only the OVR_1 and FRM_2 enable bits affect the picture. Partial: the silicon's response to a live write.
- Normal-plane tile lists use the overlay entry rules (32-byte start, 8 KiB limit, zero entry). Partial: whether the normal fetch shares them.
- A plane row at or past the FRM_1 height latches a plane fault that gives zero pixels for that plane until the next list fetch. Partial: whether the silicon latches anything.
- A plane list crossing an 8 KiB boundary, a depth field of 3 or an rhs above 15 gives zero pixels until the next fetch. Partial: the silicon's response to those values.
- Refused DMA gives zero pixels and nothing past the refusal. Partial: the bus response to a fetch outside populated memory.
- Legacy DMA window accepts 0x00000000 to 0x0fffffff, which the CRIME table lists as reserved for GBE. Partial: whether the O2's CRIME answers it.
- No DMA queue or burst model. Partial: the outstanding-request limit, 8 or 16.
- Cursor drawn without the spec's (31, 31) offset, with a fixed 54-dot horizontal lead. Partial: what lead the silicon uses.
- Cursor position decoded as 12-bit two's complement from each 16-bit half. Partial: the field width the silicon decodes.
- WID, CMAP, GMAP and cursor RAM read zero before any write. Partial: their power-on contents.
- CMFIFO reads 0 at revision 1 and 63 at revision 2, with no FIFO behind it. Partial: the value an empty FIFO reads.
- Colour-map writes take effect at once, not during blanking through the 64-entry FIFO.
- A window half supplies the low bits of the type's input; a half too narrow for its type is refused. Partial: the half layout.
- Undefined register bits read as zero. Partial: the value those bits read.
- Unmapped offsets inside the 16 MiB window read 0xffffffff and writes are dropped. Partial: what an unmapped offset returns.
- Register accesses that are not aligned 32-bit words get a bus error. The spec says only that accesses must be 32 bits. Partial: the bus response the silicon gives to a narrower access.
- VC_8 reads return 0. Partial: the value a read of VC_8 returns.
- Capture DMA enables are stored and logged as unsupported; no capture runs and the model never sets vc_fieldcorrupt or vc_eof itself. Partial: what capture does and when those bits set.
- DOTCLK writes that set bits 25:24 are refused, and the whole write is dropped, M, N and P included. The page gives no effect for those bits. Partial: their effect on the silicon.
- SYSCLK reads 8 always and no write is stored; a write that changes bits 14:8 or 3:0 from reset logs LOG_UNIMP. The page lists vgain, cgain and divsel as reset-zero fields. Partial: whether the silicon latches them.
- CTRLSTAT pclksel value 2 is stored and logs LOG_UNIMP; the page lists only 00, 01 and 11. Partial: what source 2 selects.
- An on/off pair with a field outside the counter period, or a zero period, holds its signal low until a related register changes. Partial: the silicon's output for such pairs.
- While the counters are not frozen, writes to VT_0 or VT_1 reduce the stored counters modulo the new periods. Partial: the silicon's counter state after a period change.
- The o2 machine supplies a 20 MHz TTL pixel clock. Partial: which clock input a fitted board uses.
- Ten auxiliary pins read from model inputs, with no board wiring. Partial: wiring of io_0 to io_2 and io_7 to io_9.
- I2C reset writes drive both lines low, a set bit pulling its line low. Partial: the bus level a 1 bit produces.
