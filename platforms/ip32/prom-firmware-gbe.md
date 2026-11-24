# O2 PROM `firmware` segment: GBE display bring-up, the display operations table and the uncached tile pool

What the 4.18 `firmware` segment does to bring up the O2's display back end (GBE) and the CRIME rendering engine at start-up,
which operations it hands the console driver for drawing, and how it hands out 64 KiB uncached tiles. The segment layout and load
map are in [prom-software.md](prom-software.md); the start-up chain that calls these routines is in
[prom-firmware-start.md](prom-firmware-start.md). GBE register names and the specification's field layouts are in
[devices/gbe/README.md](../../devices/gbe/README.md); the CRIME rendering engine is in [devices/crime/README.md](../../devices/crime/README.md).
The two i2c buses that GBE exposes (monitor DDC and flat panel) are on [prom-firmware-video-i2c.md](prom-firmware-video-i2c.md).

Sources and grades: as on [prom-firmware-env.md](prom-firmware-env.md). **PROM 4.18** `firmware` segment (sha256 `11230c35...`),
read as flat code at `0x81000000`; addresses are run-time addresses. 4.8 (sha256 `820585be...`) was spot-checked where a statement says
so. **Established** means read in the instructions of the whole routine or table and re-read in review. **Inferred** means a reading of
what a value means, or code that was read but not re-read in review. **Model behaviour** is what a run of the shipped code on a QEMU
model showed (console `d`, AutoLoad `No`); it is not hardware evidence. A run of a routine "under an instruction-level emulator against the
stock code" shows what the shipped instructions do, not what the hardware does. Register names follow the GBE specification as
recorded on the GBE page, and the public Linux `gbefb` and NetBSD `crmfb` drivers where the specification gives none.

The text came from a differential rebuild study of the 4.18 segment and was independently reviewed (see Review below). Three of the study's
descriptions of bring-up steps mislead and are not used here: the routine that resets the rendering engine's frame-buffer tables is not
a timing routine, the routine that builds the frame buffer's tile tables is not a colour-map routine, and the routine that loads the gamma
ramp is not an output-enable routine.

## Where it sits in the start-up (established)

The init chain at `0x81000498` calls, in order: an empty hook (`0x81000490`), `dma_tile_pool_init` (`0x81002b30`), `display_init(reason)`
(`0x8100dde4`), the service initialisation (`0x81016950`), `apply_av_timing` (`0x81002708`, see
[prom-firmware-video-i2c.md](prom-firmware-video-i2c.md)), memory sizing and the memory clear. `display_init` runs on every boot.

## State

All are words or bytes in the firmware's data, reached by the routines below.

| Address | Content | Grade |
|---|---|---|
| `0x81060a80`, `0x81060a84`, `0x81060a88` | uncached bases of the rendering engine (`0xb5000000`), CRIME (`0xb4000000`), GBE (`0xb6000000`) | established |
| `0x81060a90` | the text `CRM`, in a 16-byte field | established |
| `0x81060ab0`, `0x81060ab2` | width and height in pixels, copied from the chosen timing entry | established |
| `0x81060abe` | flat-panel identity code (0 when none) | established |
| `0x81060ac0` | pointer to the chosen entry of the timing table | established |
| `0x81060af4` | 128-byte buffer the monitor scan fills | established |
| `0x81060b78`, `0x81060b7c`, `0x81060b80`, `0x81060b84` | the four frame words: tile geometry, `height << 16`, tile list address `0x00d60000`, control `0x00d60001` | established |
| `0x810557c0` | "panel present" flag | established |
| `0x810557c4` | result of the probe of the device at i2c address `0x7f` on the panel bus (1 when it answers) | established |
| `0x810557c8` | cached GBE revision (CTRLSTAT bits 3:0, read once) | established |
| `0x81054260` | the "start flag": 1 once the entry stub has run (the stub stores it at `0x8100007c`); gates every write that touches the rendering engine's tables | established |
| `0x810720c0`, `0x810720c4`, `0x810720c8` | pen x, pen y, pen colour of the drawing operations | established |

One byte at `0x81060ab8` is stored last by the register-mapping routine from four CTRLSTAT bits (12, 14, 16, 18) after the register has been masked
with `0x300aa000`. Those four bits are outside the mask, so the byte is always zero (established).

## `display_init(reason)` (`0x8100dde4`; established)

1. Map the registers (below).
2. `getenv("console")`. The display is wanted when the variable is set and starts with `g` or `G`. When it is set and starts with anything else,
   the console jumper decides: the routine at `0x81023e58` reads the MACE ISA word at `0xbf31000c` and answers yes when bit 1 is clear. A null variable
   never wants the display, and the jumper is not read then.
