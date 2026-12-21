# IP6, IP12 and IP20 PROM visual assets: console fonts, logo, tagline, palette and icons

The early Indigo-family PROMs split into two generations. IP6 (4D/20) and IP12 (4D/35, Indigo R3000) predate the
standalone graphical menu and carry only a fixed-width console bitmap font. IP20 (Indigo R4000) introduces the
boot logo, corporate tagline, computed background gradient, four bitmap fonts and dialog icons. This page gives the
exact layout, encoding and offsets so an extractor can be built from it. It carries no decoded bitmap, glyph or table
bytes.

Sources and grades:

- **IP6 (4D/20)**: `Version 4D1-3.1 Rev C, Tue Jan 10 15:11:42 PST 1989 SGI`, 512 KiB (256 KiB mirrored), load base
  `0xbfc00000`, SHA-256 prefix `1074f4169297`.
- **IP12 (4D/35)**: `SGI Version 4.0.1 Rev C GR1/GR2/LG1, Feb 14, 1992`, 512 KiB, load base `0xbfc00000`, SHA-256
  prefix `5fdc6b65cf60`.
- **IP12 (Indigo R3000 Rev C)**: `SGI Version 4.0.1 Rev C LG1/GR2, Jul 9, 1992`, 256 KiB, load base `0xbfc00000`,
  SHA-256 prefix `00b9565112db`.
- **IP12 (Indigo R3000 Rev D)**: `SGI Version 4.0.1 Rev D LG1/GR2, Mar 24, 1992`, 256 KiB (16-bit byte-swapped), load
  base `0xbfc00000`.
- **IP20 (Indigo R4000)**: `070-8116-004` (`SGI Version 4.0.5D Rev A IP20, Aug 19, 1992`), 512 KiB, load base
  `0xbfc00000`, SHA-256 prefix `e6e1f1ed90d5`.
- **Related legacy images checked**: IP15 (4D/420, `Version 4.0 IP5/IP7/IP9 OPT Fri Apr 26 17:12:22 PDT 1991 SGI`,
  128 KiB, serial-only) and IP17 (Crimson, `SGI Version 4.0.3 Rev IP17, Apr 30, 1992`, 512 KiB). Neither contains a
  standalone GUI, `sgilogo`/`nogui` strings or font tables.
- **Grades.** **Established**: read directly from the listed shipped image. **Inferred**: a reasoned reading of layout
  or alignment. **Unknown**: not settled.

## IP6 and IP12: no ARCS GUI logo and the 9x13 console font

IP6 (4D/20), IP12 (4D/35) and IP12 (Indigo R3000) predate the standalone graphical menu (`sgilogo` and `nogui` are
absent). Only `screencolor` and `logocolor` exist to set console background and text colors (established).

All three images carry the same byte-identical 256-glyph fixed monospace console font (`Fontchar` table SHA-256 prefix
`3cecd1ada1ba200d`, raster SHA-256 prefix `fd40e0077ffc9e1a`):

- **Format (established)**: big-endian IRIS GL `Fontchar` descriptor table (8 bytes per entry:
  `uint16 offset_shorts`, `uint8 w`, `uint8 h`, `int8 xorig`, `int8 yorig`, `int16 xmove`), paired with a 1,840-entry
  big-endian `uint16` raster array (1-bit MSB-first, 16-bit word-aligned rows stored bottom-to-top).
- **Dimensions (established)**: bounding box `9x18`, `xorig = 0`, `yorig = -4` after converting to BDF coordinates.
- **`yorig` sign convention (established)**: IP6 and IP12 store `yorig` positive-downward, opposite of IP20 to IP32
  and BDF 2.1 (where negative `yorig` drops descenders below the baseline). Decoders must negate `yorig` when
  converting to BDF or top-down coordinates.
- **Right-padding bits (established)**: 4 non-zero right-padding bits exist in all three images, on glyphs `0x02` and
  `0x05`, where width-9 horizontal bar rows are encoded as `0xffff` instead of `0xff80`.
- **Table ordering (established)**: on IP6 the raster array immediately follows `Fontchar` (`fc_before_raster`); on
  IP12 the raster array immediately precedes `Fontchar` (`raster_before_fc`).

