# Visual Workstation 320 and 540 (Cobalt) PROM visual assets: backdrop, VGA font and UI icons

The Visual Workstation 320 and 540 Cobalt system firmware stores its graphical assets inside BPE-compressed `SHDR`
segments: a `512x384` 4 bpp low-nibble-first welcome backdrop with a 16-entry palette LUT, a CP437 `8x16` VGA BIOS
font, 22 multi-layer UI icons and a 5-icon ARCS dialog table. This page gives the exact layout, encoding and offsets so
an extractor can be built from it. It carries no decoded bitmap, glyph or table bytes.

Sources and grades:

- **`prom0006.bin`** (`Firmware Version 0006, Wed 07/07/1999`, 524,800 bytes, distributed inside `PROM1_0006.exe`).
- **Grades.** **Established**: read directly from the decompressed firmware segments and disassembly. **Inferred**: a
  reasoned reading. **Unknown**: not settled.

## Where the bytes are

At offset `0x200`, `prom0006.bin` contains an `SHDR` segment directory defining four segments:

- segment 0: code (`0xf00000`)
- segment 1: BSS (`0xf53400`)
- segment 2: data (`0xf9bc00`)
- segment 3: graphics and data (`0xfa7800`)

The bootblock decompression routine at `0xfffff3d8` implements Philip Gage Byte-Pair Encoding (BPE). Decompressing
segments 0, 2 and 3 yields 683,800 bytes in total (established).

## Welcome screen backdrop (`512x384`, 4 bpp)

- **Location**: segment 3 offset `0x0c3c0`, virtual address `0xfb3bc0`, length `0x18000` (98,304 bytes).
- **Encoding**: `512x384`, 4 bpp packed low-nibble-first (row stride 256 bytes), confirmed by disassembly of
  `0xf14270`.
- **16-entry palette LUT**: at `0xfb3bb0` (`seg3+0x0c3b0`), confirmed by `0xf14270`:
  `[0xac, 0xb1, 0xb2, 0xb3, 0xb4, 0xbc, 0xc4, 0xcc, 0xd4, 0xdc, 0xe4, 0xe6, 0xec, 0xf4, 0xfc, 0x00]`.
- **Visual content**: a 3D-rendered close-up of the Visual Workstation 320/540 sculpted front bezel (circular
  drive/power dome and diagonal slit button).

All established.

## VGA BIOS font (`8x16`, CP437)

- **Location**: segment 3 offset `0x08d70`, length 4,096 bytes.
- **Format**: standard CP437 codepoints `0..255`, 1-bit `8x16` glyphs (16 bytes per glyph).

All established.

## Multi-layer UI icons (22 icons)

- **Range**: segment 3 offsets `0x0bf40` through `0x45178`.
- **Format**: arrays of 24-byte layer descriptors `(adv, xo, yo, w, h, ptr)` pointing to 1-bit layer bitmaps with
  16-bit word-aligned row stride `((w + 15) // 16) * 2`.
- **Identified icons**: SGI cube (`0x0bf40`), terminal window (`0x25e48`), sliders (`0x264b8`, `0x26b38`),
  wrench/utilities (`0x28728`), keyboard (`0x42980`), monitor (`0x43048`), disk stack (`0x43428`) and network/globe
  (`0x44b58`).

All established.

## Other graphics and BIOS strings

- **ARCS dialog icon table**: segment 3 offset `0x0c388` embeds a 5-icon table (`6x20`, `12x23`, `11x20`, `4x20`,
  `22x22`) matching the bottom-up 1-bit `iconbitmaps` table in `sashARCS` (`0x277bc`).
- **`sgilogo` reference**: segment 2 offset `0x04018` holds the `sgilogo` environment variable string, checked at
  `0xf117b4`.
- **VGA option ROM padding string**: segment 3 offset `0x06d48` contains repeating padding text
  `sgi_sgi_sgi_sgIBM COMPATIBLE SGIsgi_sgi_sgi_sgi_...`.

All established.

## Grades

| Asset | Grade |
|---|---|
| `SHDR` segment layout and BPE decompression (`0xfffff3d8`) | established |
| `512x384` 4 bpp low-nibble-first backdrop and 16-entry LUT | established |
| CP437 `8x16` VGA BIOS font (`seg3+0x08d70`) | established |
| 22 multi-layer UI icons and 24-byte descriptor format | established |
| ARCS dialog table, `sgilogo` ref and option ROM string | established |
