# DIVO video in: the captured data, buffer format and per-field layout

Status: **draft, not independently reviewed.** Companion to the [video-in page](video-in.md) (how a capture starts and what the completion packet carries), the [LINC register map](linc-register-map.md) and the [DIVO scoping datasheet](README.md). This page answers what the buffer holds: the byte layout of each packing the VL plug-in offers, what the packer files are, which rows each field takes, and what one completion packet covers. `B2` is the 2.4 software defined in the scoping datasheet. Nothing here comes from a real board.

Grades follow [AGENTS.md](../../AGENTS.md) and map to the six ratings a QEMU manual page uses:

| Grade here | Meaning | QEMU rating |
|---|---|---|
| **established (guide)** | a published page states it: SGI *DIVO Option and DIVO-DVC Option Owner's Guide*, 007-3524-004, cited by printed page | established |
| **SE** | the shipped plug-in, firmware or packer files do exactly this (a binary reading; what software sends and expects, not proof of what the board does) | software expectation |
| **inferred** | a reasoned reading, reasoning given | inferred |
| **approximation** | a stand-in a model must choose | approximation |
| **unknown** | not settled; the route is on [video-in.md section 8](video-in.md#8-what-the-shipped-software-leaves-open) | unknown |

Where [video-in.md](video-in.md) writes "established (F)" for a function read in full from the firmware, the rating is SE under the table above; that page keeps its own wording.

## Sources and exposure

| Tag | Object (B2) | sha256 |
|---|---|---|
| V | `usr/lib32/dmedia/video/DIVO.so` (n32, function names in the dynamic symbol table; addresses are its link addresses, `0x5ffc0000` base) | `0d5065184e9fd6f89ce197729255592adbce4e5899e00472b88bf0a9b6c6eb02` |
| F | `usr/dmedia/ucode/DIVO/divofw` (board firmware, MIPS-II, unstripped) | `b05f9901a95f6670df7799eb13def736a4347dc7c029f7befe93ac6baf78c577` |
| P | the 48 files (18 `.pb`, 30 `.ub`) `usr/dmedia/ucode/DIVO/*.pb` and `*.ub` (packer and unpacker microcode, 1344 bytes each) | first 16 hex digits of each `.pb` file in section 5 |
| G | SGI *DIVO Option and DIVO-DVC Option Owner's Guide*, 007-3524-004: chapter 2 (printed pages 22 to 26, 32 to 35, 39) and appendix C (printed pages 79 to 105) | |

Read with objdump and readelf from the toolchain image, plus decompiler output used for navigation; every address-bearing claim below was checked in the disassembly or in a byte dump of the object. No IRIX source was read. The package is the 2.4 overlay only: the base 1.2 package is not held (section 5).

## 1. Answers

| # | Question | Answer | Grade |
|---|---|---|---|
| 1 | Buffer format per packing | A byte stream, bytes ascending in address, most significant bit first within a byte, no padding between pixels or at the end of a row beyond the packing's group size. Row bytes = dwords per group x (width / pixels per group) x 4; the library rounds the width down to a multiple of the group. Per-packing byte tables are in section 4; the inventory with groups and row sizes is in section 3. | established (guide) for the layouts, SE for the groups |
| 2 | Packer microcode | One file per packing, named after it: `<packing>.pb` for capture, `<packing>.ub` for playout. A 64-byte header and 1280 bytes of microcode loaded as one block. The header is decoded (section 5); the microcode is a table of 6-bit fields whose meaning is not decoded. | SE (header), unknown (microcode meaning) |
| 3 | Even rows and line ranges | The firmware sends a field to odd rows when `((dominance == 0) != (timing == 0)) != (field count is even)` and to even rows otherwise. Read as the video F bit (0 = Field 1), that reproduces the guide's deinterlace example in all four dominance and standard cases. Captured lines: 243 per field (486 per frame) for 525, 288 (576) for 625, active video only, from board line 17 (525) or 22 and 23 (625). | SE (predicate, ranges), inferred (F1/F2 reading) |
| 4 | Completion packet | One packet per transferred buffer: one field in field mode (capture type 4), one frame of two fields in frame mode (type 1). Size word and stream count scale accordingly. The VITC block holds one decoded time code. | SE, inferred for the frame-mode count |
| 5 | Published documentation | Appendix C of 007-3524-004 gives the packing table (printed pages 83 and 84) and 34 diagrams, Figures C-1 to C-34 (pages 81 to 105); pages 32 to 35 give field dominance and the line numbering. | established (guide) |

## 2. Controls that decide the layout (V)

`divoSetMemControl` (`0x5ffe8100`) takes the memory node and the VL control number; the control numbers below are read from its compares. Names are the guide's (007-3524-004, Table 2-1 and 2-2, printed pages 23 to 26); the numeric VL constants of each name come from the VL header, which is not held, so the pairing of number and name is inferred from what each handler does and from the strings it prints.

| Control number | Guide name | What the plug-in does | Grade |
|---|---|---|---|
| 1 | `VL_TIMING` | value 2 = 525, 3 = 625; sets width 720 and height 243 (525) or 288 (625), doubled to 486 or 576 when the capture type is 1; reprograms the line windows (section 6). Guide: 525 is 720 x 486, 625 is 720 x 576 (p. 26). | SE, established (guide) for the sizes |
| 3 | `VL_OFFSET` | x offset must be 0 or more, y offset -6 or more; both feed the window registers (section 6) | SE |
| 4 | `VL_SIZE` | stores width and height; sends the width as control word 0, the height as word 1 (halved for type 1 afterwards, so word 1 is lines per field), and the row size in dwords as word 2 (section 3) | SE |
| 5 | `VL_RATE` | accepts only the full rate: 60 for 525 and 50 for 625, halved in frame mode | SE |
| 6 | `VL_CAP_TYPE` | 0, 1 or 4. 0 is kept in the library but sent as 4. Changing it resets the height to 243/288 (type 4) or 486/576 (type 1), so set the capture type before the size. Guide names: `VL_CAPTURE_FIELDS`, `VL_CAPTURE_INTERLEAVED`, `VL_CAPTURE_NONINTERLEAVED` (p. 24); which number each name has is inferred (1 interleaved frame, 0 and 4 one field per buffer) | SE, inferred |
| 7 | `VL_PACKING` | a value below 0x71 selects the packing (section 3) | SE |
| 0x45 | `VL_COLORSPACE` | 0 to 4, stored at node offset 0x24; reloads the packer and recomputes the colour matrix. The guide lists four values (RGB, CCIR601, RP175, YUV; p. 24) | SE, inferred for which number is which |
| 0x15 | `VL_FORMAT` (legacy; inferred from the error text "Invalid format on Memory Node") | 0 to 10 through a table; sets the same colour fields | SE |
| 0x44 on the video source | `VL_FIELD_DOMINANCE` | 0 or 1, sent as control word 7; the firmware stores it and sets bit 7 of window byte `0x07e08008`, which it addresses through the KSEG1 alias `0xa7e08008` (`rpc_set_dominance`, F `0x8000a7ac`) | SE |
| 0x4d | `VL_SDTI_MODE` (inferred from the error text "Invalid VL_SDTI_MODE value") | 0, 1 or 2 (the guide lists off and on, p. 26); sent as control word 10, which the firmware keeps as its SDTI mode (`rpc_prom_program` accepts 0, 1, 2); 1 and 2 record `0x33` and `0xc1` in the node and move the line windows (section 6) | SE |

Every colour-space or packing change runs `divoColorspaceSetup` (`0x5ffebdc0`): it loads the packer for the memory node's packing by name (`divoLoadPackerFromDisk`, `0x5ffe5d00`; `.pb` when the pipe record's second word is non-zero, which is the capture pipe, see [video-in.md](video-in.md) section 2), sends the 1280-byte microcode body (section 5), writes the packer configuration bits to window word `0x05000510`, and writes the colour matrix to board addresses `0x07e00048` and `0x07e0004c` and the mode words to `0x07e00050` and `0x07e00054`. A change of packing alone also checks that the width is still a multiple of the group (section 3). SE.

