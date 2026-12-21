# IP27 and IO6 PROM visual assets: logo, tagline, fonts, cursors and border frames

The IO6 base I/O PROM (`io6prom.img`) holds the `kona_logo_data` (`InfiniteReality`) boot logo, an EOF italic
corporate tagline that changed between IRIX 6.5 base and 6.5.30, three `Fontchar` bitmap fonts, cursors and 17
diagonal border animation frames. The node PROM (`ip27prom.img`) embeds a smaller copy of `io6prom` that omits
`kona_logo_data` while keeping the EOF tagline. This page gives the exact layout, encoding and offsets so an
extractor can be built from it. It carries no decoded bitmap, glyph or table bytes.

Sources and grades:

- **`io6prom` 6.11 (IRIX 6.5 base)**: unpacked 745,142 bytes (`0xb5eb6`), SHA-256
  `da2ed5de42f29a777b94809c8dd17b57bd5026e1bbff782ae199f1110d677482`.
- **`io6prom` 6.156 (IRIX 6.5.30)**: unpacked 773,406 bytes (`0xbcd1e`), SHA-256
  `bf341a71821541233cb96459f6b99f6f4ecd2cf90f7e9321d918686ee6c25047`.
- **`ip27prom` 6.11 (IRIX 6.5 base)**: unpacked 892,416 bytes (`0xd9e00`), SHA-256
  `14e0d0a77b92154e3b33573f30608f241ded249db6060fba9f97bfd00b2145b2`.
- **`ip27prom` 6.156 (IRIX 6.5.30)**: unpacked 908,752 bytes (`0xdddd0`), SHA-256
  `c2c69bf33c375b43ec7ac511fab41ddf595be1b6838ae717e58a9a1273437fdd`.
- **Grades.** **Established**: read directly from the unpacked binary. **Inferred**: a reasoned reading.
  **Unknown**: not settled.

## Where the bytes are

`io6prom.img` has a 4 KiB `promgen` header (`JFKSWCSM` magic at `0x40`) followed by a single gzip-compressed
big-endian ELF64 binary at `0x1000`. Section headers are stripped; one `PT_LOAD` segment maps file offset `0x0` to
virtual address `0xc000000011c00000` (entry `0xc000000011c00140`). No `0x01da` (SGI RGB) image headers are present
in either `io6prom` build (established).

## Glyph and font format (byte-identical in 6.11 and 6.156)

| Font | 6.11 table | 6.156 table | 6.156 bitmap base (size) | Glyphs | Max glyph | Description |
|---|---|---|---|---|---|---|
| `console_190` | `0x0ac2c0` | `0x0b89d8` | `0x0b7938` (4,252 B) | 190 | `9x17` | ISO-8859-1 console (`0x20..0x7e` + `0xa0..0xff`) |
| `large_95` | `0x0ad8a0` | `0x0b9fb8` | `0x0b9058` (3,936 B) | 95 | `26x23` | Bold serif display (ASCII `0x20..0x7e`) |
| `small_95` | `0x0ae2c0` | `0x0ba9d8` | `0x0ba2b0` (1,826 B) | 95 | `13x14` | Small sans UI label (ASCII `0x20..0x7e`) |

All established.

## Tagline glyphs (EOF italic 19-row block)

Stored as a standard big-endian `Fontchar` descriptor table (8 bytes per entry: `uint16 off_words`, `uint8 w`,
`uint8 h`, `int8 xoff`, `int8 yoff`, `uint16 xadv`) pointing into bottom-up 1-bit row-major bitmap data (16-bit
word-aligned row stride `((w + 15) // 16) * 2`), followed by a `0xff`-terminated byte index string (established).

| Build | Bitmap offset (size) | `Fontchar` table (glyphs, size) | Index string offset (len) | Decoded text |
|---|---|---|---|---|
| `io6prom` 6.11 | `0x0b5b50` (664 B) | `0x0b5de8` (19 glyphs, 152 B) | `0x0b5e80` (33 indices + `0xff`) | `Silicon Graphics Computer Systems` |
| `io6prom` 6.156 | `0x0bc998` (680 B) | `0x0bcc40` (21 glyphs, 168 B) | `0x0bcce8` (23 indices + `0xff`) | `Silicon Graphics, Inc.` |

Code references (established):

- `io6prom` 6.156: `0xc000000011c0f120..0xc000000011c0f24c` iterates over `0xc000000011cbcce8` until `0xff`, reads
  `Fontchar` entries at `0xc000000011bcc40`, negates `xoff`/`yoff` for GL bitmap origin, builds the descriptor on
  `$sp`, and calls `gfx_ops->draw_bitmap` at offset `+0x30` of `*(0xc000000011f4cd20 + 0x6070)`.