| PROM image | Size (B) | `Fontchar` offset | Raster offset | Pad | Layout | Bad pad bits |
|---|---|---|---|---|---|---|
| IP6 4D/20 (primary) | 524,288 | `0x0374a0` | `0x037ca0` | 0 | `fc_before_raster` | 4 |
| IP6 4D/20 (mirror) | 524,288 | `0x0774a0` | `0x077ca0` | 0 | `fc_before_raster` | 4 |
| IP12 4D/35 | 524,288 | `0x03c3cc` | `0x03b56c` | 0 | `raster_before_fc` | 4 |
| IP12 Indigo R3000 Rev C | 262,144 | `0x03644c` | `0x0355ec` | 0 | `raster_before_fc` | 4 |

## IP20 palette and background gradient

The CLUT table at `0xbfc2f180..0xbfc2f710` defines 201 entries (established):

| Index | RGB | Role |
|---|---|---|
| `0x00` | `(0, 0, 0)` | black |
| `0x01` | `(255, 0, 0)` | red |
| `0x07` | `(240, 240, 240)` | light foreground |
| `0x09` | `(64, 64, 0)` | window background |
| `0x23..0x27` | `(42,42,42)` to `(213,213,213)` | bevel grays |
| `0x30` | `(255, 255, 0)` | corporate tagline |
| `0x31` | `(75, 0, 131)` | boot logo and `WELCOME TO` |
| `0x32` | `(95, 95, 146)` | drop shadow |
| `0x60..0xff` | `(95, 95, 143)` to `(175, 209, 254)` | 160-step background gradient |

The 160-step gradient ramp across `0x60..0xff` uses 16.16 fixed-point accumulation: start `R = 0x5f0000` (95),
`G = 0x5f0000` (95), `B = 0x8f0000` (143); step `dR = 0x008199`, `dG = 0x00b800`, `dB = 0x00b333` (established).
This matches IP22 to IP32 and IO4.

## IP20 glyph and font format

The font table sits at `0xbfc318b0..0xbfc31970`. All fonts use 8-byte big-endian `Fontchar` descriptors paired with
bottom-up 16-bit big-endian raster arrays (`raster_before_fc`, established):

| Font slot | Role | Glyphs | Raster shorts | BBox (`wxh`, `xo`, `yo`) | Raster offset | `Fontchar` offset | Pad |
|---|---|---|---|---|---|---|---|
| 0 | Console `7x12` (ASCII + Latin-1) | 190 | 2,126 | `9x17` (`0`, `-4`) | `0x542c0` | `0x5535c` | 0 |
| 1 | Control / special chars (`ht=20, desc=4`) | not tabulated | not tabulated | not tabulated | `0x5594c` | `0x559a4` | 0 |
| 2 | Large serif display `26x23` (ASCII) | 95 | 1,968 | `29x25` (`-3`, `-5`) | `0x559dc` | `0x5693c` | 0 |
| 3 | Small sans GUI `13x14` (ASCII) | 95 | 913 | `14x15` (`-1`, `-3`) | `0x56c34` | `0x57358` | 2 |

Fonts 2 and 3 are byte-identical across IP20 and all 13 inspected IP22 to IP32 PROM images (established).

### Exact 61-byte Latin-1 diff vs IP22 to IP32 (`7x12` console font)

The `7x12` console font `Fontchar` table (SHA-256 prefix `fb632cacf46b1aca`) is byte-identical across IP20 and all
13 inspected IP22 to IP32 images. The raster array (IP20 SHA-256 prefix `8a0cfd771b2f238b`, IP22 to IP32 SHA-256
prefix `c02c51748ce11df3`) differs by exactly 61 bytes. Every differing byte is in the top 2 rows of 9 lowercase
accented vowels, shifted downward by 2 pixels in IP22 to IP32 (established):

| Glyph index | Codepoint | Character | Size | Differing bytes |
|---|---|---|---|---|
| 176 | `0xf2` | o grave | `7x13` | 8 |
| 177 | `0xf3` | o acute | `7x13` | 8 |
| 178 | `0xf4` | o circumflex | `7x13` | 8 |
| 179 | `0xf5` | o tilde | `7x12` | 7 |
| 180 | `0xf6` | o diaeresis | `7x12` | 7 |
| 183 | `0xf9` | u grave | `7x13` | 6 |
| 184 | `0xfa` | u acute | `7x13` | 6 |
| 185 | `0xfb` | u circumflex | `7x13` | 6 |
| 186 | `0xfc` | u diaeresis | `7x12` | 5 |
| Total | | 9 glyphs | | 61 |

