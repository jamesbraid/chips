# Octane (IP30) PROM visual assets: palette, gradient, fonts, icons and wordmark

The Octane (IP30) PROM draws its graphical menus from the same 160-step background gradient, four `Fontchar` bitmap
fonts and five dialog icons as IP22 to IP28 and IP32, paired with the `OCTANE` `889x178` RLE wordmark and eight
multi-layer isometric menu icons. This page gives the exact layout, encoding and offsets so an extractor can be built
from it. It carries no decoded bitmap, glyph or table bytes.

Sources and grades:

- **IP30 `rev4.9`**: 1,048,576 bytes, SHA-256 prefix `a704e0a2d236` (wordmark, CLUT, icons, fonts).
- **IP30 `6.5-base`**: 821,530 bytes, SHA-256 prefix `73bf108723ea` (font comparison).
- **IP30 `6.5.30`**: 879,312 bytes, SHA-256 prefix `ee4722ca6f9b` (font comparison).
- **Grades.** **Established**: read directly from the listed shipped image. **Inferred**: a reasoned reading.
  **Unknown**: not settled.

## Palette and background gradient (`rev4.9`)

Extracted from the PROM's 64-bit MIPS `ops->mapcolor(gfx, index, r, g, b)` calls at offset `0x06649c` (n64 register
`$t0` holds the blue component, established).

| Index | Hex RGB | Role |
|---|---|---|
| `0x09` | `#4040c0` | window background |
| `0x3b` | `#082f4a` | logo/accent color |
| `0x3c` | `#008b9b` | logo/accent color |
| `0x3d` | `#574763` | logo/accent color |
| `0x60..0xff` | `#5f5f8f` to `#afd1fe` | 160-step background gradient |

The 160-step gradient ramp (`0x60..0xff`) matches IP22 to IP28 and IP32: 16.16 fixed-point start `R = 0x5f0000`,
`G = 0x5f0000`, `B = 0x8f0000`, step `dR = 0x008199`, `dG = 0x00b800`, `dB = 0x00b333` (established).

## Glyph and font format

All four fonts use big-endian 8-byte `Fontchar` descriptors with the bottom-up 16-bit big-endian raster array
immediately preceding the table (`raster_before_fc`). All four are byte-identical to IP22, IP24, IP26, IP28 and IP32
(established).

| Font | Glyphs | Raster shorts | BBox (`wxh`, `xo`, `yo`) | `Fontchar` SHA-256 | Raster SHA-256 |
|---|---|---|---|---|---|
| Console `7x12` (ASCII + Latin-1) | 190 | 2,126 | `9x17` (`0`, `-4`) | `fb632cacf46b1aca` | `c02c51748ce11df3` |
| Large serif display `26x23` (ASCII) | 95 | 1,968 | `29x25` (`-3`, `-5`) | `90ecf291638a76f9` | `19a955f7dfef4555` |
| Small sans GUI `13x14` (ASCII) | 95 | 913 | `14x15` (`-1`, `-3`) | `3f12ade49ab693b3` | `7c2fed05d29a88c0` |
| Wordmark subset `19x19` | 19 | 330 | `21x24` (`0`, `-5`) | `9cedfa53f3ec7c16` | `09e324ed79cecd6f` |

Per-build offsets and compiler-alignment padding before `Fontchar` (established):

| Build | Console `7x12` (raster / fc / pad) | Serif `26x23` (raster / fc / pad) | Sans `13x14` (raster / fc / pad) | Wordmark `19x19` (raster / fc / pad) |
|---|---|---|---|---|
| `rev4.9` | `0x0cecb8` / `0x0cfd58` / 4 | `0x0d03d8` / `0x0d1338` / 0 | `0x0d1630` / `0x0d1d58` / 6 | `0x0d6590` / `0x0d6838` / 20 |
| `6.5-base` | `0x0c0ca8` / `0x0c1d48` / 4 | `0x0c23c8` / `0x0c3328` / 0 | `0x0c3620` / `0x0c3d48` / 6 | `0x0c85c8` / `0x0c8860` / 4 |
| `6.5.30` | `0x0cee90` / `0x0cff30` / 4 | `0x0d05b0` / `0x0d1510` / 0 | `0x0d1808` / `0x0d1f30` / 6 | `0x0d6768` / `0x0d6a10` / 20 |