3. Read the low word of CRIME's ID register (`0xb4000004`). Only the value `0xa1` (the O2's CRIME) goes on; any other value ends the routine.
4. Quiesce. If the display is wanted: choose the timing, reset the rendering engine's tables, load the gamma ramp, freeze or unfreeze the timing counter, build
   the frame-buffer tile tables, program the timing and DMA, finish (cursor). If not: when a flat panel was found, call the panel-off routine of the i2c module
   (`0x8101120c`, or `0x81011230` for panel code `0x84`), then write `0x80000000` to VT_0 (`0x10000`, the counter register with the freeze bit) and `0x020aa000` to CTRLSTAT.
5. `getenv("no_gbe_reset_war")`. When unset or empty, run the reset-war probe. 4.8 has no such variable and no probe.

Model behaviour: with console `d` and the jumper bit clear the jumper test answers yes, so the model boot runs the whole bring-up although the console is serial.

## Register map as the PROM uses it (offsets from the GBE base `0xb6000000`)

Names are the GBE specification's where the GBE page has the register (VT_0 to VT_19, OVR_0 to OVR_2, FRM_0 to FRM_3, DID, DID_SHADOW, WID, CMAP, CMFIFO, GMAP, CRS_0, CRS_1, CRS_CM,
CRS_GLY); the second column gives the name used on this page.

| Offset | Name here | GBE page name | What the PROM does with it |
|---|---|---|---|
| `0x0` | CTRLSTAT | CTRLSTAT | read; `0x020aa000` stored when `value & 0x300aa000` is zero; `0x300aa000` once the display is on; `0x000aa000` or `0x020aa000` when it is off |
| `0x4` | DOTCLOCK | DOTCLK | masked to its low 16 bits, then the final value (below) |
| `0x10000` | VT_XY | VT_0 | bit 31 freezes the counters; written 0 to unfreeze or `0x80000000` to freeze |
| `0x10004` | VT_XYMAX | VT_1 | 0, then `vtotal << 12 | htotal` |
| `0x10008` | VT_VSYNC | VT_2 | vsync start in bits 23:12, end in bits 11:0 (timing entry `+0x24`, `+0x26`) |
| `0x1000c` | VT_HSYNC | VT_3 | hsync start and end (`+0x1a`, `+0x1c`) |
| `0x10010` | VT_VBLANK | VT_4 | vblank start and end (`+0x20`, `+0x22`) |
| `0x10014` | VT_HBLANK | VT_5 | start `(hblank_start + htotal - 5) % htotal`, end `hblank_end - 3` |
| `0x10018` | VT_FLAGS | VT_6 | `&= 0x7d` for panel code `0x84` only |
| `0x10028`, `0x1002c`, `0x10030` | FP_HDRV, FP_VDRV, FP_DE | VT_10, VT_11, VT_12 | panel constants, see below |
| `0x10034`, `0x10038` | VT_HPIX_EN, VT_VPIX_EN | VT_13, VT_14 | `0xffffff` first, then the real windows |
| `0x1003c`, `0x10040` | VT_HCMAP, VT_VCMAP | VT_15, VT_16 | `(+0x16) << 12 | (+0x18)`; `(+0x20) << 12 | (+0x22)` |
| `0x10044`, `0x10048`, `0x1004c` | DID, CRS, VC start | VT_17, VT_18, VT_19 | derived from the blanking edges (see below) |
| `0x20000`, `0x20004`, `0x20008` | overlay width, status, control | OVR_0, OVR_1, OVR_2 | `0x2000` then 0; read; bit 0 cleared |
| `0x30000`, `0x30004`, `0x30008`, `0x3000c` | frame size in tiles, in pixels, status, control | FRM_0, FRM_1, FRM_2, FRM_3 | see tile tables |
| `0x40000`, `0x40004` | DID status, control | DID, DID_SHADOW | read bit 16; bit 16 cleared |
| `0x48000` | mode registers | WID | 32 words set to 3 |
| `0x50000`, `0x58000` | colour map, colour-map FIFO status | CMAP, CMFIFO | entry write; poll |
| `0x60000` | gamma map | GMAP | 256 words |
| `0x70000`, `0x70004`, `0x70008`, `0x7000c`, `0x78000` | cursor position, control, two colours, glyph RAM | CRS_0, CRS_1, CRS_CM, CRS_GLY | see Finish |