The buffer holds the memory node's colour space. The video side of the capture is 4:2:2:4 serial or 4:4:4:4 dual serial (the source node's `VL_FORMAT`, guide p. 25); the board converts between the two (guide appendix D, not read for this page). A model that does not convert should present video-side data through a YCbCr packing in the CCIR601 space. approximation.

Old-style packing numbers (1 to 32) are accepted and mapped to a new packing plus a colour space: the mapping routine at `0x5ffe8080` returns 58 (R4444_8) for 1 and 2, 61 (R242_8) for 5, 62 (4_8) for 6, 74 for 16, 57 (4444_8) for 22, 64 (4444_10_10_10_2) for 24 and 25, 70 (4444_10_in_16_L) for 30 and 55 (444_8) for 32; the dispatch accepts no other old value, and refuses every other value below 0x33. The guide's old names (for example `VL_PACKING_YVYU_422_8` for R242_8 and `VL_PACKING_Y_8_P` for 4_8, p. 87 and 85) fit 5 and 6; pairing the others with old names needs the VL header. SE for the mapping, inferred for the names.

## 3. Packings the plug-in offers, and the size of a row

The plug-in's packing table (`divoMemPackingList`, `0x5fff4af8`; 51 records of 36 bytes, a 32-byte name then a 32-bit value; the count 51 is at `0x5fff5228`) gives every packing a value and a name. The name is the stem of the packer file and of the guide's token (`VL_PACKING_<name>`). Values are the library's own numbers. SE.

`divoSetMemControl` accepts a packing in three ways. The value is looked up in a 113-entry table at `0x5fff2fb8`, indexed by the raw value `0x00` to `0x70` (a larger value is refused). The entries from `0x33` up cover the named packings; the old-style values below that are the ten of section 2. Of the 51 named packings 45 are accepted, six (`0x46`, `0x47`, `0x4c` to `0x4f`) are refused with "64-bit packings not yet supported", and the 11 values between them that have no name are refused as unsupported. The 22 packings that also set a 4:2:2 flag in the node are those whose names contain 242 or 2424, plus DV and SDTI_DV. The refused six are the 64-bit packings that appendix C of the guide still draws (Figures C-29 to C-34, pages 102 to 105), so this plug-in build offers fewer than the guide describes. Packings 4_4 (`0x3f`), R4444_10_10_10_2 (`0x41`; drawn in the HD I/O guide, section 4), 2424_8, R2424_8, 444_10_in_16_R, the 12- and 13-bit `_in_16` packings and the 2424_12 ones added in 2.4 have no figure in the guide. The group and layout of `4_4` are unknown: no packer file for it is held and nothing read says its bits per pixel; the base 1.2 package's `usr/dmedia/ucode/DIVO/` may hold one, otherwise one hardware capture settles it. SE.

"Group" below is the smallest run of pixels that fills whole dwords. The packer file header carries it (`H`); where this package holds no file for a packing it is derived from the guide's bit count (`G`). Of the 23 packings with a packer header (DV aside), 8 also have a guide figure and all 8 agree with the group derived from it; of the other 15, whose layouts follow the naming rules, 14 agree and `444_10_in_16_R` does not (section 5). So the derivation holds for the packings without a header. The library rounds the width down to a multiple of the group (V `0x5ffe8d30`, then a control-changed notice) and sends the row size as control word 2 = dwords per group x (width / pixels per group). Row bytes at the default width of 720 are in the table.

| Value | Packing (library name) | Library | Bits per pixel | Group: pixels / dwords | Row bytes at 720 | Packer file (this package) |
|---|---|---|---|---|---|---|
| 0x33 | 444_332 | accepted | 8 | 4 / 1 (derived) | 720 | none held |
| 0x34 | R444_332 | accepted | 8 | 4 / 1 (derived) | 720 | none held |
| 0x35 | 0444_8 | accepted | 32 | 1 / 1 (file header) | 2880 | none (unpacker only: 0444_8.l8.ub, 0444_8.z.ub) |
| 0x36 | R0444_8 | accepted | 32 | 1 / 1 (file header) | 2880 | none (unpacker only: R0444_8.l8.ub, R0444_8.z.ub) |
| 0x37 | 444_8 | accepted | 24 | 4 / 3 (file header) | 2160 | none (unpacker only: 444_8.l8.ub, 444_8.z.ub) |
| 0x38 | R444_8 | accepted | 24 | 4 / 3 (file header) | 2160 | none (unpacker only: R444_8.l8.ub, R444_8.z.ub) |
| 0x39 | 4444_8 | accepted | 32 | 1 / 1 (file header) | 2880 | none (unpacker only: 4444_8.l8.ub, 4444_8.z.ub) |
| 0x3a | R4444_8 | accepted | 32 | 1 / 1 (file header) | 2880 | none (unpacker only: R4444_8.l8.ub, R4444_8.z.ub) |
| 0x3c | 242_8 | accepted (4:2:2 flag) | 16 | 2 / 1 (derived) | 1440 | none held |
| 0x3d | R242_8 | accepted (4:2:2 flag) | 16 | 2 / 1 (derived) | 1440 | none held |
| 0x3e | 4_8 | accepted | 8 | 4 / 1 (derived) | 720 | none held |
| 0x3f | 4_4 | accepted | unknown | unknown | unknown | none held |
| 0x40 | 4444_10_10_10_2 | accepted | 32 | 1 / 1 (derived) | 2880 | none held |
| 0x41 | R4444_10_10_10_2 | accepted | 32 | 1 / 1 (derived) | 2880 | none held |
| 0x42 | 2424_10_10_10_2Z | accepted (4:2:2 flag) | 32 | 2 / 2 (derived) | 2880 | none held |
| 0x43 | R2424_10_10_10_2Z | accepted (4:2:2 flag) | 32 | 2 / 2 (derived) | 2880 | none held |
| 0x44 | 242_10_in_16_L | accepted (4:2:2 flag) | 32 | 2 / 2 (derived) | 2880 | none held |
| 0x45 | 242_10_in_16_R | accepted (4:2:2 flag) | 32 | 2 / 2 (derived) | 2880 | none held |
| 0x46 | 4444_10_in_16_L | refused: "64-bit packings not yet supported" | unknown | unknown | unknown | none held |
| 0x47 | 4444_10_in_16_R | refused: "64-bit packings not yet supported" | unknown | unknown | unknown | none held |
| 0x4c | 4444_13_in_16_L | refused: "64-bit packings not yet supported" | unknown | unknown | unknown | none held |
| 0x4d | 4444_13_in_16_R | refused: "64-bit packings not yet supported" | unknown | unknown | unknown | none held |
| 0x4e | 4444_12_in_16_L | refused: "64-bit packings not yet supported" | unknown | unknown | unknown | none held |
| 0x4f | 4444_12_in_16_R | refused: "64-bit packings not yet supported" | unknown | unknown | unknown | none held |
| 0x50 | X4444_5551 | accepted | 16 | 2 / 1 (derived) | 1440 | none held |
| 0x52 | 4444_12 | accepted | 48 | 2 / 3 (derived) | 4320 | none held |
| 0x53 | 444_12 | accepted | 36 | 8 / 9 (derived) | 3240 | none held |
| 0x54 | 4444_6 | accepted | 24 | 4 / 3 (derived) | 2160 | none held |
| 0x55 | 444_5_6_5 | accepted | 16 | 2 / 1 (derived) | 1440 | none held |
| 0x56 | 242_10 | accepted (4:2:2 flag) | 20 | 8 / 5 (derived) | 1800 | none held |
| 0x57 | 444_10_in_16_L | accepted | 48 | 2 / 3 (file header) | 4320 | 444_10_in_16_L.pb |
| 0x58 | R242_10_in_16_L | accepted (4:2:2 flag) | 32 | 2 / 2 (derived) | 2880 | none held |
| 0x59 | R242_10_in_16_R | accepted (4:2:2 flag) | 32 | 2 / 2 (derived) | 2880 | none held |
| 0x5a | R242_10 | accepted (4:2:2 flag) | 20 | 8 / 5 (derived) | 1800 | none held |
| 0x5c | DV | accepted (4:2:2 flag) | n/a (compressed stream) | 4 / 1 (file header) | n/a | DV.pb |
| 0x5d | SDTI_DV | accepted (4:2:2 flag) | 16 | 2 / 1 (file header) | 1440 | SDTI_DV.pb |
| 0x5e | 444_10_in_16_R | accepted | 48 | 2 / 3 (inferred; the file header says 2 / 1, see section 5) | 4320 | 444_10_in_16_R.pb |
| 0x5f | 444_12_in_16_L | accepted | 48 | 2 / 3 (file header) | 4320 | 444_12_in_16_L.pb |
| 0x60 | 444_12_in_16_R | accepted | 48 | 2 / 3 (file header) | 4320 | 444_12_in_16_R.pb |
| 0x61 | 2424_8 | accepted (4:2:2 flag) | 24 | 4 / 3 (file header) | 2160 | 2424_8.pb |
| 0x62 | R2424_8 | accepted (4:2:2 flag) | 24 | 4 / 3 (file header) | 2160 | R2424_8.pb |
| 0x63 | R242_12_in_16_L | accepted (4:2:2 flag) | 32 | 2 / 2 (file header) | 2880 | R242_12_in_16_L.pb |
| 0x64 | R242_12_in_16_R | accepted (4:2:2 flag) | 32 | 2 / 2 (file header) | 2880 | R242_12_in_16_R.pb |
| 0x65 | R2424_12_in_16_L | accepted (4:2:2 flag) | 48 | 2 / 3 (file header) | 4320 | R2424_12_in_16_L.pb |
| 0x66 | R2424_12_in_16_R | accepted (4:2:2 flag) | 48 | 2 / 3 (file header) | 4320 | R2424_12_in_16_R.pb |
| 0x67 | 242_12_in_16_L | accepted (4:2:2 flag) | 32 | 2 / 2 (file header) | 2880 | 242_12_in_16_L.pb |
| 0x68 | 242_12_in_16_R | accepted (4:2:2 flag) | 32 | 2 / 2 (file header) | 2880 | 242_12_in_16_R.pb |
| 0x69 | 2424_12_in_16_L | accepted (4:2:2 flag) | 48 | 2 / 3 (file header) | 4320 | 2424_12_in_16_L.pb |
| 0x6a | 2424_12_in_16_R | accepted (4:2:2 flag) | 48 | 2 / 3 (file header) | 4320 | 2424_12_in_16_R.pb |
| 0x6f | 444_13_in_16_R | accepted | 48 | 2 / 3 (file header) | 4320 | 444_13_in_16_R.pb |
| 0x70 | 444_13_in_16_L | accepted | 48 | 2 / 3 (file header) | 4320 | 444_13_in_16_L.pb |