## Multi-layer isometric menu icons (`rev4.9`)

IP30 carries 8 multi-layer isometric icons (same object/layer format described on
[../ip32/prom-assets.md](../ip32/prom-assets.md#icons)). Like IP28, it omits `install_local_tape` and
`install_remote_tape` (established).

| Icon | Dimensions | Layers | Descriptor offset |
|---|---|---|---|
| `install_local_cdrom` | `58x47` | 11 | `0x0c34e0` |
| `install_remote_dir` | `65x64` | 7 | `0x0c3ad0` |
| `start_system` | `15x37` | 10 | `0x0c3d98` |
| `install_system` | `38x35` | 10 | `0x0c4218` |
| `run_diagnostics` | `26x37` | 6 | `0x0c4590` |
| `recover_system` | `36x34` | 6 | `0x0c4968` |
| `command_monitor` | `36x35` | 5 | `0x0c4d58` |
| `keyboard_layout` | `32x26` | 10 | `0x0c50d8` |

## Dialog icons

All 5 dialog icons match IP22 to IP28 and IP32 (bottom-to-top, 1-bit MSB-first): `dialog_info` (`6x20`),
`dialog_hourglass` (`12x23`), `dialog_question` (`11x20`), `dialog_exclamation` (`4x20`) and `dialog_stop` (`22x22`)
(established).

## Logo (`OCTANE`, `889x178`)

- **Stream range (`rev4.9`)**: `0x0d2058..0x0d2a09` (2,481 bytes, RLE SHA-256 prefix `cf7a49ae37874687`).
- **Header (`rev4.9`)**: at `0x0d2a10`, big-endian `(width, height) = (0x379, 0xb2)` = `889x178`.
- **Encoding**: SGI alternating-run 1-bit RLE stored bottom-to-top. Rows start on background (`0`), flipping between
  `0` and `1` on each run-length byte; `0xff 0x00` extends a run by 255 pixels.

All established.

## Sound

`play_hello_tune` plays the Octane chimes through the RAD audio chip: at `0x1fc34ca8` in `6.5 Rev 4.17` and `0x1fc34bc4` in `4.9` (established). For the RAD programming sequence, decoder and completion check, see [prom-boot-tune.md](prom-boot-tune.md).

- **Tune lookup (`0x1fc34e90` in `6.5 Rev 4.17`, established)**: selects from 3 tunes of 31,941 B (tune `0`), 20,194 B (tune `1`) and 14,158 B (tune `2`).
- **NVRAM gating (established)**: skips playback when `volume` (NVRAM offset `0x48`) or the `boottune` enable byte (NVRAM offset `0x5e`, exposed as the `boottune` environment variable) is zero.

Call sites in `6.5 Rev 4.17` (5 callers, established):

| Caller | Event | Tune |
|---|---|---|
| `0x1fc32d20` | boot | `0` |
| `0x1fc3358c` | Halt | `1` |
| `0x1fc335ec` | PowerDown | `1` |
| `0x1fc336dc` | failed autoboot | `1` |
| `0x1fc37434` | POST check `0x00100002` | `2` (action `5` is silent) |

## Grades

| Asset | Grade |
|---|---|
| `mapcolor` offset, accent colors, 160-step gradient ramp | established |
| Four `Fontchar` fonts, offsets and compiler padding | established |
| Eight multi-layer isometric menu icons | established |
| Five dialog icons | established |
| `OCTANE` `889x178` RLE logo and header | established |
| `play_hello_tune`, tune lookup, NVRAM gating and 5 callers | established |