Rendering engine (`0xb5000000`), established: interface buffer `0x400` (read for its bit 0) and `0x408` (written 0 at reset), frame-buffer translation tables A, B, C at `0x1000`, `0x1200`, `0x1400`,
pixel pipeline `0x2000` to `0x21f8`, queue status `0x4000` (depth in bits 24:18). Registers are written as words except the table entries and the pipeline-clear block,
which are doublewords. The CRIME page documents `0x400` as write-only with no field layout; the PROM reads it and takes bit 0 as the CRM revision (`0` revision B, `1` revision C
in the display controller's node name `SGI-CRM, Rev B` or `Rev C`, built by the node installer at `0x8102f8d0`; any other value would give `Rev ?`). The register's meaning is **unknown**; the read is established.

## Bring-up steps (established; addresses are routine entries)

**Register mapping** (`0x8100c4a0`). Stores the three bases, copies `CRM` into the 16-byte field, reads CTRLSTAT, and when `CTRLSTAT & 0x300aa000` is zero writes `0x020aa000`.

**Quiesce** (`0x8100db6c`). Reads CTRLSTAT and masks `0x300aa000`. Only when the result is `0x300aa000` or `0x000aa000` and VT_XY bit 31 is clear does it act. It clears bit 0 of the
overlay control (OVR_2), bit 0 of the frame control (FRM_3) and bit 16 of the DID control (DID_SHADOW), with a 1000 us delay after each. It then polls up to 10000 times, 10 us apart, until the three live
words (FRM_2 bit 0, OVR_1 bit 0, DID bit 16) all **read 1**, then writes `(stored frame control & ~1) + 0x20` to FRM_3 and polls up to 20000 times, 10 us apart, for FRM_2 to equal that value.
The wait for 1 is the opposite polarity of the kernel's equivalent routine as recorded on the GBE page (`early_gbe_stop` polls until the enables read clear); the question is listed in
[questions/ip32-prom-firmware.md](../../questions/ip32-prom-firmware.md). Model behaviour: with CTRLSTAT `0x03ffffd1` and VT_XY frozen, quiesce makes two reads and nothing else (CTRLSTAT and VT_XY).

**Timing choice** (`0x8100c6cc`). Scans the monitor over DDC into the buffer at `0x81060af4` (see the i2c page). When the EDID header check fails, the `monitor` variable decides:
unset, `h`, `H` or any other text gives timing entry 9 (1280 by 1024, 59.94 Hz, 107.245 MHz); `l` or `L` gives entry 4 (1024 by 768, 60.004 Hz). With a valid EDID, the established-timing
bytes at offsets `0x23` and `0x24` and bit 0 of rendering-engine `0x400` choose the entry (routine `0x8100c584`; not run by any model, read in the instructions only). The panel probe then
overrides: identity `0x82` gives entry 4, `0x83` entry 9, `0x84` entry 15 (1600 by 1024 at 50 Hz), each setting "panel present"; any other value clears it. The probe of the device at i2c address `0x7f`
on the panel bus is stored at `0x810557c4`. Width and height come from the entry. Model behaviour: the model boot takes the `monitor` path with no panel and chooses entry 9.

**Rendering-engine reset** (`0x8100c860`). Writes 0 to `0x408`, waits 10 us, zeroes `0x2000` and `0x2008`. When the start flag is set it then zeroes 16 doublewords at stride `0x20` in each of the three tables, in
four doubleword columns each (`+0`, `+8`, `+0x10`, `+0x18`), and eight doublewords at `0x2020` to `0x2058` in steps of 8.

**Gamma ramp** (`0x8100d1ac`). Waits 10 us, reads CTRLSTAT once, and writes 256 words at `0x60000 + 4n`, each `v << 24 | v << 16 | v << 8`. `v` is `n`, except when the panel code is neither `0x82` nor `0x83`
and CTRLSTAT bits 12, 14, 16 and 18 are all clear, in which case `v` is the byte `n` with its bits reversed. Those four bits are the data bits of the GPIO pins io_3 to io_6 in the specification's CTRLSTAT layout;
reading them as input sense lines is **inferred** (their output-enable bits 13, 15, 17, 19 are set in the `0x..aa000` pattern). Model behaviour: CTRLSTAT bits set, identity ramp.

**Tile tables** (`0x8100cb38`). Zeroes the first colour-map word (`0x50000`). Rows are `(height + 0x7f) >> 7`, tiles per row `(width + 0x1ff) >> 9`. Each tile has the 16-bit number `0xd7 + index` (tile addresses
start at `0x00d70000`, 64 KiB each, the index counting across rows). The numbers are stored as halfwords at `0xa0d60000` (uncached view of the list address `0x00d60000`). When the start flag is set they are
also packed four to a doubleword with each number's bit 15 set into the translation table at `0x1000 + 8 * slot`; each row uses four slots, starting at slot `4 * row`. Full groups of four go first; the
rest of the row is packed from the top with the filler `0x80d5` for the unused positions, so a row of three tiles gives `0x80d780d880d980d5` and a row whose tile count is a multiple of four still ends in an
all-filler doubleword (`0x80d580d580d580d5`). Then the frame words: FRM_0 value is `((width & 0x1ff) >> 5) & 0x1f`; when that quotient is zero the tile field is `tiles << 5 & 0x1fe0`, otherwise `(tiles - 1) << 5 & 0x1fe0`
is ORed in (the second form for widths that are not a multiple of 512); FRM_1 value is `height << 16`; list `0x00d60000`; control `0x00d60001`. The pixel pipeline is set for a full-screen rectangle:
`0x20d0` zero, `0x2018` `0xf8`, `0x21b8` `0xffffffff`, `0x2070` zero, `0x2074` `(width - 1) << 16 | (height - 1)`, `0x2060` `0x03020000`, `0x29f0` and `0x21f8` zero. With the start flag set the 32 mode words at `0x48000` are written 3.

**Timing and DMA** (`0x8100d430`), in order:

1. DOTCLOCK `&= 0xffff`; VT_XYMAX 0.
2. The six interval registers (VT_VSYNC, VT_HSYNC, VT_VBLANK, VT_HBLANK, VT_HCMAP, VT_VCMAP): each is two 12-bit halves from the timing entry (see the table below).
3. The flat-panel registers. When "panel present" is 1 and the panel code is `0x82`, `0x83` or `0x84`, four constants are chosen: `0x82` gives `0x326 0x303 0x300 0x400`, `0x83` gives `0x429 0x400 0x400 0x500`,
   `0x84` gives only the last two (`0x401 0x640`), and any other code under "panel present" gives `0xfff` for all four. Then, when the probe at `0x810557c4` is non-zero, FP_DE is `0xfff000`, FP_HDRV `((width + 2) & 0xfff) << 12 | 2`, FP_VDRV
   `((height + 1) & 0xfff) << 12 | 1`. When it is zero: for panel `0x84`, FP_HDRV is `0x640 & 0xfff` and FP_VDRV `0x401 | 0x1000` with `VT_FLAGS &= 0x7d`; for every other code, FP_DE is `(c2 & 0xfff) << 12 | (c1 & 0xfff)`, FP_HDRV `c4 & 0xfff`, FP_VDRV `((c3 + 1) & 0xfff) | 0x1000`, where `c1..c4` are the four constants in the order listed
   above. With no panel at all `c1..c4` are never set: see Known defects.
4. DID, CRS and VC start words (`0x10044` to `0x1004c`) from the blanking edges, FRM_0 and FRM_1 from `0x81060b78` and `0x81060b7c`, then DOTCLOCK
   `(n - 1) << 8 & 0x3f00 | (p & 3) << 14 | (m - 1) & 0xff | 0x100000` (`m`, `n`, `p` from the timing entry's last three halfwords), and an 11000 us delay.
5. VT_VPIX_EN and VT_HPIX_EN `0xffffff`; VT_XYMAX `vtotal << 12 | htotal`; FRM_0 written with bit 15 set and then plain; overlay width `0x2000` then 0; frame control from `0x81060b84`; DID control 0.
6. A poll of FRM_2 bit 0 with a 1 us delay (the count depends on time), then a wait without delay until VT_XY sits in the first half of a horizontal or vertical blank interval (`0x8100dd4c`).
7. The pixel-enable windows; then, when CTRLSTAT `& 0x020aa000` equals `0x020aa000`, the panel-on routine when a panel is present (`0x810110b8`, or `0x810111c4` for panel code `0x84`), and CTRLSTAT := `0x300aa000`.

**Finish** (`0x8100d358`). Cursor colours `0xffffff00` and `0xff000000` (CRS_CM words), position 0, 32 words of the cursor picture copied from the firmware's data (`0x810587b0` to `0x81058830`), the rest of the glyph RAM zeroed, cursor control 0.

**Reset-war probe** (`0x8100d2e0`, 4.18 only). Saves glyph RAM word 0 (`0x78000`), writes `0xdeadbeef`, reads it back; equal restores the saved word, different calls the error blinker (`0x81004e50`), which stores `0x800` to CRIME `0xb4000008` forever.

**Freeze or quiesce** (`0x8100dabc`). When VT_XY bit 31 is clear, quiesce. Otherwise write 0 to VT_XY and up to 100 times wait 1 us and check bit 31 gone (rewriting 0 while it stays).

## Timing table (`0x810554c0`, sixteen `0x30`-byte entries; established)

Each entry: `+0` id, `+4` flags, `+8` width, `+0xa` height (halfwords), `+0xc` refresh in milli-Hz, `+0x10` pixel clock in kHz, then ten halfwords from `+0x14` (htotal, hblank start, hblank end, hsync start, hsync end, vtotal,
vblank start, vblank end, vsync start, vsync end), then `m` (`+0x28`), `n` (`+0x2a`), `p` (`+0x2c`) and a pad halfword. Entries 0, 12 and 14 hold only their id. Entry 13 (flags 2) is 1280 by 492 for stereo. The entries the PROM
can choose: 4 (1024 by 768, 60.004 Hz), 9 (1280 by 1024, 59.94 Hz, `m` 16, `n` 3, `p` 0), 15 (1600 by 1024, 50 Hz). Other entries are 640 by 480 (1), 800 by 600 (2, 3), 1024 by 768 at 70 and 75 Hz (5, 6), 1280 by 1024 at 48, 50, 72 and 75 Hz (7, 8, 10, 11).
4.8's table starts at `0x81054790`: entries 0, 12 and 14 are the same, entry 15 is absent, and every other entry has different `m`, `n` and `p` (entry 9 has `m` 177, `n` 33, `p` 0) with the same totals and edges. The DOTCLOCK formula above is the same in 4.8.

## Display operations table (ten entries from `0x8105f1d4`; the word before it, `0x8105f1d0`, is 10)

The console driver reaches the display through this table. Every operation takes the rendering-engine base as its first argument and does nothing unless it equals the stored base. The drawing ones wait until bits 24:18 of the queue status (`0x4000`) are below the word at `0x8105f1d0` (10); when the start flag is clear
they first zero `0x2000` and `0x2008`. Rows are flipped: y is stored as `height - y`.

| Entry | Address | Operation | Grade |
|---|---|---|---|
| +0x00 | `0x81039bd0` | display on (flag 0) or off (non-zero): when a panel was found, the panel-on routine `0x810110b8` or panel-off `0x8101120c` (the same for panel code `0x84`, unlike `display_init`); cursor control 1 or 0; CTRLSTAT `0x300aa000` or `0x000aa000` | established |
| +0x04 | `0x81039c88` | set the colour byte in all four lanes of `0x20d0` and `0x3018`; stored at `0x810720c8` | established |
| +0x08 | `0x81039cb4` | set colour-map entry `n` to `r << 24 | g << 16 | b << 8` after waiting on CMFIFO (see below) | established |
| +0x0c | `0x81039d88` | fill a rectangle | inferred, read once |
| +0x10 | `0x81039e6c` | draw a pixel | inferred, read once |
| +0x14 | `0x81039f18` | move the pen (stores x, y at `0x810720c0`, `0x810720c4`) | established |
| +0x18 | `0x81039f30` | draw a glyph (up to 16 or 32 wide, or in 16-pixel chunks; one stippled line per row) and advance the pen | inferred, not re-read |
| +0x1c | `0x8103a258` | copy a rectangle, four directions by the signs of the displacements | inferred, not re-read |
| +0x20 | `0x8103a5a8` | return the screen width and height through two pointers (eight instructions) | established |
| +0x24 | `0x8103a5c8` | set the cursor position: CRS_0 (`0x70000`) = `(y << 16 & 0x0fff0000) | (x & 0xfff)` | established |

Colour-map FIFO wait: the revision cached at `0x810557c8` (CTRLSTAT bits 3:0) chooses it. Below 2, the routine waits for CMFIFO bits 5:0 to read 0; from 2 up it waits for them to read `0x3f`. The GBE specification
says the field counts free entries, so for revision 1 (the revision the specification describes) the wait on 0 is not what a count of free entries would suggest; **unknown**, listed in the question page.

The cursor operation starts at the word after the size routine's delay slot (`0x8103a5c4`), with no padding between them. A tool that takes the size routine to run to the next gap swallows the cursor operation and sees nine entries.

## DMA tile pool (`0x81002b30` to `0x81002c6c`; established)

`dma_tile_pool_init` sets head and start to `0xa1100000`, links 21 tiles of 64 KiB (the last link is 0), and sets the end to `0xa1250000`. `0x81002bac` pops the head (0 when empty). `freeTile(tile)` (`0x81002bdc`) checks that the tile lies inside
the pool and is 64 KiB aligned; when not, it calls the panic routine with `freeTile: invalid tile address` and carries on. It then stores a doubleword 0 to CRIME `0xb4000200` (memory control), clears the 64 KiB tile and pushes it on the list. The head, start and end are the first three words at `0x81060000`.
Model behaviour: the model run showed the init's link stores; pop and `freeTile` were not run.

## Known defects in the shipped PROM

- **Panel registers written from stale stack words (4.18).** With no panel (and the probe at `0x810557c4` reading 0), the flat-panel register code at `0x8100d6cc` reads the four constants `c1..c4` from the routine's own stack frame without ever having stored them. The frame overlaps the locals the tile-table routine left
  behind, so the values are not random: `c1` is the row count `(height + 0x7f) >> 7`, `c2` the tiles per row, `c3` the remainder `tiles & 3` and `c4` the number of tiles in full groups of four (`tiles - tiles & 3`), read from `0x28`, `0x2c`, `0x30`, `0x34` of the frame. For the default 1280 by 1024 timing they are `8 3 3 0`, which writes FP_DE `0x3008`, FP_HDRV 0
  and FP_VDRV `0x1004`. Other resolutions give other values (1024 by 768: `6 2 2 0`, FP_DE `0x2006`). Established by reading both routines and the frame sizes (`0xd0` and `0x50`, below a caller frame of `0x20`); the values for 1280 by 1024 also match a model run. Whether the real GBE cares about these flat-panel edges
  with no panel attached is **unknown**.
- **A CSI sequence with more than four parameters overruns the terminal record (4.18).** The text terminal on the framebuffer keeps its CSI parameters in five halfwords at record offsets `+0x66` to `+0x6e`, and the parameter index in the fifth (`+0x6e`). The parser (`0x810329b8`) increments the index on `;` and accumulates digits into
  `param[index]` with no bound check. A fifth parameter's digits therefore rewrite the index itself, and a sixth and later parameter writes into the flags (`+0x70`), the attribute word (`+0x72`) and then the 40 line pointers (`+0x74`). Established from the instructions (`0x81032b58` to `0x81032bb4`); the study reports the same stores under an instruction-level emulator run against the stock code, which was not repeated in review.
  The terminal itself has no page here; the finding is recorded because any emulation that gives the shipped PROM an escape sequence with five or more parameters will corrupt state in the same way.

## Identity values the PROM checks, and the board strap (software expectations)

What the 4.18 PROM requires of CRIME and GBE, and what it does with the GBE strap bits. These are software expectations (what the shipped code
accepts), not statements of what each chip revision reads. Method: the whole 4.18 flash image (first-stage loader, `post1`, `firmware`) was
disassembled and searched for loads from the CRIME block (`0xb4000000`) and the GBE block (`0xb6000000`) and for immediate compares with the ID
values; code that reaches a block through a pointer loaded from data is covered only where a page here follows it. 4.8 (`820585be...`) was not
available to this pass and is not covered.

| What | PROM expectation | Where | Grade |
|---|---|---|---|
| CRIME ID, low word at `+4` | must equal exactly `0xa1` (ID `0xa`, revision 1) for `display_init` to go past its first step; any other value, including `0xa0` (the specification's earlier part, revision 0), ends the routine with the display untouched, so the console stays on the serial port | `0x8100de3c` load (`lw` at offset 4 of `0xb4000000`), `0x8100de40` compare (`li 161`), `0x8100de44` exit branch to `0x8100df3c` (stack pop and return) | established |
| CRIME ID revision nibble (bits 3:0 of the doubleword at `+0`) | zero skips the memory-transfer-engine clear of main memory; any non-zero nibble runs it. Copies of the helper (`ld` of the ID doubleword, `andi 0xf`): first stage `0xbfc06708`, called by the clear at `0xbfc061f0`; `firmware` `0x81004d9c`, called at `0x81007040` (`blezl` on the result); a third copy at `0x81006298` that no `jal` in the segment reaches | as listed | established |
| other ID compares | two more, both reading the ID low word at `+4` of `0xb4000000`. The routine at `0x8102f8d0` (`lw` at `0x8102f8dc`) compares with `0xa0` and with `0xa1`: `0xa0` stores 0 to the byte at `0x81060ab9` and returns with no graphics record built, `0xa1` builds a 14-byte identifier record named `SGI-CRM, Rev B` or `SGI-CRM, Rev C` (see the control-word bullet below) and stores 1 or 2 to the same byte, any other value returns. The routine at `0x8102fae0` (`lw` at `0x8102fb20`) calls `display_init` once when the low word is `0xa1` and the start flag at `0x81054260` is clear, and does nothing for any other value. The remaining `0xa0`/`0xa1` immediates in the flash are command bytes of the flash programmer (`0xbfc09670`, `0xbfc19494`, `0xbfc194c4`) | whole image, by a scan for the immediates | established for the three compares read; the search for further compares is a scan of the immediates and of `lui 0xb400` bases, not a proof of absence |
| CRIME error-status register (`+0x48` on CRIME 1.1, `+0x4048` on 1.5) | not touched at either offset by the register accesses reachable by base-plus-offset scan (offsets seen: `0x0`, `0x4`, `0x8`, `0x10`, `0x18`, `0x20`, `0x28`, `0x38`, `0x50`, `0x200`, `0x208`, `0x210`, `0x270`, `0x400`), so the PROM cannot tell the two locations apart | whole image | inferred (scan limited to direct offsets) |
| GBE `DEVICE_ID` (`+0x14`, reset value `0x666`) | never read. The only code that forms the GBE base is the register-mapping routine (`0x8100c4a0`, base stored at `0x81060a88`); no routine that loads that word reads `+0x14`, and neither the first stage nor `post1` touches `0xb6000000`. The PROM therefore accepts any value there | `0x8100c4c4` (the only `0xb6000000` constant), loads of `0x81060a88` | established |
| GBE chip revision, CTRLSTAT bits 3:0 | read once and cached (`0x810557c8`); below 2 and from 2 up choose the two colour-map FIFO waits (above). No revision is refused | `0x8100c4a0` | established |
| GBE `VT_INTR01`, `VT_INTR23` (`+0x10020`, `+0x10024`) | never written or read by `display_init` or the display operations table; no GBE line interrupt is armed by the PROM | `0x8100c4a0`-`0x8100dfff`, `0x81039bbc`-`0x8103a618` (no word access at offset 32 or 36 off a non-stack base) | established for those ranges |

**Rendering-engine control word, `+0x400` of `0xb5000000` (software expectation).** The PROM reads this word at two sites and tests only bit 0 of the result; it never stores to the offset (a base-plus-offset scan of the whole image found no store; not a proof of absence). The sites:

- `0x8102f954` (image offset `0x38c54`), in the routine at `0x8102f8d0` above: bit 0 clear builds the identifier `SGI-CRM, Rev B` and stores 1 to the byte at `0x81060ab9`; bit 0 set builds `SGI-CRM, Rev C` and stores 2. The third string, `SGI-CRM, Rev ?` (flag 0), is unreachable from this test, since the masked value is 0 or 1.
- `0x8100c594` (image offset `0x15894`), in the timing choice at `0x8100c584`: the byte at `0x81060b18` (offset `0x24` into the monitor-scan buffer at `0x81060af4`) is tested bit by bit, and bit 0 of the control word picks between two entries of the timing table for the bit that matched. The entry goes to the chosen-entry pointer at `0x81060ac0`. Flag bit 0: `0x810556d0` when the control bit is 1, `0x81055670` when it is 0. Flag bit 1: `0x810555e0` or `0x81055580`. Flag bit 3: `0x81055580` whatever the control bit says. Flag bits 6 or 7: `0x81055550` or `0x81055520`. The later arms (from `0x8100c668`) were not read. Every arm read returns 1.

So the PROM treats the control word's bit 0 as a board-revision discriminator (B or C) that no shipped code in the segment writes first. What the bit means in hardware is unknown; the IRIX kernel's first control word, `0x0fefff0a`, has bit 0 clear, which would read as revision B. A model that returns the last written value, and zero before any write, gives the PROM revision B and its first table of each pair. The earlier note that the PROM loads `+0x400` at image offsets `0x15894` and `0x38c54` is these two loads.

CRIME revisions seen by software: the specification's note gives ID `0xa` revision 0 for the earliest part and revision 1 for CRIME 1.1, and its ID-revision table (Table 5-8, PDF 5-26) gives the reset value of the ID field as `0xb` with revision 1 (a byte of `0xb1`), which neither the note nor this PROM's `0xa1` accepts; the table's `0xb` is a conflict with the note and with the shipped PROM that nothing here resolves (a typographical slip in the table is the likeliest reading, inferred). The specification does not give the nibble for other later parts; the IRIX kernel reads the upper word of the ID doubleword to tell 1.1, 1.3 and 1.4 apart (see the CRIME page). A 4.18 PROM, which
shipped years after the later parts, requires the low word `0xa1` and nothing else, so every part that boots it to a display must read `0xa1` there. **Inferred**:
the later parts differ only in the upper word (the kernel's discriminator), since a part reading any other low word would leave the display dark under this PROM.

### Board strap and the gamma ramp

The strap is CTRLSTAT bits 12, 14, 16 and 18, the data bits of the pins `io_3` to `io_6`. The PROM reads them in the gamma routine (`0x8100d1ac`) after
the pin directions were set by the register-mapping routine (`0x020aa000` stored when the clock-select and pin bits read zero, which makes bits 13, 15, 17 and 19 outputs-disabled, so the data bits are inputs).
It combines them to a non-zero test only; the strap's numeric value is never used.

- **Selection** (`0x8100d1c4` to `0x8100d1f4`, established): the table is the identity ramp when the panel code is `0x82` or `0x83`, or when any of the four bits is set. It is the bit-reversed ramp only when the panel code is neither `0x82` nor `0x83` and all four bits read 0. A panel code of `0x84` or "no panel" (code 0) therefore does not exempt.
- **Table** (`0x8100d1fc` to `0x8100d258`, established): entry `n` takes the byte `v` with the bits of `n` in reverse order (bit 7 to bit 0, bit 6 to bit 1, and so on: `0x01` gives `0x80`, `0x02` gives `0x40`, `0x03` gives `0xc0`, `0x80` gives `0x01`, `0xff` gives `0xff`), and is stored at `0x60000 + 4n` as `v << 24 | v << 16 | v << 8` (the low byte is 0). The identity case stores `n` the same way.
- **Meaning** (inferred): the reversed table is the PROM's counterpart of the IRIX kernel's workaround. The kernel's driver variable `gbe_gammawar` starts at 1, becomes 1 when the same four strap bits read all zero and 0 when any is set, loads the same 8-bit reversal table when set, and is cleared by its flat-panel request. Both software stages therefore apply the reversal when the strap reads zero and no flat panel is attached. The reversal makes sense only if the gamma RAM data bits reach the DAC in reverse order on boards with that strap; that is a reading of the two stages agreeing, not a stated fact (the kernel side is in the crime repository's GBE page). What the non-zero strap codes mean is unknown to both stages (neither uses more than zero versus non-zero).
- **O2 default** (software expectation): an O2 whose strap reads 0 and that has no panel gets the reversed ramp from the PROM, and the kernel then has to load the same ramp for the display to look linear. An emulator that reports the strap bits as 1 gets the identity ramp from both, which is the model behaviour recorded above (CTRLSTAT bits set, identity ramp).

## Not re-read in review

Fill, pixel, glyph and copy operations beyond their entry reads; the EDID path of the timing choice (`0x8100c584`); the colour-map and font set-up of the terminal, which are in the console driver, not this segment's display code; and the use of the display operations by the toolkit
(the table is referenced from the console driver). 4.8 was compared only for: the register-mapping routine (same), absence of the reset-war probe, the timing table, and the tile pool strings.

## Review (2026-11-23)

The text came from a differential rebuild study of the 4.18 `firmware` segment (a QEMU model trace, and instruction-level emulator runs of stock routines) and was reviewed independently of its author. The reviewer extracted the `firmware` segments of the held 4.18 and 4.8 images
(sha256 `11230c35...` and `820585be...`), rebuilt the run-time map from the load records, and disassembled the code. Re-read from the instructions: `display_init` and the jumper routine, the register-mapping routine, quiesce, timing choice, rendering-engine reset, gamma, tile tables, timing and DMA (all seven steps and the panel constants),
finish, the reset-war probe, freeze or quiesce, the timing table (all sixteen entries), the init chain, the tile pool (init, pop, free), the display operation table and its colour, colour-map, pen, size and cursor entries. About thirty claims were checked.

Corrections to the proposed text: the timing entries have **ten** halfwords of timings before `m, n, p`, not eleven; the display operations table has **ten** entries (the proposal listed nine and omitted the cursor operation at `0x8103a5c8`); the quiesce poll waits for the live words to read **1**
(the proposal gave no polarity); the word at `0x810557c4` is the result of the probe of the device at i2c address `0x7f` on the panel bus (the proposal called it a "panel start-up wait word" and, elsewhere, a "scan error word"); the stale-stack constants are not a one-capture observation but the tile-table routine's locals
(the proposal graded them as observed, one capture, and called the values 8 3 3 0 constant "in every capture"; they depend on the resolution); the colour-map FIFO wait depends on the chip revision, which the proposal stated but did not link to the specification's revision. The terminal's parameter handling was read only for the stock-bug finding above.

Not re-read, and therefore not graded established: the glyph and copy operations, the fill and pixel operations beyond their first instructions, the EDID path, and everything in the toolkit. Open items are in [questions/ip32-prom-firmware.md](../../questions/ip32-prom-firmware.md).

## Review (2026-11-24)

An independent re-read of the "Identity values the PROM checks" section against the 6.5.30 `ip32prom.image` (sha256 `11230c35...`), disassembled from the container (flash offset = segment offset + `0x9300`). Verdicts:

- Confirmed: `display_init` loads the CRIME ID low word, compares it with `0xa1` and returns without touching the display otherwise (a `bnel` whose target pops the frame); the check comes after the console-variable decision, so `console=g` does not bypass it. Confirmed: the revision helper (`ld` of the ID doubleword, `andi 0xf`) at `0xbfc06708` and `0x81004d9c`, and the call whose result a `blezl` tests at `0x81007040`.
- Wrong, fixed: the compare addresses of the first draft (`0x8100ddf0`, `0x8100ddf8`, `0x8100ddfc`) and the `display_init` entry `0x8100dd9c`. They sit `0x48` below the real instructions. `0x8100dd9c` is inside the preceding routine (a tile search that ends with `jr ra` at `0x8100dddc`); `0x8100dde4` is the entry, preceded by that return and called by `jal` from `0x8102fb44`. The same shift put the GBE base constant at `0x8100c47c` instead of `0x8100c4c4`, and the revision-helper call at `0x81006ff8` instead of `0x81007040`.
- Wrong, fixed: "no other ID compare". Two further routines compare the ID low word with `0xa0` and `0xa1` (table above). The CRIME README's statement that the PROM compares only with `0xa0` and `0xa1` was right; its helper address `0xbfc06808` was the flash offset, and the helper is at `0xbfc06708`.
- Resolved lead: the `+0x400` reads (image offsets `0x15894`, `0x38c54`) are the engine control word's bit 0, used as a revision B or C discriminator (bullets above the revision paragraph).
- Confirmed: the strap bits (`0x1000`, `0x4000`, `0x10000`, `0x40000` of CTRLSTAT, bits 12, 14, 16, 18), the panel-code exemptions `0x82` and `0x83`, the 8-bit reversal and the store of `v << 24 | v << 16 | v << 8` to `0x60000 + 4n` over 256 entries; the identity ramp for the exempt cases. The stated address ranges for the selection and table steps (`0x8100d1c4` to `0x8100d258`) are loose: the selection runs `0x8100d1e4` to `0x8100d23c` and the table `0x8100d244` to `0x8100d2cc`.
- Not verified: that the PROM never touches CRIME `+0x48` or `+0x4048`, never reads GBE `+0x14`, never touches `VT_INTR01` or `VT_INTR23`, and stores 0 to CRIME `+0x18` at cold start. A base-plus-offset scan with simple register tracking found no counter-example for the first three and did not find the `+0x18` store either; none of this is a proof. PROM 4.8 was not read.
- Open conflict: the specification's ID-revision table gives the ID field's reset value as `0xb` (see the revision paragraph above).
