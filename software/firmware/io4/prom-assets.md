# Everest (IO4) PROM visual assets: segments, logos, tagline, palette and fonts

The Everest IO4 PROM containers pack `JKSW`/`SEG2` `_LZW`-compressed segments for IP19 (R4400), IP21 (R8000) and IP25
(R10000). The unpacked segments carry the `Reality` (RealityEngine2 cursive) and `InfiniteReality` boot logos, the
corporate tagline, the boot-screen CLUT entries and three `Fontchar` bitmap fonts. This page gives the exact layout,
encoding and offsets so an extractor can be built from it. It carries no decoded bitmap, glyph or table bytes.

Sources and grades:

- **`io4prom.bin` (IRIX 6.5 base)**: `SGI Version 2.1 Rev A MIPS3, Sep 3, 1996`, 1,035,936 bytes.
- **`io4prom-2.1reva-19960221.bin`**: `SGI Version 2.1 Rev A MIPS3, Feb 21, 1996`, 1,029,914 bytes.
- **`io4prom-1.0reva.bin` (IRIX 6.0)**: `SGI Version 1.0 Rev A MIPS3, Jul 30, 1994`, 696,768 bytes.
- **Grades.** **Established**: read directly from the unpacked segment. **Inferred**: a reasoned reading.
  **Unknown**: not settled.

## `JKSW`/`SEG2` `_LZW` segments

Every segment uses Unix `compress` (`1f 9d 90`) and matches its 32-bit byte-sum header checksum (established).

### `io4prom.bin` (`2.1 Rev A`, Sep 3, 1996)

| Segment | File offset | Compressed (B) | Uncompressed (B) | Checksum | Embedded version | Graphics drivers |
|---|---|---|---|---|---|---|
| IP19 (R4400) | `0x4b90` | `0x4c3cc` | 501,168 (`0x7a5b0`) | `0x01ed7b8e` (ok) | `SGI Version 4.21 Rev A IP19, Sep 3, 1996` | `GR2/3/5`, `Venice`/RE2, `kona`/IR |
| IP21 (R8000) | `0x50f5c` | `0x53c88` | 585,944 (`0x8f0d8`) | `0x021b054a` (ok) | `SGI Version 4.21 Rev A IP21, Sep 3, 1996` | `GR2/3/5`, `Venice`/RE2 |
| IP25 (R10000) | `0xa4be4` | `0x582bc` | 593,240 (`0x90d58`) | `0x022d6ac0` (ok) | `SGI Version 4.21 Rev A IP25, Sep 3, 1996` | `GR2/3/5`, `Venice`/RE2, `kona`/IR |

### Earlier IO4 builds compared

| Container | Segment | File offset | Uncompressed (B) | Embedded version | Notes |
|---|---|---|---|---|---|
| `1.0 Rev A` (Jul 30, 1994) | seg0 | `0x3890` | 451,984 | `SGI Version 3.11 Rev A IP19, Aug 3, 1994` | GUI fonts + `WELCOME` |
| `1.0 Rev A` | seg1 | `0x47222` | 499,712 | `SGI Version 3.11 Rev A IP21, Aug 3, 1994` | `Reality` `512x256` logo |
| `1.0 Rev A` | seg2 | `0x91254` | 211,936 | `RealityEngine2 prom redwood-dbg/07291711 Rev. 0x3000e` | standalone RE2 bring-up; no GUI assets |
| `2.1 Rev A` (Feb 21, 1996) | seg0 | `0x4b90` | 496,912 | `SGI Version 4.19 Rev A IP19, Mar 13, 1996` | `Venice`/RE2, `kona`/IR |
| `2.1 Rev A` | seg1 | `0x50420` | 578,944 | `SGI Version 4.19 Rev A IP21, Mar 13, 1996` | `Venice`/RE2 |
| `2.1 Rev A` | seg2 | `0xa2c56` | 586,648 | `SGI Version 4.19 Rev A IP25, Mar 13, 1996` | `Venice`/RE2, `kona`/IR |

## Palette and background gradient

The IO4 IP19 segment (`0x1e9e4..0x1ea30` in `2.1 Rev A`, Sep 3, 1996) carries the same boot-screen colors and
160-step background gradient as IP20 (established):

- `0x30`: `(255, 255, 0)` (corporate tagline).
- `0x31`: `(75, 0, 131)` (boot logo and `WELCOME TO`).
- `0x32`: `(95, 95, 146)` (drop shadow).
- `0x60..0xff`: 160-step gradient from `(95, 95, 143)` to `(175, 209, 254)` via fixed-point steps `dR = 0x008199`,
  `dG = 0x00b800`, `dB = 0x00b333`.

## Glyph and font format (IP19, `2.1 Rev A`, Sep 3, 1996)

| Font | Height | Bitmap offset | `Fontchar` offset |
|---|---|---|---|
| Console (font 0) | 17 px | `0x6fd58` | `0x7057c` |
| Large serif display (font 2) | 23 px | `0x70bfc` | `0x71b5c` |
| Small sans GUI (font 3) | 14 px | `0x71e56` | `0x72578` |

All established.

## Tagline glyphs (IP19, `2.1 Rev A`, Sep 3, 1996)

- **Text**: `Silicon Graphics Computer Systems`.
- **Offsets**: bitmap array at `0x7a260`, `Fontchar` table at `0x7a4f4`, index sequence at `0x7a58c`.
- **Encoding**: 16-bit big-endian bottom-up 1-bit glyph bitmaps indexed by a byte sequence.

All established.

## Logos (RLE, `2.1 Rev A`, Sep 3, 1996)

Encoding: SGI 1-bit alternating-run RLE, stored bottom-to-top. Rows start on background (`0`), flipping between `0`
and `1` on each run-length byte. IP21 does not include the `kona`/InfiniteReality driver or logo in `2.1 Rev A`
(established).

| Logo | Dimensions | Size (B) | IP19 offset | IP21 offset | IP25 offset |
|---|---|---|---|---|---|
| `Reality` (RE2 cursive) | `512x256` | 3,102 | `0x775b0..0x781ce` | `0x89d40..0x8a95e` | `0x8d940..0x8e55e` |
| `InfiniteReality` | `872x174` | 2,940 | `0x781dc..0x78d58` | absent | `0x8e56c..0x8f0e8` |

## Grades

| Asset | Grade |
|---|---|
| `JKSW`/`SEG2` `_LZW` segment table and checksums | established |
| Boot CLUT `0x30..0x32` and 160-step gradient | established |
| Three `Fontchar` fonts in IP19 | established |
| Corporate tagline tables in IP19 | established |
| `Reality` (`512x256`) and `InfiniteReality` (`872x174`) RLE logos | established |
