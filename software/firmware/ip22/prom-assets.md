# Indigo2, Indy, POWER Indigo2 and 10000 Indigo2 PROM visual assets: palette, gradient, fonts, icons and wordmarks

The IP22, IP24, IP26 and IP28 PROMs share the same 160-step background gradient, four `Fontchar` bitmap fonts, five
dialog icons and alternating-run 1-bit RLE wordmark encoder, differing in per-machine accent colors, wordmark
dimensions and whether tape-install icons are included. This page gives the exact layout, encoding and offsets so an
extractor can be built from it. It carries no decoded bitmap, glyph or table bytes.

Sources and grades:

- **IP22 (Indigo2)**: `070-8127-002`, 512 KiB, SHA-256 prefix `be6b22c3b90a`.
- **IP24 (Indy)**: `070-9101-011` (primary, SHA-256 prefix `333a0b2e39bb`) and `070-9101-007` (font comparison,
  SHA-256 prefix `ea6800820ddd`), both 512 KiB.
- **IP26 (POWER Indigo2)**: `070-1361-004` (primary, SHA-256 prefix `78693b05d31f`) and `070-1361-003` (font
  comparison, SHA-256 prefix `a7d146a3741e`), both 512 KiB.
- **IP28 (10000 Indigo2)**: `070-1477-002` (primary, SHA-256 prefix `a2c1cf6a8fcf`) and `070-1477-001` (font
  comparison, SHA-256 prefix `272fe7de6519`), both 512 KiB.
- **Grades.** **Established**: read directly from the listed shipped image. **Inferred**: a reasoned reading.
  **Unknown**: not settled.

## Palette and background gradient

Extracted from each PROM's MIPS `ops->mapcolor(gfx, index, r, g, b)` calls (o32 stack argument `0x10($sp)` for 32-bit
IP22 and IP24; n64 register `$t0` for 64-bit IP26 and IP28). All four families share the exact same 160-step
fixed-point background gradient across CLUT indices `0x60..0xff`: start `R = 0x5f0000` (95), `G = 0x5f0000` (95),
`B = 0x8f0000` (143), step `dR = 0x008199`, `dG = 0x00b800`, `dB = 0x00b333` (established).

| Family | `mapcolor` offset | `0x09` (window bg) | `0x3b` | `0x3c` | `0x3d` | `0x3e` |
|---|---|---|---|---|---|---|
| IP22 | `0x02cf38` | `#404055` | `#389279` | `#097057` | `#3fffbf` | `#3f917f` |
| IP24 | `0x02d258` | `#404055` | `#094575` | `#236fb4` | `#013057` | none |
| IP26 | `0x0252dc` | `#4040c0` | `#389279` | `#097057` | `#3fffbf` | `#3f917f` |
| IP28 | `0x027fd8` | `#4040c0` | `#660970` | `#240930` | `#c73fff` | `#6e017a` |

## Glyph and font format

