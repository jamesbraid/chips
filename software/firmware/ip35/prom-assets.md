# IP35 PROM visual assets: logos, dispatch logic, fonts and 6.131 easter egg

The IP35 PROM (Fuel, Tezro, Origin 300/350/3000, Onyx 3000, Onyx4) packs up to five 1-bit alternating-run RLE boot
logos and three `Fontchar` bitmap fonts in its inner MIPS64 ELF64 payload, selecting the displayed logo from the
board's hardware ID. This page gives the exact layout, encoding, offsets and dispatch logic so an extractor can be
built from it. It carries no decoded bitmap, glyph or table bytes.

Sources and grades:

- **`ip35prom` `6.131`** (Aug 2002, IRIX 6.5.18): uncompressed inner ELF64 (`0x136f76` bytes) at `0x87f00`.
- **`ip35prom` `6.210`** (Aug 2004, IRIX 6.5.30): gzip-compressed inner ELF64 (`0xa0297` compressed, `0x166a3e`
  unpacked) at image offset `0x8cbb0` (payload `0x8bbb0..0x12be47`).
- **`ip35prom` `6.211`** (Jan 2008): gzip-compressed inner ELF64 (`0x166a16` unpacked) at image offset `0x8cbb0`.
- **Related binaries**: `sash64` (IRIX 6.5.30) references `sgilogo`/`noLogo`/`logoOff`/`fontHeight` strings only;
  `smdk-fuel` diagnostics contain no embedded logos or fonts.
- **Grades.** **Established**: read directly from the unpacked ELF64 payload. **Inferred**: a reasoned reading.
  **Unknown**: not settled.

## Where the bytes are

All three builds load the inner big-endian ELF64 `PT_LOAD` segment at virtual address `0xc000000013000000` with entry
`0xc000000013000140` (section headers stripped/truncated after `filesz`). No `0x01da` (SGI RGB) image headers are
present (established).

## Logos (1-bit alternating RLE)

In `6.210`, all five logos sit consecutively at `0xc0000000131262e8..0xc00000001312dcb0`. Each byte is a run length
alternating between background (`0`) and foreground (`1`), resetting to `0` at every row boundary (`width` pixels),
stored bottom-to-top (established).

| Logo | Dimensions | `6.210` offset / VA | Size (B) | Header / trailer (`6.210`) | `6.131` off | `6.211` off |
|---|---|---|---|---|---|---|
| `i InfiniteReality` | `872x174` | `0x1262f8` / `0xc0000000131262f8` | 2,936 (`0xb78`) | hdr `0x1262e8`: `0x1000, 0x368, 0x200000ae, 0xb78` | `0x0fbfc0` | `0x1262d0` |
| `silicon graphics fuel` | `964x237` | `0x126e70` / `0xc000000013126e70` | 7,641 (`0x1dd9`) | trl `0x128c50`: `0x3c4, 0x200000ed` | `0x0fcb38` | `0x126e48` |
| `Silicon Graphics Tezro visual workstation` | `891x283` | `0x128c58` / `0xc000000013128c58` | 9,313 (`0x2461`) | trl `0x12b0c0`: `0x37b, 0x2000011b` | absent | `0x128c30` |
| `SGI Onyx InfinitePerformance` | `1162x142` | `0x12b0c8` / `0xc00000001312b0c8` | 6,680 (`0x1a18`) | trl `0x12cae0`: `0x48a, 0x8e` | absent | `0x12b0a0` |
| `UltimateVision` | `772x139` | `0x12cae8` / `0xc00000001312cae8` | 4,541 (`0x11bd`) | trl `0x12dca8`: `0x304, 0x2000008b` | absent | `0x12cac0` |

## Hardware-ID logo selection (`ip35prom` `6.210`)

Read from the full disassembly of both routines (established):

1. **Kona / InfiniteReality copy (`0xc000000013060f58..0xc00000001306105c`)**:
   - Reads string pointer at `0xc000000013126290` (`"SGI-InfiniteReality2 Graphics"`).
   - Reads `kona_logo_hdr` at `0xc0000000131262e8` (`max = 0x1000`, `w = 872`, `h = 0x200000ae`, `len = 0xb78`).
   - Copies `0xc0000000131262f8` into BSS buffer `0xc0000000139795f0` via `bcopy` (logging
     `" ERROR: Failed bcopy (kona_logo_data) "` on error).
2. **HTP logo dispatch (`0xc000000013002f2c..0xc000000013003170`)**:
   - Calls `get_nasid()` (`0xc0000000130e5a60`) then `get_system_type(nasid)` (`0xc0000000130e24a4`).
   - `system_type == 0` and `(*(uint64*)0x9000000014000000 & 0xf000) == 0x4000`: selects `fuel_logo_data`
     (`0xc000000013126e70`, `964x237`).
   - `system_type == 2`: selects `onyx_ip_logo_data` (`0xc00000001312b0c8`, `1162x142`).
   - `system_type == 3 || system_type == 5`: selects `tezro_logo_data` (`0xc000000013128c58`, `891x283`).
   - Otherwise: falls back to BSS buffer `0xc0000000139795f0` (where `kona_logo_data` was copied).
   - Override: if `*(uint32*)0xc000000013a6f318 == 0x12345678` (written at `0xc000000013023e34`), overwrites
     `$s1+0x30/0x34/0x38` with `ultimatevision_logo_data` (`0xc00000001312cae8`, `772x139`).
3. **Environment check**: `0xc000000013043fa8` checks `sgilogo` and disables the logo if its first character is `'n'`.
   `0xc00000001309b44c` prints `"error: cannot malloc space for standalone gui"`.

## Glyph and font format (`ip35prom` `6.210`)

Three complete bitmap fonts stored as big-endian `uint16[]` bottom-up bitmaps immediately preceding their 8-byte
`Fontchar` descriptor tables (`>HBBbbh`: `offset`, `w`, `h`, `xoff`, `yoff`, `xmove`, established):

| Font | Description | Glyphs | Bitmap offset / VA | `Fontchar` offset / VA |
|---|---|---|---|---|
| `font0` | Fixed 9 px advance, ISO-8859-1 | 190 | `0x15ef38` / `0xc00000001315ef38` | `0x15ffd8` / `0xc00000001315ffd8` |
| `font1` | Bold serif 18 px cap, ASCII | 95 | `0x160658` / `0xc000000013160658` | `0x1615b8` / `0xc0000000131615b8` |
| `font2` | Small sans 11 px cap, ASCII | 95 | `0x1618b0` / `0xc0000000131618b0` | `0x161fd8` / `0xc000000013161fd8` |

## Easter egg (`ip35prom` `6.131`)

A gzip-compressed ASCII-art block sits at `0x1d3410..0x1d363b` (555 bytes compressed, 2,383 bytes decompressed) in
`ip35prom` `6.131`. It contains a smiling face, a `DON'T PANIC!` banner, and firmware engineer credits (individual
names omitted from this page, established).

## Grades

| Asset | Grade |
|---|---|
| Inner ELF64 `PT_LOAD` mapping and presence per build | established |
| Five 1-bit RLE boot logos, offsets, headers and trailers | established |
| Hardware-ID dispatch logic and `UltimateVision` override | established |
| Three `Fontchar` fonts in `6.210` | established |
| Gzipped `DON'T PANIC!` easter egg in `6.131` | established |