Notes on the inventory: `H` and `G` are the file-header and derived sources above; "none (unpacker only ...)" marks packings whose 2.4 files are playout files with a `.z` or `.l8` suffix, chosen by `FUN_5ffe5c70` (values `0x35` to `0x3a`) and `divoPackerHasLow8Version`, and whose capture file `<packing>.pb` belongs to the base 1.2 package, which is not held. "none held" means no file of either kind is in the overlay. 12-bit and 13-bit components are signed; the guide says the 12-bit and 13-bit 4:4:4 packings carry negative values for RGB and RP175 and, for YUV, when the signal is out of nominal range, and always positive values in CCIR601 (pages 99 to 104).

**Size of a buffer.** `divoQueryBestTransferSize` (`0x5ffeb500`) walks the path's nodes, takes the last memory node (node kind 3) and stores one 32-bit size. The operands are fields of the memory node's record: `+0x1c` pixels per group, `+0x20` dwords per group, `+0x2c` raster flag, `+0x38` width, `+0x3c` height, `+0x40` capture type, `+0x50` compression, `+0x54` Rice precision (0 to 3 meaning 8, 10, 12, 13), `+0x58` Rice sampling (0 to 3 meaning factor 2, 3, 3, 4). The result by compression (`+0x50`):

| Case | Size in bytes | Where |
|---|---|---|
| none, raster flag 0 | `+0x20` x `+0x3c` x (`+0x38` / `+0x1c`, integer divide first) x 4 | `0x5ffeb754` to `0x5ffeb798` |
| none, raster flag 1 | `0xdbf24` (900,900) for 525, `0x107ac0` (1,080,000) for 625, by the pipe's timing word | `0x5ffeb6d8` to `0x5ffeb7c0` |
| none, any other raster flag | error "Invalid VL_DIVO_RASTER_MODE value", no size | `0x5ffeb730` |
| 1 (Rice) | trunc((`+0x38` x `+0x3c` x bits x factor + 7) x 1.07 x 0.125); bits and factor come from `+0x54` and `+0x58` on a capture pipe and are 13 and 4 on a playout pipe; a capture type 1 is first changed to 4 and the height halved | `0x5ffeb5a8` to `0x5ffeb698` |
| 4 or 5 (DV, DVCPRO) | `0x1d4c0` (120,000) for 525, `0x23280` (144,000) for 625 | `0x5ffeb714` to `0x5ffeb7d4` |