All four fonts use big-endian 8-byte `Fontchar` descriptors (`uint16 offset_shorts`, `uint8 w`, `uint8 h`,
`int8 xorig`, `int8 yorig`, `int16 xmove`) with the bottom-up 16-bit big-endian raster array immediately preceding the
table (`raster_before_fc`). All four fonts are byte-identical across IP22, IP24, IP26, IP28, IP30 and IP32
(established). The `7x12` console font differs from IP20 by 61 bytes across 9 lowercase accented Latin-1 vowels (see
[../ip20/prom-assets.md](../ip20/prom-assets.md#exact-61-byte-latin-1-diff-vs-ip22-to-ip32-7x12-console-font)).

| Font | Glyphs | Raster shorts | BBox (`wxh`, `xo`, `yo`) | `Fontchar` SHA-256 | Raster SHA-256 |
|---|---|---|---|---|---|
| Console `7x12` (ASCII + Latin-1) | 190 | 2,126 | `9x17` (`0`, `-4`) | `fb632cacf46b1aca` | `c02c51748ce11df3` |
| Large serif display `26x23` (ASCII) | 95 | 1,968 | `29x25` (`-3`, `-5`) | `90ecf291638a76f9` | `19a955f7dfef4555` |
| Small sans GUI `13x14` (ASCII) | 95 | 913 | `14x15` (`-1`, `-3`) | `3f12ade49ab693b3` | `7c2fed05d29a88c0` |
| Wordmark subset `19x19` | 19 | 330 | `21x24` (`0`, `-5`) | `9cedfa53f3ec7c16` | `09e324ed79cecd6f` |

Per-PROM offsets and compiler-alignment padding before `Fontchar` (established):

| PROM build | Console `7x12` (raster / fc / pad) | Serif `26x23` (raster / fc / pad) | Sans `13x14` (raster / fc / pad) | Wordmark `19x19` (raster / fc / pad) |
|---|---|---|---|---|
| `ip22` `070-8127-002` | `0x06dfd0` / `0x06f06c` / 0 | `0x06f6ec` / `0x07064c` / 0 | `0x070944` / `0x071068` / 2 | `0x078ea0` / `0x079134` / 0 |
| `ip24` `070-9101-007` | `0x078490` / `0x07952c` / 0 | `0x079bac` / `0x07ab0c` / 0 | `0x07ae04` / `0x07b528` / 2 | `0x07f910` / `0x07fba4` / 0 |
| `ip24` `070-9101-011` | `0x078070` / `0x07910c` / 0 | `0x07978c` / `0x07a6ec` / 0 | `0x07a9e4` / `0x07b108` / 2 | `0x07f530` / `0x07f7c4` / 0 |
| `ip26` `070-1361-003` | `0x05e960` / `0x05f9fc` / 0 | `0x06007c` / `0x060fdc` / 0 | `0x0612d4` / `0x0619f6` / 0 | `0x06be70` / `0x06c104` / 0 |
| `ip26` `070-1361-004` | `0x05ea58` / `0x05faf4` / 0 | `0x060174` / `0x0610d4` / 0 | `0x0613cc` / `0x061aee` / 0 | `0x06bf68` / `0x06c1fc` / 0 |
| `ip28` `070-1477-001` | `0x0647e0` / `0x065880` / 4 | `0x065f00` / `0x066e60` / 0 | `0x067158` / `0x067880` / 6 | `0x06e4a0` / `0x06e738` / 4 |
| `ip28` `070-1477-002` | `0x0661c0` / `0x067260` / 4 | `0x0678e0` / `0x068840` / 0 | `0x068b38` / `0x069260` / 6 | `0x06fe80` / `0x070118` / 4 |

## Multi-layer isometric menu icons

Each icon is a stack of 1-bit bitmaps mapped to CLUT entries (same object/layer format described on
[../ip32/prom-assets.md](../ip32/prom-assets.md#icons)). IP22, IP24 and IP26 carry 10 icons. IP28 carries 8 icons,
omitting `install_local_tape` and `install_remote_tape` (established).

| Icon | IP22 (`wxh`, layers, off) | IP24 (`wxh`, layers, off) | IP26 (`wxh`, layers, off) | IP28 (`wxh`, layers, off) |
|---|---|---|---|---|
| `install_local_cdrom` | `58x47`, 11, `0x0636c8` | `58x47`, 12, `0x06efa8` | `58x47`, 11, `0x05ad78` | `58x47`, 11, `0x062d80` |
| `install_local_tape` | `55x41`, 9, `0x063b58` | `55x41`, 9, `0x06f438` | `55x41`, 9, `0x05b250` | absent |
| `install_remote_dir` | `66x66`, 9, `0x064260` | `66x66`, 8, `0x06fb74` | `66x66`, 9, `0x05b9b0` | `66x66`, 9, `0x0634f0` |
| `install_remote_tape` | `66x66`, 11, `0x064af4` | `66x66`, 9, `0x0704d4` | `66x66`, 11, `0x05c2a8` | absent |
| `start_system` | `15x37`, 10, `0x064d58` | `15x37`, 10, `0x070738` | `15x37`, 10, `0x05c560` | `15x37`, 10, `0x0637b0` |
| `install_system` | `38x35`, 10, `0x065160` | `38x35`, 10, `0x070b40` | `38x35`, 10, `0x05c9c8` | `38x35`, 10, `0x063c30` |
| `run_diagnostics` | `26x37`, 6, `0x065494` | `26x37`, 6, `0x070e74` | `26x37`, 6, `0x05cd38` | `26x37`, 6, `0x063fa8` |
| `recover_system` | `36x34`, 6, `0x065830` | `36x34`, 6, `0x071210` | `36x34`, 6, `0x05d110` | `36x34`, 6, `0x064380` |
| `command_monitor` | `36x35`, 5, `0x065be0` | `36x35`, 5, `0x0715c0` | `36x35`, 5, `0x05d4f0` | `36x35`, 5, `0x064770` |
| `keyboard_layout` | `32x26`, 10, `0x065ef0` | `32x26`, 10, `0x0718d0` | `32x26`, 10, `0x05d858` | `32x26`, 10, `0x064af0` |

## Dialog icons

All four families contain the same 5 bottom-to-top 1-bit MSB-first dialog icons (also matched in `sashARCS` at
`0x277bc`): `dialog_info` (`6x20`), `dialog_hourglass` (`12x23`), `dialog_question` (`11x20`), `dialog_exclamation`
(`4x20`), and `dialog_stop` (`22x22`) (established).

## Logos (wordmarks)

SGI alternating-run 1-bit RLE stored bottom-to-top. Rows start on background (`0`), flipping between `0` and `1` on
each run-length byte; `0xff 0x00` extends a run by 255 pixels (established).

On IP26 and IP28, the height word in the 8-byte `(width, height)` header carries flag bit 30
(`0x40000000 | 150 = 0x40000096`), signalling a double-height (`300`-pixel) wordmark composed of two consecutive
`918x150` RLE halves. The `indigo2_half` stream is byte-identical between IP26 and IP28 (SHA-256 prefix
`6d0d075f1be4818b`, established).

| Family | Stream | Dimensions | RLE start | RLE end | Size (B) | Header offset | Header `(w, h)` |
|---|---|---|---|---|---|---|---|
| IP22 | full (`Indigo2`) | `918x150` | `0x075f80` | `0x076894` | 2,324 | `0x076894` | `(0x396, 0x96)` |
| IP24 | full (`Indy`) | `576x256` | `0x07e370` | `0x07eb7c` | 2,060 | `0x07eb7c` | `(0x240, 0x100)` |
| IP26 | full (`POWER Indigo2`) | `918x300` | `0x061dfc` | `0x066764` | 18,792 | `0x066764` | `(0x396, 0x40000096)` |
| IP26 | `indigo2_half` | `918x150` | `0x061dfc` | `0x062672` | 2,166 | `0x066764` | `(0x396, 0x40000096)` |
| IP26 | `power_half` | `918x150` | `0x062672` | `0x066764` | 16,626 | `0x066764` | `(0x396, 0x40000096)` |
| IP28 | full (`10000 Indigo2`) | `918x300` | `0x069560` | `0x06d4ec` | 16,268 | `0x06d4ec` | `(0x396, 0x40000096)` |
| IP28 | `indigo2_half` | `918x150` | `0x069560` | `0x069dd6` | 2,166 | `0x06d4ec` | `(0x396, 0x40000096)` |
| IP28 | `10000_half` | `918x150` | `0x069dd6` | `0x06d4ec` | 14,102 | `0x06d4ec` | `(0x396, 0x40000096)` |

## Sound

`play_hello_tune` and `wait_hello_tune` play the boot, shutdown and diagnostic chimes across IP22, IP24, IP26 and IP28 (established):

| Family and PROM build | `play_hello_tune` | Synthesis | NVRAM gating | Callers |
|---|---|---|---|---|
| IP24 (`5.3 Rev B10`) | `0x9fc030b4` | not recorded here | not recorded here | 7 (includes reset-shutdown and `.play <tune #>`) |
| IP22 (`5.1 Rev B`) | `0x9fc02ba4` | ADPCM | not recorded here | 5 |
| IP22 (`5.3 Rev E`) | `0x9fc03360` | KS | not recorded here | 5 |
| IP26 (`6.0.1 Rev A`) | `0x1fc02fd8` | not recorded here | `volume` (`0xe8`), `boottune` (`0xf2`) | 5 |
| IP28 (`6.2 Rev A`) | `0x9fc03404` | not recorded here | `volume` (`0xe8`), `boottune` (`0xf2`) | 5 |

Tune index assignments across these builds (established):

- Tune `0`: boot chime.
- Tune `1`: Halt, PowerDown and `"Unable to boot"`.
- Tune `2`: POST/diagnostic failure (`bit 0x2`).

## Grades

| Asset | Grade |
|---|---|
| `mapcolor` offsets, accent colors, 160-step gradient ramp | established |
| Four `Fontchar` fonts, offsets and compiler padding | established |
| Multi-layer isometric menu icons (10 on IP22/IP24/IP26, 8 on IP28) | established |
| Five dialog icons (bottom-to-top 1-bit MSB-first) | established |
| RLE wordmarks and `0x40000096` double-height header flag | established |
| `play_hello_tune` / `wait_hello_tune` addresses, callers, NVRAM offsets and tunes 0..2 | established |