- `io6prom` 6.11: bitmap pointer stored at data offset `0x09cf68` (`0xc000000011cb5b50`), adjacent to
  `"W   E   L   C   O   M   E     T O"` (`0x09cf70`).

## Cursors, icons and 17 diagonal border frames

Located in `io6prom` 6.156 at `0x0bc1c0..0x0bc7c8` (mirrored in 6.11 around `0x0b5380..0x0b5620`, established):

- Raw 16-bit strip: `0x0bc1c0..0x0bc740` (704 halfwords).
- Hourglass cursor: `0x0bc318` (`16x22`).
- Return arrow: `0x0bc400` (`16x16`).
- Solid rounded diamond: `0x0bc490` (`24x24` in 32-bit rows).
- 17 diagonal border/bevel animation frames: pointer table at `0x0bc740..0x0bc7c8`, frame data at
  `0x0bc508..0x0bc6c0`.
- Boot spinner string `"|/-\"` at `0x0bc840`.

## Logo (`kona_logo_data`, `InfiniteReality`, `872x174`)

Located by MIPS64 disassembly of the `" ERROR: Failed bcopy (kona_logo_data) "` handler (established):

- `io6prom` 6.11: handler `0xc000000011c4211c..0xc000000011c421e8` copies from `0xc000000011cafdf0` (file offset
  `0x0afdf0`) to BSS `0xc000000011f8e918`.
- `io6prom` 6.156: handler `0xc000000011c2b960..0xc000000011c2ba48` copies from file offset `0x0ae8c8`. The 16-byte
  header at `0x0ae8b8` is `00001000 00000368 200000ae 00000b78` (`maxbuf = 4096`, `width = 872`,
  `flags/height = 0x200000ae` -> 174 rows, `byte_len = 2936`).
- **Encoding**: 1-bit alternating run-length bytes. Each row begins with polarity `0` and resets to `0` at the end of
  every 872-pixel scanline, stored bottom-to-top. All 174 of 174 rows decode to exact width 872 (151,728 pixels). The
  stream is byte-identical between 6.11 and 6.156.

## Embedded `io6prom` inside `ip27prom`

Both `ip27prom` builds embed a gzip-compressed `io6prom` (at `0x66370` in 6.11, `0x75e00` in 6.156). The embedded copy
omits `kona_logo_data` while retaining the EOF corporate tagline (established):

| Build | Embedded `io6prom` (B) | Standalone `io6prom` (B) | `kona_logo_data` | EOF wordmark |
|---|---|---|---|---|
| `ip27prom` 6.11 | 704,342 | 745,142 | no | yes |
| `ip27prom` 6.156 | 741,486 | 773,406 | no | yes |

No `DON'T PANIC!` ASCII art block is present in either `ip27prom` 6.11 or 6.156 (only `PANIC: HUB_ERR_STS_WAR failed`).
`io6prom` includes an 8-line module-ID `PANIC` ASCII box banner (established).

## String and code cross-references

| String / asset | `io6prom` 6.11 | `io6prom` 6.156 |
|---|---|---|
| `KONA` | `0x089bf0` (ptr `0x0a22a0`) | `0x0916f8` (ptr `0x0a79a8`) |
| `MARDIGRAS` | `0x089c08` (ptr `0x0a22b0`) | `0x091708` (ptr `0x0a79b8`) |
| `ERROR: Failed bcopy (kona_logo_data)` | `0x090ef8` <- `0x042174` | `0x097f30` <- `0x02b9e0` |
| `Warning: Found Bad KONA eeprom` | `0x090e9e` <- `0x0421b8` | `0x097ed8` <- `0x02ba20` |
| `Psitech-RAD1` | absent | `0x097fa8` <- `0x0165e8` |
| `mgras_probe` / `mgras_install` | `0x0945b0` <- `0x053144..0x0533a0` | `0x095d90` <- `0x03db64..0x03dc14` |
| `sgilogo` / `standalone gui` | `0x09a9e0` <- `0x06d000, 0x06d798` | `0x0a1228` <- `0x03f6d0` |
| `WELCOME TO` | `0x09cf38` <- `0x07fd58, 0x07fdb0` | not matched |
| EOF wordmark | `0x0b5b50` (ptr `0x09cf68`) | `0x0bcce8` <- `0x00f164..0x00f230` |

## Grades

| Asset | Grade |
|---|---|
| `JFKSWCSM` container and ELF64 `PT_LOAD` mapping | established |
| `kona_logo_data` (`872x174`) copy handlers and RLE format | established |
| EOF corporate tagline (`6.11` vs `6.156`) and code refs | established |
| Three `Fontchar` fonts (byte-identical in `6.11` and `6.156`) | established |
| Cursors, rounded diamond and 17 border animation frames | established |
| Embedded `io6prom` inside `ip27prom` (no `kona_logo_data`) | established |