The two doubles of the Rice case are read through the global pointer at `gp - 31264` and `gp - 31256` (gp is `0x5fffe4e8`): `0x5fff6ac8` holds 1.07 and `0x5fff6ad0` holds 0.125, so the +7 rounds a bit count up before the scale to bytes and 1.07 leaves 7% headroom. The height `+0x3c` is 243 or 288 in field mode and 486 or 576 in frame mode (the plug-in's defaults; `VL_SIZE` can change it), and the uncompressed case does not halve it. Rows are packed with no gap, so a row starts at row number x row bytes, and the buffer ends after the last row; it is not rounded to a page. The DMA page count is the buffer bytes over 16384, rounded up, and the firmware refuses a mismatch ([video-in.md](video-in.md) section 3 item 4). The driver's cap of `0x32a000` bytes is 720 x 576 x 8, one 576-line frame at 64 bits per pixel. Worked values at 720 wide: 2424_8 (2160 bytes per row) is 524,880 bytes per 525 field and 1,049,760 per 525 frame; R4444_8 (2880 bytes per row) is 829,440 per 625 field and 1,658,880 per 625 frame. Which control sets the raster flag at `+0x2c` was not traced. SE.

**Pad bits.** For `_L` packings (value left-justified), the guide says a reader may assume the low pad bits copy the top bits of the component; for `_R` packings the high pad bits are zero (or, for the 12- and 13-bit signed `_R` packings, sign extension); `x` bits are undefined (guide p. 81 and 82). A capture model, as the writer, should fill pad bits that way. approximation.

## 4. Byte-offset tables

Read each table as one repeating group: byte 0 is the lowest address of the group, the next group follows directly. Inside a byte the first named field is the most significant. `R`, `G`, `B`, `A` are the RGBA colour set. For YCbCr the same positions hold `V` (Cr) where `R` is drawn, `Y` where `G`, `U` (Cb) where `B` and `A` where `A` (guide p. 81: the diagram fills the slots with the colour set that fits). 4:2:2 packings name the two luma samples `Y0` (left, co-sited with the chroma) and `Y1` (right). `[hi:lo]` are bit numbers of that component, 0 the least significant. `0` is a zero pad bit, `p` copies the component's top bits, `s` is sign extension, `x` is undefined. Each heading names the guide figure (established) or says the layout follows the naming rules (inferred: `R` swaps the two halves of a pair for 4:2:2 and reverses the component order otherwise; `_L` keeps pad bits low, `_R` high; guide p. 83). The guide defines `p` only for 10-bit components ("bits [9, 9-n+1]") and `s` only for `4444_12_in_16_R` and `4444_13_in_16_R` (p. 81 and 82), so `p` in the 12- and 13-bit layouts and `s` in the 4:4:4 and 4:2:2 `_R` ones are extensions of that rule (inferred).

**444_332** (8 bits per 1 pixel; 007-3524-004 Figure C-4 p.86)

| Byte | Bits (MSB first) |
|---|---|
| 0 | R[2:0] G[2:0] B[1:0] |

**R444_332** (8 bits per 1 pixel; 007-3524-004 Figure C-3 p.86)

| Byte | Bits (MSB first) |
|---|---|
| 0 | B[1:0] G[2:0] R[2:0] |

**0444_8** (32 bits per 1 pixel; 007-3524-004 Figure C-17 p.94)

| Byte | Bits (MSB first) |
|---|---|
| 0 | x[7:0] |
| 1 | R[7:0] |
| 2 | G[7:0] |
| 3 | B[7:0] |

**R0444_8** (32 bits per 1 pixel; 007-3524-004 Figure C-16 p.93)

| Byte | Bits (MSB first) |
|---|---|
| 0 | x[7:0] |
| 1 | B[7:0] |
| 2 | G[7:0] |
| 3 | R[7:0] |

**444_8** (24 bits per 1 pixel; 007-3524-004 Figure C-11 p.90)

| Byte | Bits (MSB first) |
|---|---|
| 0 | R[7:0] |
| 1 | G[7:0] |
| 2 | B[7:0] |

**R444_8** (24 bits per 1 pixel; 007-3524-004 Figure C-12 p.90)

| Byte | Bits (MSB first) |
|---|---|
| 0 | B[7:0] |
| 1 | G[7:0] |
| 2 | R[7:0] |

**4444_8** (32 bits per 1 pixel; 007-3524-004 Figure C-14 p.92)

| Byte | Bits (MSB first) |
|---|---|
| 0 | R[7:0] |
| 1 | G[7:0] |
| 2 | B[7:0] |
| 3 | A[7:0] |

**R4444_8** (32 bits per 1 pixel; 007-3524-004 Figure C-15 p.93)

| Byte | Bits (MSB first) |
|---|---|
| 0 | A[7:0] |
| 1 | B[7:0] |
| 2 | G[7:0] |
| 3 | R[7:0] |

**242_8** (32 bits per 2 pixels; 007-3524-004 Figure C-5 p.87)

| Byte | Bits (MSB first) |
|---|---|
| 0 | V[7:0] |
| 1 | Y0[7:0] |
| 2 | U[7:0] |
| 3 | Y1[7:0] |

**R242_8** (32 bits per 2 pixels; 007-3524-004 Figure C-6 p.87)

| Byte | Bits (MSB first) |
|---|---|
| 0 | U[7:0] |
| 1 | Y0[7:0] |
| 2 | V[7:0] |
| 3 | Y1[7:0] |

**4_8** (8 bits per 1 pixel; 007-3524-004 Figure C-2 p.85)

| Byte | Bits (MSB first) |
|---|---|
| 0 | Y[7:0] |

**4444_10_10_10_2** (32 bits per 1 pixel; 007-3524-004 Figure C-18 p.95)

| Byte | Bits (MSB first) |
|---|---|
| 0 | R[9:2] |
| 1 | R[1:0] G[9:4] |
| 2 | G[3:0] B[9:6] |
| 3 | B[5:0] A[1:0] |

**R4444_10_10_10_2** (32 bits per 1 pixel; no figure in 007-3524-004; the HD I/O Option Board Owner's Guide 007-3968-002 draws the same VL packing as its Figure C-13, printed p. 70, with exactly this layout: established for the VL token, inferred that this board uses it unchanged)

| Byte | Bits (MSB first) |
|---|---|
| 0 | A[1:0] B[9:4] |
| 1 | B[3:0] G[9:6] |
| 2 | G[5:0] R[9:8] |
| 3 | R[7:0] |

**2424_10_10_10_2Z** (64 bits per 2 pixels; 007-3524-004 Figure C-19 p.96)

| Byte | Bits (MSB first) |
|---|---|
| 0 | V[9:2] |
| 1 | V[1:0] Y0[9:4] |
| 2 | Y0[3:0] A0[9:6] |
| 3 | A0[5:0] 0[1:0] |
| 4 | U[9:2] |
| 5 | U[1:0] Y1[9:4] |
| 6 | Y1[3:0] A1[9:6] |
| 7 | A1[5:0] 0[1:0] |

**R2424_10_10_10_2Z** (64 bits per 2 pixels; 007-3524-004 Figure C-20 p.96)

| Byte | Bits (MSB first) |
|---|---|
| 0 | U[9:2] |
| 1 | U[1:0] Y0[9:4] |
| 2 | Y0[3:0] A0[9:6] |
| 3 | A0[5:0] 0[1:0] |
| 4 | V[9:2] |
| 5 | V[1:0] Y1[9:4] |
| 6 | Y1[3:0] A1[9:6] |
| 7 | A1[5:0] 0[1:0] |

**242_10_in_16_L** (64 bits per 2 pixels; 007-3524-004 Figure C-21 p.97)

| Byte | Bits (MSB first) |
|---|---|
| 0 | V[9:2] |
| 1 | V[1:0] p[5:0] |
| 2 | Y0[9:2] |
| 3 | Y0[1:0] p[5:0] |
| 4 | U[9:2] |
| 5 | U[1:0] p[5:0] |
| 6 | Y1[9:2] |
| 7 | Y1[1:0] p[5:0] |

**242_10_in_16_R** (64 bits per 2 pixels; 007-3524-004 Figure C-22 p.97)

| Byte | Bits (MSB first) |
|---|---|
| 0 | 0[5:0] V[9:8] |
| 1 | V[7:0] |
| 2 | 0[5:0] Y0[9:8] |
| 3 | Y0[7:0] |
| 4 | 0[5:0] U[9:8] |
| 5 | U[7:0] |
| 6 | 0[5:0] Y1[9:8] |
| 7 | Y1[7:0] |

**X4444_5551** (16 bits per 1 pixel; 007-3524-004 Figure C-7 p.88)

| Byte | Bits (MSB first) |
|---|---|
| 0 | A[0] R[4:0] G[4:3] |
| 1 | G[2:0] B[4:0] |

**4444_12** (48 bits per 1 pixel; 007-3524-004 Figure C-27 p.100)

| Byte | Bits (MSB first) |
|---|---|
| 0 | R[11:4] |
| 1 | R[3:0] G[11:8] |
| 2 | G[7:0] |
| 3 | B[11:4] |
| 4 | B[3:0] A[11:8] |
| 5 | A[7:0] |

**444_12** (72 bits per 2 pixels; 007-3524-004 Figure C-26 p.99)

| Byte | Bits (MSB first) |
|---|---|
| 0 | R0[11:4] |
| 1 | R0[3:0] G0[11:8] |
| 2 | G0[7:0] |
| 3 | B0[11:4] |
| 4 | B0[3:0] R1[11:8] |
| 5 | R1[7:0] |
| 6 | G1[11:4] |
| 7 | G1[3:0] B1[11:8] |
| 8 | B1[7:0] |

**4444_6** (24 bits per 1 pixel; 007-3524-004 Figure C-13 p.91)

| Byte | Bits (MSB first) |
|---|---|
| 0 | R[5:0] G[5:4] |
| 1 | G[3:0] B[5:2] |
| 2 | B[1:0] A[5:0] |

**444_5_6_5** (16 bits per 1 pixel; 007-3524-004 Figure C-8 p.88)

| Byte | Bits (MSB first) |
|---|---|
| 0 | R[4:0] G[5:3] |
| 1 | G[2:0] B[4:0] |

**242_10** (40 bits per 2 pixels; 007-3524-004 Figure C-9 p.89)

| Byte | Bits (MSB first) |
|---|---|
| 0 | V[9:2] |
| 1 | V[1:0] Y0[9:4] |
| 2 | Y0[3:0] U[9:6] |
| 3 | U[5:0] Y1[9:8] |
| 4 | Y1[7:0] |

**444_10_in_16_L** (48 bits per 1 pixel; 007-3524-004 Figure C-28 p.101)

| Byte | Bits (MSB first) |
|---|---|
| 0 | R[9:2] |
| 1 | R[1:0] p[5:0] |
| 2 | G[9:2] |
| 3 | G[1:0] p[5:0] |
| 4 | B[9:2] |
| 5 | B[1:0] p[5:0] |

**R242_10_in_16_L** (64 bits per 2 pixels; 007-3524-004 Figure C-23 p.98)

| Byte | Bits (MSB first) |
|---|---|
| 0 | U[9:2] |
| 1 | U[1:0] p[5:0] |
| 2 | Y0[9:2] |
| 3 | Y0[1:0] p[5:0] |
| 4 | V[9:2] |
| 5 | V[1:0] p[5:0] |
| 6 | Y1[9:2] |
| 7 | Y1[1:0] p[5:0] |

**R242_10_in_16_R** (64 bits per 2 pixels; 007-3524-004 Figure C-24 p.98)

| Byte | Bits (MSB first) |
|---|---|
| 0 | 0[5:0] U[9:8] |
| 1 | U[7:0] |
| 2 | 0[5:0] Y0[9:8] |
| 3 | Y0[7:0] |
| 4 | 0[5:0] V[9:8] |
| 5 | V[7:0] |
| 6 | 0[5:0] Y1[9:8] |
| 7 | Y1[7:0] |

**R242_10** (40 bits per 2 pixels; 007-3524-004 Figure C-10 p.89)

| Byte | Bits (MSB first) |
|---|---|
| 0 | U[9:2] |
| 1 | U[1:0] Y0[9:4] |
| 2 | Y0[3:0] V[9:6] |
| 3 | V[5:0] Y1[9:8] |
| 4 | Y1[7:0] |

**SDTI_DV** (32 bits per 2 pixels; 007-3524-004 Figure C-25 p.99)

| Byte | Bits (MSB first) |
|---|---|
| 0 | Cb[7:0] |
| 1 | Y0[7:0] |
| 2 | Cr[7:0] |
| 3 | Y1[7:0] |

**444_10_in_16_R** (48 bits per 1 pixel; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | 0[5:0] R[9:8] |
| 1 | R[7:0] |
| 2 | 0[5:0] G[9:8] |
| 3 | G[7:0] |
| 4 | 0[5:0] B[9:8] |
| 5 | B[7:0] |

**444_12_in_16_L** (48 bits per 1 pixel; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | R[11:4] |
| 1 | R[3:0] p[3:0] |
| 2 | G[11:4] |
| 3 | G[3:0] p[3:0] |
| 4 | B[11:4] |
| 5 | B[3:0] p[3:0] |

**444_12_in_16_R** (48 bits per 1 pixel; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | s[3:0] R[11:8] |
| 1 | R[7:0] |
| 2 | s[3:0] G[11:8] |
| 3 | G[7:0] |
| 4 | s[3:0] B[11:8] |
| 5 | B[7:0] |

**2424_8** (48 bits per 2 pixels; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | V[7:0] |
| 1 | Y0[7:0] |
| 2 | A0[7:0] |
| 3 | U[7:0] |
| 4 | Y1[7:0] |
| 5 | A1[7:0] |

**R2424_8** (48 bits per 2 pixels; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | U[7:0] |
| 1 | Y0[7:0] |
| 2 | A0[7:0] |
| 3 | V[7:0] |
| 4 | Y1[7:0] |
| 5 | A1[7:0] |

**R242_12_in_16_L** (64 bits per 2 pixels; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | U[11:4] |
| 1 | U[3:0] p[3:0] |
| 2 | Y0[11:4] |
| 3 | Y0[3:0] p[3:0] |
| 4 | V[11:4] |
| 5 | V[3:0] p[3:0] |
| 6 | Y1[11:4] |
| 7 | Y1[3:0] p[3:0] |

**R242_12_in_16_R** (64 bits per 2 pixels; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | s[3:0] U[11:8] |
| 1 | U[7:0] |
| 2 | s[3:0] Y0[11:8] |
| 3 | Y0[7:0] |
| 4 | s[3:0] V[11:8] |
| 5 | V[7:0] |
| 6 | s[3:0] Y1[11:8] |
| 7 | Y1[7:0] |

**R2424_12_in_16_L** (96 bits per 2 pixels; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | U[11:4] |
| 1 | U[3:0] p[3:0] |
| 2 | Y0[11:4] |
| 3 | Y0[3:0] p[3:0] |
| 4 | A0[11:4] |
| 5 | A0[3:0] p[3:0] |
| 6 | V[11:4] |
| 7 | V[3:0] p[3:0] |
| 8 | Y1[11:4] |
| 9 | Y1[3:0] p[3:0] |
| 10 | A1[11:4] |
| 11 | A1[3:0] p[3:0] |

**R2424_12_in_16_R** (96 bits per 2 pixels; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | s[3:0] U[11:8] |
| 1 | U[7:0] |
| 2 | s[3:0] Y0[11:8] |
| 3 | Y0[7:0] |
| 4 | s[3:0] A0[11:8] |
| 5 | A0[7:0] |
| 6 | s[3:0] V[11:8] |
| 7 | V[7:0] |
| 8 | s[3:0] Y1[11:8] |
| 9 | Y1[7:0] |
| 10 | s[3:0] A1[11:8] |
| 11 | A1[7:0] |

**242_12_in_16_L** (64 bits per 2 pixels; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | V[11:4] |
| 1 | V[3:0] p[3:0] |
| 2 | Y0[11:4] |
| 3 | Y0[3:0] p[3:0] |
| 4 | U[11:4] |
| 5 | U[3:0] p[3:0] |
| 6 | Y1[11:4] |
| 7 | Y1[3:0] p[3:0] |

**242_12_in_16_R** (64 bits per 2 pixels; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | s[3:0] V[11:8] |
| 1 | V[7:0] |
| 2 | s[3:0] Y0[11:8] |
| 3 | Y0[7:0] |
| 4 | s[3:0] U[11:8] |
| 5 | U[7:0] |
| 6 | s[3:0] Y1[11:8] |
| 7 | Y1[7:0] |

**2424_12_in_16_L** (96 bits per 2 pixels; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | V[11:4] |
| 1 | V[3:0] p[3:0] |
| 2 | Y0[11:4] |
| 3 | Y0[3:0] p[3:0] |
| 4 | A0[11:4] |
| 5 | A0[3:0] p[3:0] |
| 6 | U[11:4] |
| 7 | U[3:0] p[3:0] |
| 8 | Y1[11:4] |
| 9 | Y1[3:0] p[3:0] |
| 10 | A1[11:4] |
| 11 | A1[3:0] p[3:0] |

**2424_12_in_16_R** (96 bits per 2 pixels; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | s[3:0] V[11:8] |
| 1 | V[7:0] |
| 2 | s[3:0] Y0[11:8] |
| 3 | Y0[7:0] |
| 4 | s[3:0] A0[11:8] |
| 5 | A0[7:0] |
| 6 | s[3:0] U[11:8] |
| 7 | U[7:0] |
| 8 | s[3:0] Y1[11:8] |
| 9 | Y1[7:0] |
| 10 | s[3:0] A1[11:8] |
| 11 | A1[7:0] |

**444_13_in_16_R** (48 bits per 1 pixel; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | s[2:0] R[12:8] |
| 1 | R[7:0] |
| 2 | s[2:0] G[12:8] |
| 3 | G[7:0] |
| 4 | s[2:0] B[12:8] |
| 5 | B[7:0] |

**444_13_in_16_L** (48 bits per 1 pixel; naming rule, no figure (inferred))

| Byte | Bits (MSB first) |
|---|---|
| 0 | R[12:5] |
| 1 | R[4:0] p[2:0] |
| 2 | G[12:5] |
| 3 | G[4:0] p[2:0] |
| 4 | B[12:5] |
| 5 | B[4:0] p[2:0] |

Anomalies: `444_10_in_16_R` has a packer header that says two pixels per one dword (section 5), which cannot hold three 10-bit components; the table above follows the naming rule (2 pixels per 3 dwords, inferred; reasons in section 5), and a model should not trust the file for this packing. The header of the `2424_12_in_16` packings gives the alpha depth as 11 bits where the other components have 12; the table assumes a 12-bit alpha slot. `DV` and `SDTI_DV` carry compressed or transport-stream data, not pixels: DV is a Y-only 8-bit stream (header: sampling 0,4,0,0, four samples per dword) and SDTI_DV (Figure C-25) is Cb, Y0, Cr, Y1 bytes, the same byte order as `R242_8`.

## 5. The packer files

Every file is 1344 bytes: a 64-byte header and 1280 bytes of microcode. Each of the 18 `.pb` files has a `.ub` partner with an identical header (bytes 8 to 0x3f). The library reads the whole file (`divoLoadPackerFromDisk` reads `0x540` bytes), keeps the file in a per-pipe cache, and sends the block of length `0x140` at file offset `0x40` to the board by ioctl `0x64767321`. The request is built in `_divoLoadPackerUcode` (`0x5ffe60b0`): at `0x5ffe62b8` to `0x5ffe62d0` it ORs the value `0x23` into bits 63:58 of the first request word (`-29` shifted left 58 and masked to its top six bits), at `0x5ffe62d8` it stores the file pointer plus 64 as the data address and at `0x5ffe62dc` the length 320. `divoLoadDVPacker` (`0x5ffe5ac0`) does the same with `-25` at `0x5ffe5bbc`, so the command is `0x27`. The board firmware itself keeps a default packer in its flash: a header word `0x5670436b`, version 1, size 1280, checked by `vip_vpacker_init` (F `0x8001ab80`), then loaded by a transfer of the same length 320 (F `vip_vpacker_load` `0x8001ac98`). The unit of the length 320 is taken as dwords because 320 dwords is exactly the 1280-byte body that follows the header; as bytes it would cover a quarter of the body. SE for the transfer, inferred for the unit.

| Offset | Size | Field | Read by |
|---|---|---|---|
| `0x00` | 4 | magic, the bytes `DIVO` | not checked by the library |
| `0x04` | 4 | `POBV` in a `.pb` file, `UOBV` in a `.ub` file | not checked |
| `0x08` | 4 | version `0x00010000` | not checked |
| `0x0c` | 4 | pixels per group | stored at node offset `0x1c` |
| `0x10` | 4 | dwords per group | node offset `0x20`; the row size is this times width over the group |
| `0x14`, `0x18`, `0x1c`, `0x20` | 4 each | sampling per component slot: 4 = every pixel, 2 = every other pixel, 0 = absent | not read by the plug-in |
| `0x24`, `0x28`, `0x2c`, `0x30` | 4 each | bits per component for the same four slots | `0x28` to node offset `0x60`; all four, through a two-bit class (up to 11 bits 0, 12 bits 1, more 2; `FUN_5ffe5c40`), into word `0x05000510` |
| `0x34` to `0x3f` | 12 | zero in all 48 files | |
| `0x40` | 1280 | microcode | sent to the board |

SE for what the library reads; the slot order V, Y, U, A is inferred from the files (the 4:2:2:4 files read 2,4,2,4 and DV reads 0,4,0,0, so slots 1 and 3 are chroma, slot 2 luma, slot 4 alpha).

The microcode is 32 records of 40 bytes. Each record reads as 53 six-bit fields plus 2 spare bits. A field is a 5-bit number with a flag in bit 5; two values (`0x10`, `0x11`) and the filler `0x1a` recur as separators and padding, and the rest count down in pairs (`0x0f 0x2f 0x0e 0x2e ...`), which looks like a bit or byte selector for a shifter. Only 2 to 5 records are non-zero (2 for SDTI_DV, 3 for the 12-bit 4:2:2 packings, 4 for the 4:4:4 and DV packings, 5 for 2424_8). The evidence that the fields select source positions is the pair `2424_8.pb` and `R2424_8.pb`: apart from the swap of two 8-field groups in records 0, 2 and 3 (checked over all 32 records) their records are equal, which matches the guide's "R" rule (halves of a pixel pair swapped). Which byte of the output each field routes is **not decoded**: the hardware that interprets the table is not specified anywhere we hold, so the byte tables in section 4 come from the guide, not from the microcode. inferred (record layout and the swap), unknown (field meaning).

| File | Pixels per group | Dwords per group | Sampling V,Y,U,A | Bits V,Y,U,A | Microcode records used | sha256 (first 16) |
|---|---|---|---|---|---|---|
| 2424_12_in_16_L.pb | 2 | 3 | 2,4,2,4 | 12,12,12,11 | 3 | c6558d31352db107 |
| 2424_12_in_16_R.pb | 2 | 3 | 2,4,2,4 | 12,12,12,11 | 3 | 268b916f4aa53f3c |
| 2424_8.pb | 4 | 3 | 2,4,2,4 | 8,8,8,8 | 5 | ec8728ec1d19ca47 |
| 242_12_in_16_L.pb | 2 | 2 | 2,4,2,0 | 12,12,12,0 | 3 | bc99b45c81548165 |
| 242_12_in_16_R.pb | 2 | 2 | 2,4,2,0 | 12,12,12,0 | 3 | a5e12d524ebb3848 |
| 444_10_in_16_L.pb | 2 | 3 | 4,4,4,0 | 10,10,10,0 | 4 | 499af1a2bdd18a95 |
| 444_10_in_16_R.pb | 2 | 1 | 4,4,4,0 | 10,10,10,0 | 3 | bf2c2fc921fe73f2 |
| 444_12_in_16_L.pb | 2 | 3 | 4,4,4,0 | 12,12,12,0 | 4 | 216cbfe8b915327b |
| 444_12_in_16_R.pb | 2 | 3 | 4,4,4,0 | 12,12,12,0 | 4 | 2aebf2d7f79df28f |
| 444_13_in_16_L.pb | 2 | 3 | 4,4,4,0 | 13,13,13,0 | 4 | 56b7f689df503c7f |
| 444_13_in_16_R.pb | 2 | 3 | 4,4,4,0 | 13,13,13,0 | 4 | 9838c94d2bb3dceb |
| DV.pb | 4 | 1 | 0,4,0,0 | 0,8,0,0 | 4 | 9383abf608b0b4af |
| R2424_12_in_16_L.pb | 2 | 3 | 2,4,2,4 | 12,12,12,11 | 3 | 64d26297789bdc45 |
| R2424_12_in_16_R.pb | 2 | 3 | 2,4,2,4 | 12,12,12,11 | 3 | 6e3af76974fc72ce |
| R2424_8.pb | 4 | 3 | 2,4,2,4 | 8,8,8,8 | 5 | c13ce44a44856355 |
| R242_12_in_16_L.pb | 2 | 2 | 2,4,2,0 | 12,12,12,0 | 3 | 131e6c433035fb43 |
| R242_12_in_16_R.pb | 2 | 2 | 2,4,2,0 | 12,12,12,0 | 3 | 9eda61493ddacf72 |
| SDTI_DV.pb | 2 | 1 | 2,4,2,0 | 8,8,8,0 | 2 | 955cc8407ca925ae |

The `.pb` files held are the 18 above. They cover only the packings added in the 2.4 overlay and `444_10_in_16_L`; the capture files for the older packings (`4444_8.pb`, `R4444_8.pb`, `444_8.pb`, `242_8.pb`, ...) are in the base 1.2 package. SE for the file list; unknown for the missing files.

Observations about the files: the `.z` and `.l8` suffixes exist only for the six 8-bit packings `0x35` to `0x3a`, and only as playout files.

**`444_10_in_16_R`.** Header as read, identical in the `.pb` and the `.ub`: pixels per group 2, dwords per group 1, sampling 4,4,4,0, depth 10,10,10,0, three non-zero microcode records. Two pixels in one dword is 16 bits per pixel, which cannot hold three 10-bit components and contradicts the 48 bits per pixel the name (`in_16` per component, three components) gives. Every sibling (`444_10_in_16_L`, `444_12_in_16_L` and `_R`, `444_13_in_16_L` and `_R`) reads 2 / 3 and has four records, and the guide draws the `_L` figure at 48 bits (Figure C-28, p. 101). The page therefore uses 2 pixels per 3 dwords (6 bytes per pixel) for this packing, with the high pad bits zero by the `_R` rule. inferred; the header may be a vendor error or may describe different packing behaviour, and no capture settles it.

## 6. Fields, rows and lines

**Capture type decides the memory layout.** Control word 6 is 4 (one field per buffer) or 1 (a frame per buffer, V `divoSetMemControl`; F `video_start_transfer`). SE.

- **Field mode (4).** `video_in_vip_program_dmas` (F `0x8000f3d0`) programs one transfer per field into consecutive pages. A buffer is one field's active lines, line 0 first, in memory order. SE.
- **Frame mode (1).** `video_frin_vip_program_dmas` (F `0x80012540`) programs each field with a row skip equal to the row length, so a field's lines land on every other row of the buffer. The buffer is lines-per-field x 2 rows. Field line `k` of the field written to the even rows is row `2k`; for the other field it is row `2k + 1`. SE.

**Which field takes which rows.** The firmware's choice is made in `video_frin_vip_program_dmas` from three values: `dominance` (control word 7, 0 or 1), `timing` (0 for 525, 1 for 625) and the low bit of `field_count`. With `odd = ((dominance == 0) != (timing == 0)) != ((field_count & 1) == 0)` the field goes to the odd rows when `odd` and to the even rows otherwise. Checked in the page-by-page loop: when `odd` is clear every segment starts on an even row, when set on an odd row (F `0x80012b94` and `0x80012ba4`). The same expression with the roles of timing and dominance appears in the MSC thread (F `rpc_msc_thread` `0x800089f0`). The stride set-up for the page-by-page loop is at `0x800126b4` to `0x800126bc` (software expectation, disassembly). SE. Written out:

| Standard | Dominance | Field count even | Field count odd |
|---|---|---|---|
| 525 | F1 dominant (0) | odd rows | even rows |
| 525 | F2 dominant (1) | even rows | odd rows |
| 625 | F1 dominant (0) | even rows | odd rows |
| 625 | F2 dominant (1) | odd rows | even rows |

Mapping this to Field 1 and Field 2 takes two assumptions. First, the low bit of `field_count` is the video F bit (0 = Field 1, the F bit of the EAV/SAV words, guide p. 32): the firmware keeps `field_count` equal in parity to a field-bit word that `rpc_init` sets at start-up to 0 or 1 from a value whose source was not traced. Second, dominance 0 is `VL_F1_IS_DOMINANT` and 1 is `VL_F2_IS_DOMINANT` (the plug-in passes the VL value through; the VL header is not held). With both, the table says the Field 1 rows are odd for 525 F1-dominant and even for 625 F1-dominant, and the guide's deinterlace example (p. 35) says exactly that for output: in 525 with F1 dominant the field with the topmost line is Field 2 (`F1_is_first = 0`), in 625 it is Field 1; with F2 dominant both swap. All four cases agree. inferred. The guide's own picture (Figure 2-2, p. 33) shows the same: in 525 the first raster line is a Field 2 line (283) above Field 1 line 21. established (guide) for the output convention; inferred that capture uses the same one.

Time order inside a frame buffer: in frame mode `video_start_transfer` takes a new buffer only at an even `field_count` (the capture-type-1-and-even-count test in the function) and the second field fills the other rows of the same buffer. So the first field in time is the even-count one, and the table says which rows it gets. SE.

**Line ranges.** `_divoMemSizeandOffset` (V `0x5ffe63a0`) writes the capture window to the board and the firmware writes the same defaults in `rpc_set_size` (F `0x8000a030`); the numbers agree for every field except the horizontal end, which the library sets one count higher. The table holds board line numbers, which are not the guide's raster line numbers.

| | 525 | 625 |
|---|---|---|
| Horizontal start (library: `divoTimingTableIn` entry 0 plus 2 x x-offset) | 267 (`0x10b`) | 279 (`0x117`) |
| Horizontal end (firmware immediate / library computed) | 1706 (`0x6aa`) / 1707 | 1718 (`0x6b6`) / 1719 |
| Window A (registers `0x07e08034` start, `0x07e08038` end) | lines 17 to 259 | lines 23 to 310 |
| Window B (registers `0x07e08040` start, `0x07e08044` end) | lines 17 to 259 | lines 22 to 309 |
| Lines per window | 243 | 288 |
| Lines per frame | 486 | 576 |
| Guide: Field 1 active lines (p. 33) | 21 to 263 (243, after 20 blank) | 23 to 310 (288, after 22 blank) |
| Guide: Field 2 active lines (p. 33) | 283 to 525 (243, after 19 blank) | 336 to 623 (288, after 23 blank, then 2 blank) |

The library adds its vertical offset to both window starts and ends. The horizontal window is in bytes of the 4:2:2 stream, two per pixel: 1440 bytes for 720 pixels. The vertical start values are the tables `divoTimingTableIn` (`0x5fff60c8`: 525 is 267, 17, 17; 625 is 279, 22, 23) and `divoTimingTableOut` (`0x5fff60d8`: 269, 17, 17 and 281, 22, 23, the playout values, two counts higher horizontally). The horizontal ends are computed: in the capture branch of `_divoMemSizeandOffset` the end is the start plus twice the width (`addu s7,t2,s6` at `0x5ffe6460`, with `t2` the width doubled at `0x5ffe641c`), so 267 + 1440 = 1707 and 279 + 1440 = 1719; the playout branch adds one more (269 + 1441 = 1710 and 281 + 1441 = 1722), which equals the firmware's playout immediates `0x6ae` and `0x6ba`. The capture ends are therefore one above the firmware's `0x6aa` and `0x6b6`; no immediate 1707 or 1719 exists, and whether the register end is inclusive was not traced. The firmware addresses these registers by their KSEG1 aliases (window offset `0x07e08034` is `0xa7e08034`). Window A matches the guide's Field 1 numbering exactly for 625 (23 to 310) and window B matches Field 2 with an offset of 314 (336 to 623); for 525 both windows are 17 to 259, four lines before the guide's Field 1 numbering. So window A is read as Field 1 and window B as Field 2 for 625 only; the board's line origin for 525 is unknown. SE for the numbers, inferred for the pairing.

SDTI modes 1 and 2 (control `0x4d`, node offset `0x68`) move the window starts and ends by a few lines (mode 1 moves window A one line later, 525 only; mode 2 moves every window 5 to 6 lines earlier on a capture pipe). Separately, the firmware captures the whole raster, `0xdbf24` bytes (900,900 = 525 lines x 1716 bytes) or `0x107ac0` bytes (1,080,000 = 625 x 1728) per frame, vertical blanking included, when its raster word is non-zero (F `recompute_vparams` `0x8000d73c`); `vlist_evaluate` sets that word from firmware control index `0x17` (jump-table entry at `0x8002e38c`, handler at `0x80006b40`; the index follows from the entries for the capture type, 6, and start and stop, `0x13`, at `0x8002e348` and `0x8002e37c`), and which plug-in control sends index `0x17` was not traced. The plug-in has a "Data raster mode not supported" message on a path that was not traced. SE; the raster layout is not described here.

**VBI lines.** The image buffer holds active lines only. VITC is read by separate hardware from two candidate lines: the firmware's default line number is 14 (`DAT_800582ac`, set in `video_init`), and `rpc_set_vitc_line` (F `0x8000b2c0`) writes the pair into window bytes `0x07e0801c` and `0x07e08020` (the firmware's KSEG1 aliases `0xa7e0801c` and `0xa7e08020`): 525 uses 11 and 10, 625 uses 14 and 13 (line number minus 3 and 4 for 525, the line number and one less for 625). The firmware tries one buffer, then the other, against a CRC; which register feeds which buffer was not traced. SE.

## 7. What one completion packet covers

Word 6 is the number of bytes this transfer wrote: one field's bytes in field mode (capture type 4), the whole frame buffer in frame mode (capture type 1).

- **Field mode:** one packet per field. Word 6 is the field's bytes (lines x row bytes). The stream count (words 4 and 5) advances by one per field. SE.
- **Frame mode:** one packet per frame buffer. Word 6 is the whole buffer, both fields (the firmware's transfer size doubles for type 1, F `recompute_vparams`). The count advances by two per frame (F `rpc_msc_thread`: one per field time plus one more for type 1). The packet is built when the buffer's last descriptor completes. Which of the two field interrupts raises it was not retraced; the existing reading of "one per buffer" ([video-in.md](video-in.md) section 4) stands. SE, inferred for the timing.
- **Order of the count steps:** the count is read from the firmware's own words at packet time, then the firmware advances `field_count`. `video_in_linc_eof` (F `0x80010d2c`) stores the old value plus 1 at `0x80011008`; in states 2 and 4 it may then add one more at `0x80011050`, `0x8001108c`, `0x800110cc` or `0x8001110c`, depending on dominance and its field-bit word, to bring the parity into line. The other completion path, the code at `0x80011700` inside the `video_in_linc2_eof` symbol range, stores the old value plus 1 at `0x80011920` and makes no parity correction. In frame mode the buffer for the next frame is taken at the next even `field_count`. SE.
- **VITC block (words 9 to 15, valid flag in word 7):** `video_in_pack_vitc` (F `0x8000e354`) decodes the raw VITC cells into one block, taking the 525 branch when the timing word at `0x8005824c` (`vparams` offset `0xc`, loaded at `0x8000e400`) is zero and the 625 branch otherwise (`bnel` at `0x8000e404`): word 9 hours, word 10 minutes, word 11 seconds, word 12 frames, all as decimal numbers; word 13 a tag word (encoding below); byte 0x14 of the block (the first byte of word 14) holds three flags (bit 7 drop frame, bit 6 colour frame, bit 5 the field flag, taken from group 3 for 525 and group 7 for 625); byte 0x15 holds three binary-group flag bits; bytes 0x16 to 0x19 hold the 32 user bits, two nibbles per byte, with the even cell in the low nibble. Word 8 stays 0 and words 16 to 22 stay unfilled; the packet carries only the VITC of the field whose end-of-field raised it. SE for the decoding; the names (drop frame, colour frame, binary-group flags) are inferred from the standard's group layout.

  **Word 13 encoding.** Bits 15:8 are the standard tag: `0x1` for 525 (instruction `ori` of `0x100` at `0x8000e464`), `0x2` for 625 (`ori` of `0x200` at `0x8000e4f4`). The low bits and bit 16 depend on the standard:

  | Standard | Condition | Word 13 | Set at |
  |---|---|---|---|
  | 525 | bit 4 of raw cell word 1 is set (the same bit that becomes bit 7 of byte `0x14`, so read as drop frame) | `0x10101` = bit 16, tag `0x1`, bit 0 | `0x8000e474` (`0x101`), `0x8000e478` and `0x8000e490` (OR with `0x10000` from the `lui` at `0x8000e414`) |
  | 525 | that bit is clear | `0x102` = tag `0x1`, bit 1 | `0x8000e498` |
  | 625 | always | `0x204` = tag `0x2`, bit 2 | `0x8000e4f4` and `0x8000e508` |

  The condition in the 525 case is the `bgezl` at `0x8000e480` on the word shifted left 27. So bit 0, bit 1 and bit 2 are one-hot flags for 525 drop, 525 non-drop and 625, and bit 16 repeats the 525 drop case. What the host does with these bits was not traced; the names above are inferred from the shared source bit. SE for the values, inferred for the names.

## 8. Generating a valid capture buffer

1. Choose capture type 1 or 4, a packing, and the width (a multiple of the packing's group).
2. Compute row bytes, lines per field (243/288) and the buffer size (section 3); write the packet's word 6 as that size.
3. For each field in order of field count: in field mode write its lines to rows 0 to n-1 of a fresh buffer; in frame mode write line `k` to row `2k` or `2k + 1` as the table in section 6 says for the current standard, dominance and field-count parity, and complete the buffer after the second field.
4. Fill each pixel as the section 4 table says, with pad bits as in section 3; byte order of a row is the byte order of the table (not a dword byte swap; whether the host DMA path swaps was not traced).
5. Send the completion packet (video-in section 4): size, count (field +1, frame +2), clock, VITC block if a VITC line was "present".

## 9. What is still open

Listed on [video-in.md section 8](video-in.md#8-what-the-shipped-software-leaves-open): the microcode field meaning and the 1.2 capture packer files; the 444_10_in_16_R file and the `4_4` layout; the source of the field-bit word and the VL numeric constants behind the F1/F2 reading; the 525 line origin; the raster layouts; whether the DMA path swaps bytes; the colour-matrix tables.