## IP20 tagline glyphs

The yellow tagline (`Silicon Graphics Computer Systems`) uses 33 glyph indices from a 19-glyph subset (space and
`CGSacehilmnoprstuy`, bounding box `21x24`, `xorig = 0`, `yorig = -5`). Bitmap array: `0x5a030` (330 `uint16`
shorts); `Fontchar` table: `0x5a2c4`; index sequence: `0x5a35c` (established). The 19-glyph font table and raster are
byte-identical across all 14 inspected IP20 to IP32 PROM images (`Fontchar` SHA-256 prefix `9cedfa53f3ec7c16`, raster
SHA-256 prefix `09e324ed79cecd6f`).

## IP20 icons

- **Return arrow icon**: file offset `0x59c80` (established).
- **Dialog icons (`24x24` silhouettes and quadrants)**: outer silhouette at `0x59cf0`, quadrant bitmaps at
  `0x59f6c..0x59ff4`, quadrant color indices at `0x59fc4..0x59fdc` (established locations; exact quadrant mask
  alignment inferred).

## IP20 logo and boot screen layout

- **RLE boot logo (`Indigo` script, `512x256`)**: file range `0x57dd0..0x5896b` (2,971 bytes). Big-endian width and
  height words sit at `0x5896c` (512) and `0x58970` (256). Alternating skip/draw unsigned-byte 1-bit RLE, stored
  bottom-to-top, starting each row on background `0` (established).
- **Boot screen routine (`0xbfc40908`)** selects `logo_x` and `text_x` by resolution (established):
  - `1024x768`: `logo_x = 0x1bd` (445), `text_x = 0x41` (65).
  - `1280x1024`: `logo_x = 0x212` (530), `text_x = 0x96` (150).
  - Logo shadow (`0x32`) at `(logo_x + 10, 0x42)`, foreground (`0x31`) at `(logo_x, 0x50)`.
  - Corporate tagline (`0x30`) at `(text_x + 0x208, 0x32)`.
  - `"W   E   L   C   O   M   E     T   O"` in font 2: shadow at `(text_x + 5, 0xc2)`, foreground at `(text_x, 0xc8)`.

## Sound

`play_dsp_tune(int silent, int tune_idx)` drives the boot, shutdown and diagnostic chimes on IP12 and IP20 (established):

| PROM build | `play_dsp_tune` | Callers |
|---|---|---|
| IP20 (`4.0.5D Rev A`) | `0xbfc01f5c` | 6 |
| IP12 4D/35 (`4.0.1 Rev C`) | `0xbfc02400` | 4 |
| IP12 Indigo R3000 (`4.0.1 Rev C`) | `0xbfc02440` | 4 |
| IP12 Indigo R3000 (`4.0.1 Rev D`) | `0xbfc02800` | 4 |

Sequence index assignments across these builds (established):

- Sequence `0`: boot chime, and silent audio probe when called with `a0=1` (`silent` nonzero).
- Sequence `1`: Halt and PowerDown chime, played before printing `"Okay to power off the system now."`.
- Sequence `2`: graphics diagnostic failure (`bit 0x2`).

## Grades

| Asset | Grade |
|---|---|
| IP6/IP12 absence of ARCS GUI logo (`sgilogo`/`nogui`) | established |
| IP6/IP12 `9x13` console font, offsets, `yorig` sign, 4 pad bits | established |
| IP20 201-entry CLUT and 160-step gradient ramp | established |
| IP20 fonts 0..3 and 61-byte Latin-1 diff vs IP22 to IP32 | established |
| IP20 33-glyph tagline tables (`19x19` subset) | established |
| IP20 return arrow and dialog icon locations | established |
| IP20 dialog icon quadrant mask alignment | inferred |
| IP20 `512x256` RLE logo and `0xbfc40908` layout coordinates | established |
| IP12/IP20 `play_dsp_tune` addresses, caller counts and sequences 0..2 | established |
