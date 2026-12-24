# Scoping datasheet: SGI DMediaPro DM2 (XT-DIGVID) XIO video board, with DIVO as the fallback

Status: **scoping draft, not independently reviewed.** It records what the shipped IRIX 6.5
software for two XIO video boards reveals about their hardware, and how much remains
unknown. It is not a register manual: the DM2 register map is partly located, the
rest is sized in section 9. Labels follow [AGENTS.md](../../AGENTS.md): **E** established (read from shipped code; established only where a published manual or a measurement is cited),
**I** inferred, **U** unknown. **Established** and **inferred** are as in [AGENTS.md](../../AGENTS.md). The IRIX-side driver and daemon facts are in the sibling kernel
repository's note on the DMediaPro and DIVO software stack; this page keeps the hardware.

Also known as: DMediaPro DM2, XT-DIGVID, `xtdigvid` (kernel driver and `libdigvid.so` media library), "DM2 board"; its parts are the XG crosstalk ASIC, the GIF FPGA and the VBOB breakout box (the control link is called CLINK). The DM3 is the same design for Onyx 350 and Tezro hosts: see [DM3](../dm3/README.md).

The question it answers: can a model of the DM2 (Octane2 XIO slot) be built from what the
shipped software reveals, and is DIVO (Onyx2 XIO slot) a cheaper fallback? Short answer in
section 10.

## Common questions, answered

Short answers with the page that holds the evidence. Labels as above.

| Question | Answer |
|---|---|
| Which ring entry is posted on an abort, and how do the abort latches behave? | The driver stores `shadow \| 0x10` (bit 4, valid bits and interrupt enable clear) to the pipe's DMA control register (`0x800014` pipe 0, `0x80003c` pipe 1). It then expects an ordinary 0x80-byte ring entry with VALID and ABORTED_n (flag bits 12 to 15) for each armed slot, in arming order (**I**: the end of the DMA ioctl only returns once every slot is released, and only DONE_n and ABORTED_n release one). Whether the abort bit is a strobe or a level, and whether a posted DONE is replaced, is **U**: settled by a ring capture across an abort. [interrupts-status.md](interrupts-status.md) section 12.2 |
| What starts a pipe, where does the stream counter start, how is field parity defined? | A pipe runs once its video-enable bit (bit 0 of `0x80180c` input, `0x80200c` output) and a slot valid bit are both set; input sets video enable first, output sets it after the first slot (**E**). The driver's stream counter starts at the library's value 100 (field-1-first or progressive) or 101 (field-2-first interlaced) (**E**); the board's own count at start is **U**. The counter is bumped once per field interrupt and, on interlaced pipes, forced so its low bit equals the ring flag FIF (flag bit 6); that FIF = 1 means the second field is **I**. [pipes-timing.md](pipes-timing.md) sections 2, 4, 5 |
| What is the layout of the VBOB 0x22 timing record? | 18 bytes of body after the three header bytes: byte 3 = 6 (SD) or 5 (HD); bytes 4-5 samples per line; 6-7 active samples; 8-9 lines per frame; 10-11 field-1 active lines; 12-13 first line of field 2 (lines per frame when progressive); 14-15 field-2 active lines (0 when progressive); 16 and 17 lines from field start to the first active line, per field; 18 = pixel-clock code (4 for 74.25/1.001 MHz, 5 for 74.25, 1 other). All 16-bit values big-endian (**E**). [vbob.md](vbob.md) section 2 |
| What do bytes 0 and 1 of the 0xa6 and 0xa7 frames carry, and which ring does a message use? | Bytes 0 and 1 are **U**: the library never reads them. A 0xa6 (genlock change) is only acted on by an output-pipe handle (pipe 0) and a 0xa7 (input signal change) only by an input handle (pipe 1), so the board is expected to post each on that pipe's ring (**I**). [vbob.md](vbob.md) section 3 |
| Which genlock reference applies to each source, and how are the source-byte nibbles handled? | Message 0x21 carries one nibble per message, `8 \| code`: high nibble for the HD side, low nibble for the SD side, the other nibble 0 (**E**). Codes: INTERNAL 0, digital jack A 1, digital jack B 2, analog 3. Bit 3 as a valid marker is **I**. [vbob.md](vbob.md) section 5 |
| How do VBOB inputs map to jacks, and are 525 and 625 HD-genlock-only? | Not HD-only: the SD output jack's reference list is AUTODETECT, 525, 625 and the HD output jack's list has 525, 625 and every HD timing (**E**). Port codes: 1 and 2 HD serial, 3 and 4 SD serial, 5 and 6 the two links to the board, 7 and 8 graphics feeds (**I**). Routes per path are in [vbob.md](vbob.md) section 6 |
| Does an FPGA reset pulse clear that FPGA's register block? | **U**. Software rewrites the whole block after every reload, so it never depends on either outcome. Settled by register captures before and after a reload, or the FPGA configurations. [fpga-load.md](fpga-load.md) section 12 |
| Does the driver read the GIF ident (`0x800084`) at attach? | No. The only read is in the GIF initialisation called from the board-reset ioctl, which the library issues after loading the GIF (**E**, all three builds). [fpga-load.md](fpga-load.md) section 11 |
| One DMA slot per frame or per field on interlaced video? | One slot per buffer. A buffer is a frame in INTERLEAVED mode and a field in SINGLE_FIELD mode (two buffers per frame) (**E**). [ust-msc.md](ust-msc.md) section 1 |
| Where does deltaUST come from, and in what units? | From the kernel's transfer-complete event, not the ring: `ust_to_nano(12 * word0_extended + host_ust_sampled_when_0x80008c_was_zeroed)`, in nanoseconds (**E** for the formula, and for the factor 12 in the IP30 driver only: the IP27 and IP35 objects apply no factor, [DM3](../dm3/README.md); that the result is nanoseconds is **I**). The board register `0x80008c` is only zeroed at each transfer start, never read. [ust-msc.md](ust-msc.md) section 2 |
| How is MSC derived so that the second entry of a pair has delta 0? | MSC is the driver's field counter at the moment the completion runs, not a per-entry count. Two completions handled in the same service pass get identical MSC and UST stamps, so the second shows delta 0 (**E**). Table in [ust-msc.md](ust-msc.md) section 3 |

## Sources

| Tag | Source | Used for |
|---|---|---|
| B1 | SGI "DMediaPro DM2 and DMediaPro DM3 Software 1.1.3ml" CD set (tar sha256 `fb1d0c17…66ef`): `ml_xtdigvid` kernel objects `usr/cpu/sysgen/IP{27,30,35}boot/xtdigvid.o` (sha256 of the IP30 object `952c3d9e…772b`), `xtdigvid.o` is ELF64 big-endian relocatable with symbols and a `.debug_line`, built for n32/mips4 | widget identity, register offsets, interrupts, mapram, status ring, error causes |
| B2 | Same set: user-space ML module `usr/lib32/mlmodule/libdigvid.so` (sha256 `aacf8d4a…c2ca`, n32, stripped of non-dynamic symbols) and `libML.so.1`, `usr/sbin/mldaemon`, `usr/bin/mlquery`, `usr/dmedia/ucode/xtdigvid/*.mcs`, `usr/dmedia/bin/vbob/*`, `usr/diags/ml_xtdigvid/bin/*` | FPGA load path, VBOB messaging, genlock, hinv text |
| B3 | Same set: `var/sysgen/{master.d,ioconfig,mtune,system}/xtdigvid` (readable configuration, not source), `usr/include/ML/ml_xtdigvid.h` (names only) | driver prefix, ioconfig class and type, tunables, custom controls |
| B4 | SGI "DIVO Option and DIVO-DVC Option" software 2.4 for IRIX 6.5.11 (product `divo_6511m`, tardist sha256 `9f2b273a…643f`): `usr/cpu/sysgen/IP{27,30,35}boot/divo.a` (members `divo.o divo_init.o divo_ioctl.o divo_intr.o divo_dma.o divo_flash.o divo_idbg.o`), `divo_al.o`, `mdivo.o`, `usr/lib32/dmedia/video/DIVO.so`, `usr/dmedia/ucode/DIVO/*`, `usr/dmedia/bin/DIVO/*` | DIVO identity, firmware, flash |
| B5 | IRIX 6.5.30 overlays: `usr/etc/videod`, `usr/lib32/dmedia/arch/{directvl,videodvl}/libvl.so.1`, `usr/include/dmedia/vl_divo.h` | what the generic VL stack carries |
| M1 | SGI DMediaPro DM2/DM3 Board Owner's Guide, 007-4317-001, printed pp. 2, 6, 7, 30 | block structure (XG ASIC, GIF FPGA, address-translation SRAM, CLINK, VIF, HDOC), LVDS rate, cabling |
| M2 | SGI DMediaPro DM2/DM3 OpenML Media Library Owner's Guide 007-4505-001; DIVO Option Owner's Guide 007-3524-004 | user-visible controls only (no registers) |
| H1 | Published `hinv -mv` captures from owner posts on public forums: two posts showing one Octane2 with a DM2 (one board barcode), a for-sale post giving a DM2 assembly revision, two Tezro records listing an XT-DIGVID, 17 unfiltered and one filtered DIVO-era `hinv` outputs and three `divohinv` outputs | board names, part numbers, widget locations |
| C1 | This repository, [crosstalk-link.md](../crosstalk/README.md), [xbow-family.md](../xbow/family.md), [bridge-family.md](../bridge/family.md) | standard Crosstalk widget register block, Bridge part and manufacturer numbers |

Decompiled C came from a Ghidra export of B1 and B2 and is navigation only. Every fact graded E
below was checked against disassembly or the object's own tables. Symbol names and strings quoted
are the ones the shipped objects carry.

## 1. Identity (DM2)

| Fact | Value | Grade |
|---|---|---|
| Crosstalk widget part number and manufacturer | part `0xc102`, manufacturer `682` (`0x2aa`). `xtdigvid_reg` calls `xwidget_driver_register(0xc102, 682, "xtdigvid_", 0)` (`xtdigvid.o` text 0xb8 to 0xc0); the same two immediates in the IP27, IP30 and IP35 objects. The argument order is part first, manufacturer second, as in the Bridge registration recorded in [bridge-family.md](../bridge/family.md) (part `0xc002`, manufacturer 54) | E |
| Part and manufacturer encode in a standard widget ID word as part in bits 27:12, manufacturer in bits 11:1 | per [crosstalk-link.md](../crosstalk/README.md) | E |
| Widget revision number | not visible: the driver never tests it. A revision does not appear in any `hinv` capture (the printed `version 0x0` is not the widget revision, see below) | U |
| Part number of the ASIC behind the widget | the Owner's Guide (M1 p. 6) calls the ASIC "XG"; the driver's messages name it the same way and name the bus behind it "Guava". Whether "XG" is a custom SGI ASIC or a programmable part is not stated | E for the name, U for the technology |
| Board assembly | `030-1653-002` (DM2 in the Octane2 captures, rev G and H seen); `030-1927-003` in two Tezro captures (the [DM3](../dm3/README.md) board; the shipped software cannot tell DM2 from DM3 beyond this part number) | E (captures) |
| `hinv` strings | `XT-DIGVID Multi-standard Digital Video: controller 0, unit 0, version 0x0` and, with `-mv`, `XT-DIGVID Board: barcode <serial> part 030-1653-002 rev G` at `Location: /hw/node/xtalk/10`. The first is the format `mlquery -i` prints (`XT-DIGVID Multi-standard Digital Video: controller %d, unit %d, version 0x%x`); the hinv program is not held here, so that it prints the same text is **I** (the captures show it) | E (format, captures) / I (hinv builds it from the same inventory entry) |
| Inventory entry | class 12 (`INV_VIDEO`), type 14 (`INV_VIDEO_XTDIGVID`) from the shipped ioconfig line `12 14 -1 -1 xtdigvid 0 0x6d687767`; unit number is assigned by ioconfig and exported as the `irix_unit` attribute; the ML layer's own index is the `dm_index` attribute | E |
| Slot in Octane2 | widget 10 (`/hw/node/xtalk/10`) in both Octane2 captures, with the FC board at 9 and the graphics board at 11; widget 13 in the Tezro captures | E (captures) |
| NIC record text and revision | the NIC text the board returns is `Part:<part>;Name:<name>;Serial:<serial>;Revision:<rev>;Group:<hh>;Capability:<hhhhhhhh>;Variety:<hh>;Laser:<hex>;`, in that order. `<rev>` is four characters taken from bytes 6 to 9 of the one-wire part's second 32-byte page; the captured boards show a single letter, `G` or `H`, which `hinv -mv` prints as `rev G`. Nothing in the driver, the library or the diagnostic validates the revision text; the library's "revision" rule uses the last group of the part number (`002`), not this letter. The generic reader copies the field byte by byte, turning `:` and `;` into `?`, `0xff` into a space and other non-printable bytes into `.` (see [the Odyssey NIC note](../../questions/v12-nic.md)), so unused bytes after the letter show as spaces if the part stores `0xff` there; what the DM2's part stores is **unknown** (the captures show only the letter); it would be settled by a raw dump of the part's second page. Details: [FPGA page, section 13](fpga-load.md#13-the-nic-record-text-and-the-revision) | E (layout, from the shipped kernel's generic reader; same accessor on this board is I) / E (captured letters) |
| Name check at attach | the driver reads the board's NIC (a one-wire part) through the access routine at window offset `0x9c`, and requires the text `Name:XT-DIGVID`; it also accepts the text `page A data not available` ("NIC reading WAR" in its own message) | E |
| Link speed note | the driver tests bit 5 of the widget status word (window offset `0xc`) and prints "400MB/s XIO slot -- may degrade performance. Prefer 800MB/s." when set. The hardware meaning of the bit (link clock or width) is not named | E for the test, U for the meaning |

## 2. PIO window and register map reachable from the driver (DM2)

The driver maps **16 MiB** of the widget: `xtalk_piomap_alloc(widget, space 0, offset 0, size 0x1000000)`
(`xtdigvid_init_board`, text 0x884). The user ML module maps the same 16 MiB again (`mmap` of 0x1000000
bytes, shared, offset 0) through the board's device node when it programs the FPGAs. All registers are
32-bit words and every store the driver makes to the window is followed by a `sync`. Offsets are from the
window base.

| Offset | What the driver does | Grade |
|---|---|---|
| `0x04`, `0x0c`, `0x24`, `0x2c`, `0x34`, `0x3c` | the standard Crosstalk widget block (registers are the odd word of each 8-byte slot, [GIF page](gif-registers.md) section 3.0): ID (0x04, not read by this driver), status (0x0c), control (0x24), request timeout (0x2c, stored 0 once), interrupt destination upper (0x34) and lower (0x3c) addresses, per [crosstalk-link.md](../crosstalk/README.md). `xtdigvid_init_xg` writes control = `(a 4-bit value from the widget, **I** its number) | (target-id & 0xf) << 22 | 0x4200`, then the interrupt destination words from the interrupt object the kernel allocates (lower address word; upper 16 address bits plus the target id at bits 19:16), then sets control bit 17 (`0x20000`) to enable the XG error interrupt after the other setup. The error handler clears control bit 17 first and re-enables nothing; the XG init routine (attach and the board-reset ioctl) is the only code that sets it ([interrupts page](interrupts-status.md) section 2) | E (stores); I (field names, from the standard block) |
| `0x5c` | packs three 8-bit interrupt vectors, graphics-video interrupt 0 in bits 7:0, interrupt 1 in bits 16:9, the XG error vector in bits 25:18, and ORs `0x20100` (bits 17 and 8) | E (stores); I (the two OR bits are per-source enables) |
| `0x64` | read-only configuration word: bits 2:0 "subsystem", bits 5:3 map-RAM size in units of 32 (printed "mapram %dk"), bits 7:6 map-RAM "type" (the driver's own debug message) | E (reads); established (the size-code and type tables, [GIF page](gif-registers.md) row `0x64`); U (what a real board presents) |
| `0x6c` | XG error cause register: the error handler reads it, writes the same value back to clear it, then decodes bits (section 5) | E |
| `0x74` | read-modify-write at init: `(x >> 16 & 0x3f) << 16 | (x >> 22 & 0x3f) << 22 | 0x3f40` | E (store); U (meaning) |
| `0x94` | read after a map-RAM parity or invalid error: the offending map-RAM address, printed `%05x` | E |
| `0x9c` | NIC access register (the one-wire reader), see section 1 | E |
| `0x100000` to about `0x100000 + 4*entries` | **map RAM**: one 32-bit entry per 16 KiB page of the board's own DMA address space, at `0x100000 + (dma_addr >> 14) * 4`. A valid entry is `(v & 0x3ffffff) << 2 | 0x20000000`, where v is the page number the caller passes: the system DMA address >> 14, **E** at both callers (`init_gif` shifts the address `xtalk_dmamap_addr` returns for the status page right by 14 before the call, IP30 text 0x68a0 and 0x5fb8; the data path shifts each 16 KiB chunk address the same way, [DMA part](dma.md) section 4); an invalidated entry is `index | 0x10000000`. `xtdigvid_write_mapram` and `xtdigvid_invalidate_mapram` (text 0x2e3ec, 0x2e380) do exactly this; the check string "(*page & ~XG_MAP_RAM_PPN_MASK) == 0" names the mask | E |
| `0x120000` | GIF FPGA programming and status register; bit 0 set means the GIF FPGA is configured (`xtdigvid_verify_gif_loaded`, text 0x5974), bit 1 is the INIT indication during programming (section 6) | E |
| `0x800000` window | the GIF FPGA's register file | E for the offsets listed |
| `0x800004` | GIF reset/enable word, cleared when `init_gif` is asked to reinitialise; never read (the READY poll of an FPGA download is at `0x800004 \| off` with a nonzero block offset, [FPGA page](fpga-load.md) section 4) | E (access); U (bit meaning) |
| `0x80000c` | per-FPGA programming control for the seven FPGAs behind the GIF (section 6) | E |
| `0x800014` (pipe 0), `0x80003c` (pipe 1) | the pipe's DMA control word; the driver keeps a shadow (`gif_dma_control_shadow`) and rewrites the whole word. Bit 12 `0x1000`, bit 10 `0x400`, bit 9 `0x200` are set and cleared by the raster configuration; the abort path sets bits through the shadow. Initial value `0xea040` (pipe 0) and `0xa040` (pipe 1) | E (offsets, initial values); I (bit roles) |
| `0x800064` (pipe 1), `0x800074` (pipe 0) | per-pipe words cleared when the pipe's status buffer is set up, and by the clink-timeout path | E (stores and pipe assignment, [DMA part](dma.md) section 8 item 3); U (meaning) |
| `0x800084` | GIF identification: upper 24 bits must read `0x474946` ("GIF" in ASCII); the low byte is the GIF version, printed "GIF version %x" at debug level 3 and above. Read only by the GIF initialisation routine, which the board-reset ioctl calls after the library has loaded the GIF ([FPGA page](fpga-load.md) section 11), not at attach. Only the upper 24 bits are compared: a value whose bits 31:8 are not `0x474946` fails that ioctl with "malfunction: invalid GIF version", and **every** low byte passes, so there is no accepted version number (IP27, IP30 and IP35 objects identical: `srl 8` and one compare, IP30 text 0x5c48 to 0x5c58) | E |
| `0x80008c` | cleared at UST initialisation (`xtdigvid_init_ust`, text 0x9ff4), just before the host UST is sampled | E (store); U (this is the board's own UST/MSC counter, **I** from the cleared-then-sampled pattern and the message "Use hw ust") |
| `0x80180c`, `0x80200c` | video control word of each pipe, written with the second shadow word (bit 0 cleared on abort) | E (stores); I (roles) |
| `0x8038ec`, `0x8038f4` | VBOB transmit doorbell (the send ioctl stores 1) and receive-buffer release (the interrupt routine stores 1 after copying a frame), [VBOB page](vbob.md) section 1 | E |
| `0x880004` | data port for the seven FPGAs behind the GIF (section 6) | E |

The remaining GIF registers (raster start addresses, vid_control, vid_control2, the ixcc and oxcc
colour-matrix registers the ML module programs, CLINK registers, LUT download) are named by strings
(`start_addr1`, `start_addr2`, `vid_control`, `vid_control2`, "Failed to program ixcc coefhi register", "Failed to
program clink_pgen_lo") but their offsets are listed in [gif-registers.md](gif-registers.md) section 4 (most from the library and diagnostic, which were read after this table was first written).

## 3. Interrupts (DM2)

- **E.** Three interrupt objects are allocated with `xtalk_intr_alloc` on the widget: "xtdigvid XG err", "xtdigvid gv 0" and
  "xtdigvid gv 1". The two video interrupts are given the kernel's video priority level and are forced to the same CPU as the error
  interrupt (the driver asserts it). They are connected to `xtdigvid_xg_intr_handler`, `xtdigvid_gv_intr_0_handler` and
  `xtdigvid_gv_intr_1_handler`. The handlers pass pipe 1 (offset `0xa3b8` in the board structure) and pipe 0 (`0x50`) respectively
  to one shared service routine, so "gv 0" belongs to pipe 1 (labelled "in", the video input) and "gv 1" to pipe 0 (labelled "out").
- **E.** The XG error interrupt reads and clears the cause word at `0x6c` (bits in section 5). The video interrupts read the status
  record the board has written into host memory (section 4) rather than a register.
- **E.** The video interrupt causes the driver logs are the bits of the status flag word. The bit numbers are read from the driver's own table: VALID 0, F 1, INPUT_OFF 2, TRS_ERROR 3, OVERFLOW 4, IN_CHANGE 5, FIF 6, F_INTR 7,
  DONE_0 to DONE_3 8 to 11, ABORTED_0 to ABORTED_3 12 to 15, CURRENT_VALID_0 and 1 at 16 and 17, CLINK_XMIT_DONE 18, CLINK_RCV_DONE 19 (**E**,
  [interrupts-status.md](interrupts-status.md) section 6, which also gives each bit's use in the service routine; the hardware meaning of a bit is **I**, from its name).
- **E.** Xbow arbitration: with the tunable `xtdigvid_xbow_arb_reg_enable` set (default 1), attach reads the widget number from its
  hardware-graph path and sets bit `5 + 8 * (widget & 3)` in a word in the Xbow register file: offset `0x11c` for widgets other than 12 to 15, `0x124` for 12 to 15
  (the IP30 object hard-codes the address `0x900000001000011c` and `0x9000000010000124`). The meaning of the bit (an arbitration
  priority or guaranteed-bandwidth enable) is **U**. The Origin builds also carry the tunables `xtdigvid_hub_io_crb_enable` and
  `xtdigvid_hub_io_crb_cnt` (three values `0xf 0x4 0xf`, each at most 15); not read further.

## 4. DMA (DM2)

Established from `xtdigvid_init_board`, `xtdigvid_init_gif`, the idbg dump routine and the strings of the DMA and interrupt code; the
bodies of `xtdigvid_dma` and the video interrupt service are read in [dma.md](dma.md) (its section 9 lists what remains).

- **E.** Two independent pipes, one for each direction; the driver's idbg dump labels pipe 1 "in" and pipe 0 "out"; each has its own state
  record of 0xa368 bytes, four DMA slots (`dma_desc[0..3]`, 0x60 bytes each), one 16 MiB `xtalk_dmamap` per slot, and a
  status page allocated with `kvpalloc` (0x800 bytes of it are mapped for the board).
- **E.** The board does not DMA through raw physical addresses. Each slot's 16 MiB map is entered into the XG map RAM (section 2) as a list of 16 KiB pages from
  the user buffer's address list (`uvaddr_to_alenlist`, `alenlist_get`, `xtalk_dmamap_list`, `xtalk_dmamap_addr`); the board's own DMA
  address for the status page is `0x8000000` for pipe 0 and `0x9000000` for pipe 1, with the pipe's data windows just below
  (`0x7ffc000` and `0x8ffc000` are invalidated at set-up).
- **E.** The board reports progress by writing a **status ring** into host memory: 16 entries of 0x80 bytes per pipe, the flag word at
  entry offset 4, a counter `status_dma_counter`, and a ring index the host's interrupt routine advances (the host's tail index, not a hardware pointer); the debug dump prints the 16 flag
  words and names each set flag from the table above. Word 0 is the board's 24-bit timestamp counter, the source of each buffer's UST, not the MSC (**E** for the use, [UST and MSC note](ust-msc.md) section 2); bytes 0x08 to 0x7f are read by no shipped code ([interrupts-status.md](interrupts-status.md) section 5), so "no software depends on them" is the end state.
- **E.** The driver tracks per descriptor an `int_sema`, an `msc` (media stream counter), a `gif_buf_idx` and a `dma_status` (values 1,
  2 and 5 are tested), and a `dma_address`. Raster geometry (line length, field lengths, interleave, line order, progressive flag,
  MSC increment) is validated and turned into the start-address words and the control word; line length must be even in some cases
  and start addresses must fit 24 bits (the messages "start_addr1 out of range", "start_addr2 out of range").
- **I.** UST and MSC stamps: the driver stores the host UST at the field interrupt and the board's counter at DMA completion, and
  corrects "unusually quick" completions; the status record carries only a 24-bit board counter, which becomes the UST, while the MSC is the host's field counter ([UST and MSC note](ust-msc.md) section 2). How the
  board generates the stamp (field counter fed by the genlocked field clock) is not shown by the driver.
- **E.** The in-flight buffer limit `XTHD_VIDEO_DMA_DEPTH` is 4: the object asserts `num_outstanding_dmas <= XTHD_VIDEO_DMA_DEPTH+1` and compiles it as the incremented count being below 6 (IP30 `xtdigvid_dma` text 0x23378 to 0x233a8), so the macro is 4, the number of slots ([DMA part](dma.md) section 5; the value is read as arithmetic of the compiled test, not from a stored constant).
- **U.** The bit roles beyond the bit-0 video enable of the words at `0x180c` and `0x200c` (the DMA start routine stores no descriptor words, [DMA part](dma.md) section 8 item 2), and the hardware side of the "valid bits" protocol (the strings
  "programming both valid bits now", "DMA_VALID_MASK", "DMA_ABORT_MASK" name them); the host side is in [dma.md](dma.md) section 4.

## 5. XG error causes (DM2)

E. `xtdigvid_xg_intr_handler` (text 0x3d180, 0xb68 bytes) tests the cause word read from `0x6c`. By bit, with the driver's own message:
0 Guava overlap; 1 Guava PIO data response overflow; 2 Guava PIO command response overflow; 3 Guava valid-when-idle; 4 Guava bad
command; 5 Guava bad interrupt; 6 Xtalk address; 7 Xtalk bad command; 8 Xtalk read request timeout; 9 Xtalk response; 10 Xtalk request;
11 graphics FIFO overflow; 12 map RAM parity (address from `0x94`); 13 map RAM invalid (address from `0x94`); 14 Guava bus command
parity; 15 Guava bus data parity; 16 Guava bus parity; 17 Xtalk request credit overflow; 18 request credit underflow; 19 response
credit overflow; 20 response credit underflow; 21 graphics cache-line credit overflow; 22 cache-line credit underflow; 23 graphics
double-word credit overflow; 25 command FIFO overflow; 26 ODMA FIFO overflow; 27 IDMA response size; 28 IDMA response invalid tag;
29 Guava write too few; 30 Xtalk write to full input FIFO. The shift amounts in the object confirm bits 1 to 23 and 25 to 30; **the message "graphics double-word
credit underflow" is printed on the same bit 22 test as the cache-line underflow message, and bit 24 is never tested** (a driver quirk; 31 messages, 30 tested bits).
The bit number of each message is E; the hardware meaning is the message text, I.

## 6. Firmware: what loads, from which file, by whom, how (DM2)

The "firmware" is **eight Xilinx FPGA configurations**, not code for a CPU. E for everything in this section unless marked.

- **Files.** `usr/dmedia/ucode/xtdigvid/<name>.mcs`, in the Intel HEX text format (the reader is `xilinx_load_intel`, message "read_intel_hex_line failed"). The root
  directory can be overridden by the environment variable `_XTDIGVID_MCS_ROOT`. The set for normal operation: `gif_1.xla` (504,169 bytes of
  HEX text), `clink` (99,681), `hdoc_sd`/`hdoc_hd` and `_fast` variants, `vif_sd`/`vif_hd`, `ixcc`, `oxcc` (895,193 each), and a family of `packer_*` and
  `unpacker_*` files, one per pixel packing (292,744 bytes each). Diagnostic builds (`diag_*`, `ixcc_2`, `oxcc_2`) ship in the diagnostics
  subset. The first data byte of a normal configuration is `0xff` and no vendor part name is visible in the bitstreams, so the FPGA parts are **U**.
- **Who.** The user-space ML module `libdigvid.so`, in the process that opens the device (loaded by `libML`; `mldaemon` only keeps the
  shared capability segment and discovers devices, it does not touch firmware). `xthd_program_xilinx(fd, name, fpga-number 0..7)` is the routine; the message
  "Loading all FPGA's with default microcode" starts it at open. The kernel driver only exposes the window (`xtdigvid_map`) and records which microcode is
  loaded for each pipe (ioctls named by the messages "SET_MCS_INFO" and "GET_MCS_INFO"); a kernel module version tag "mload version 7.0" in the driver is the
  IRIX loadable-module version marker, not a firmware loader.
- **How, GIF first.** The GIF FPGA is configured by PIO through the status/program register at `0x120000`: write `0x300`, wait 300, write `0x100`, wait
  400, write `0x300` (each delay is a count of dummy stores to the XG error-cause register `0x6c`, one per 20 units of argument, so its duration is **U**, [FPGA page](fpga-load.md) section 2); require bit 0 (DONE) clear ("DONE set at start" otherwise); poll bit 1 (INIT) up to 1000 times, a delay of 4000 units (200 dummy stores) apart ("INIT timed out");
  send each byte by writing it to bits 7:0 with bit 9 then bits 9:8 set (clock low, clock high), **eight times per byte, a 20-unit wait after each store** (the routine
  has no shift, so the same byte is written eight times; the reading that fits is one configuration bit per clock pulse, the board picking bit k of the byte on pulse k, least-significant bit first (**I**, [FPGA page](fpga-load.md) sections 7 and 9: 8 pulses per byte match the image's own bit count, a Xilinx-style serial load; which data line the GIF samples on each edge is **U**, since no software shifts and no GIF logic is shipped)); finish with ten more clock
  pairs and poll DONE (bit 0) for up to ten tries, a 120-unit wait before each read ("DONE timed out"). Then `verify_gif_loaded` reads bit 0.
- **How, the other seven.** CLINK, HDOC, OXCC, UNPACKER, VIF, PACKER and IXCC are configured **through the GIF**: write the control word at
  `0x80000c` three times (bit 7 set, cleared, set), wait, poll `0x800004 | off` for bit 7 before each byte, and send bytes to the per-FPGA data port `0x880004 | off` (OXCC and IXCC take bytes at `0x800004 | off` with no READY poll; [FPGA page](fpga-load.md) section 4); status words are compared with per-FPGA masks held in
  the table `xthd_fpga_info` (eight records of 28 bytes: a pointer to the name, a kind 0, 1 or 2, a byte count, a select word, a port offset and DONE and INIT masks). The table is dumped in [fpga-load.md](fpga-load.md) section 1 (record layout and per-FPGA values).
- **Good and bad streams.** The library judges a GIF load only from two bits of `0x120000`: after the last byte INIT (bit 1) must still read 1, and after ten more clock pairs DONE (bit 0) must read 1 within ten reads. INIT reading 0 at that point, or DONE staying 0, is the bad-stream result ("INIT_L is active", "DONE timed out"). That a corrupt stream is what drives INIT low is the usual Xilinx convention (**I**, not checked against the part's documents); the GIF returns nothing else, so a model decides success by those two bits.
- **Failure shape.** Every failure prints "[xt-digvid] Failed to load <name> FPGA with image <file>" and the open fails; a missing or bad file prints "no FPGA file" or "bad FPGA file". With the kernel side, `init_gif` fails attach with "GIF FPGA not loaded" or "invalid GIF version".
- **Audit of a boot.** The GIF image must therefore be loadable before the version word at `0x800084` can read "GIF"; everything after that depends on the other seven loads
  succeeding through the GIF.

## 7. The VBOB link (DM2)

- **E (M1 p. 2, 6, 7, 30).** Two LVDS cables, A (transmit side) and B (receive side), join the board to the VBOB. They run at seven times the video clock (189 to 519.75 MHz
  for 27 to 74.25 MHz video). The CLINK FPGA "contains the LVDS channel link control and the status logic"; VIF and HDOC FPGAs hold input and output format control.
- **E.** What the host sees of the link is a **control message channel** and nothing else: `ioctl 0x68647614` (the library's `xhdVbobWriteMessage`) sends a fixed 24-byte message plus
  a word; the driver takes an exclusive "clinkack" lock, writes the message to the CLINK transmit registers, and waits for a VBOB acknowledgement interrupt
  (events CLINK_XMIT_DONE and VBOB_CLINK_ACK, timeout path "clinkack timeout unlock"). Messages the VBOB sends arrive as CLINK_RCV_DONE and
  CLINK_DATA_RCVD events and are read back by the library. A reset-path word resets the ring pointer ("reset sdma ring ptr"). Message types seen in the library (set sync state, set routing, set
  special routing, set timing, set TV standard, set genlock source, get info, get input signal, reinit): the first bytes carry a command code (for example `0xa6` for set sync state) in
  a 24-byte frame whose byte 2 is the register number, with bit 7 set for a write. The byte layouts of the requests are decoded in [vbob.md](vbob.md) section 2 (**E**); what a real box sends beyond the bytes the library reads is **U**.
- **E.** With no VBOB (environment variable `_XTDIGVID_NO_VBOB_SUPPORT`) the library prints "Running diag version of libdigvid with no vbob support!!" and configures the CLINK FPGA to
  **generate an on-board 50 MHz clock** (messages "Failed to program clink_pgen_lo/hi"). So the board can run without the box; video I/O then has no real source or sink.
- **E.** The VBOB itself holds its own firmware, flashed by the shipped `vbob_flash` and `vbob_update1/2`: six `oxcc_N.mcs`, `csc`, `cshi`, `cslo`, `dctl`, `ecc`, `fmta`, `fmtb`, `glock`, `glue`, `hdcntl`,
  `hdoc_sd/hd`, `out`, `scxp13`, `scxp24`, `sdcntl` FPGA files plus `bootloader.bin` (a 68000-family boot image, version 1.1). The `VERSION` file names operating images `vbob_a.bin` and `vbob_b.bin` (1.3.21) that the update scripts flash, but they are not in the shipped set ([vbob.md](vbob.md)), so the box's CPU code is not available. A model can stop at the XIO side with a virtual VBOB endpoint **if** the message set the library uses is covered; **no**
  fact about the box's CPU or its internal bus is needed for that. Which messages the box answers, with what, is **U** (section 9).

## 8. Genlock (DM2)

- **E (library).** Genlock source is chosen by the library: digital jack A, digital jack B, analog, or internal (`XTDIGVID_GENLOCK_SRC_TYPE_*`); the choice is sent to the VBOB (`xhdSetVbobGenlockSrc`), the
  VBOB reports lock state and the detected input timing back, and the ML controls `ML_VIDEO_GENLOCK_TYPE`, `XTDIGVID_GENLOCK_STATE` (unlocked, locked, unknown) and
  `XTDIGVID_GENLOCK_ERROR_STATUS` (none, no signal, unknown signal, illegal combination, timing mismatch) expose it. The sync detector and the genlock generator are on the VBOB (a `glock` FPGA); no register on the
  board itself is named "genlock" in the driver.
- **E (driver).** Sync loss on a pipe reaches the host as a hardware status flag (INPUT_OFF, IN_CHANGE, "hw signal lost/gained") and a software timeout, the tunable `xtdigvid_siglost_timer` (default 175, unit not shown),
  which on expiry runs `xtdigvid_siglost_abort`: it records error 3, rewrites the control word (`0x800014`/`0x80003c`) from the pipe's shadow without setting the abort bit, and posts SYNC_LOST ([interrupts page](interrupts-status.md) section 8). The diag variable `XTDV_IGNORE_SEQLOST` suppresses a sequence-lost abort.
- **U.** The bit that reports "locked", how the sync-lost timer is armed in hardware, and what the board does with no genlock reference other than the on-board clock.

## 9. Unknowns, sized, and what settles each (DM2)

The DMA start path, the `xthd_fpga_info` table, the VBOB message set, the GIF register slots and the NIC accessor were
unknown when this page was first written and have since been read. The rows below are what is left; each sub-page owns the detail.

| Unknown | Size | What settles it |
|---|---|---|
| Rest of the DMA start path and the video interrupt service: the 97,484-byte symbol `xtdigvid_dma` is split by its log blocks and read, and the remaining questions are in [dma.md](dma.md) section 9 (meaning of `pipe+0x838` words, the `interleaved`, `ffmode` and `progressive` branches, the 16 KiB alignment) | a handful of fields | software route: `xtdigvid_configure_raster` and the ML module's raster and buffer set-up in `libdigvid.so` |
| Payloads of the event record and the unnamed words the ioctls store. The `xtdigvid_ioctl` dispatch itself is read, command by command, in the kudzu repository, `software/video/dm2-ioctl.md` | listed in its section 8 | that page names the routine for each |
| GIF register slots | about 100 slots, about 55 with a decoded software formula or written constant ([gif-registers.md](gif-registers.md) section 8) | the rest have a name and a read/write mask from the diagnostic and no software use; only the Owner's Guide block descriptions or the bitstream would give their meaning |
| Status entry layout beyond the flag word | 0x80 bytes per entry, two words known (counter, flags; flag bit order is read, [interrupts-status.md](interrupts-status.md) section 6) | nothing in shipped software reads bytes 0x08 to 0x7f; a capture of ring memory would show what the board writes (hardware route) |
| VBOB replies: the request side is read ([vbob.md](vbob.md) sections 2 and 4: about 12 message kinds in 24-byte frames and what the host does with each reply byte); what a real box sends is not | the box's reply bytes | `vbob_config` and `vbob_flash` may exercise the info reply (kind 12); otherwise a capture on a live box. The model's replies are the implementer's choice |
| XG revision, widget ID register readback, reset values, what bit 5 of status means | a handful of words | no shipped software reads them. Settled only by a capture of a board's status and ID words, which is a physical test and needs the agreement procedure in the repository rules; or recorded as "chosen by the implementer" |
| FPGA parts, bitstream internals | 8 bitstreams | not needed to model software-visible behaviour; settled by reading the bitstream headers only if a model wanted to run them |
| Colour-space maths and Flame's defaults | n/a (data path) | the packings, their selection and the open items with their routes are in the [pixel-format note](pixel-formats.md) section 6 (the configuration reader's defaults in the Flame executable, and the HD I/O figures in the DM2 guide appendix if held in another edition); the converter's matrix and LUT programming is in [gif-registers.md](gif-registers.md) |

## 10. Verdict: is a model reachable from what the shipped software reveals?

**DM2 on Octane2: yes, at the level of the contract software relies on, and no physical hardware is needed to learn it.** Established: the widget identity, the NIC check, the 16 MiB window,
the XG control/interrupt/error contract, the map-RAM page table, the GIF identity and its programming handshake, the seven-FPGA download path, the two-pipe status-ring and interrupt
structure, and the shape of the VBOB control channel. What is not yet known is bounded and sits in code already in hand (section 9 and [dma.md](dma.md) section 9: a few fields of the DMA start path and of the event record). Nothing on the DM2 board runs on a CPU: its "firmware" is FPGA configuration that the software downloads and never
interprets, so an implementation has no firmware to source. The VBOB box does have a CPU (a bootloader is shipped, its operating code is not); the model stops at the XIO side with a virtual VBOB endpoint (section 7), so that CPU is out of scope and the box's replies are chosen by the implementer, not measured. Two things remain beyond software evidence: the widget revision and reset values, and the VBOB-side behaviour beyond the messages the library sends. Both are decisions for the implementer
(documented as chosen, not as measured).

**DIVO on Onyx2 (fallback): reachable but not cheaper.** See section 11.

## 11. DIVO (lower depth)

| Fact | Value | Grade |
|---|---|---|
| Bus identity | the XIO board is a **Bridge-based PCI card**: `divo_init` calls `pciio_driver_register(0x10a9, 2, "divo_", 0)`, so it is PCI vendor `0x10a9` (SGI) device `0x0002`; the init routine configures the Bridge (`divo_init_bridge`: writes to window offsets `0x214`, `0x21c`, `0x284`, `0x28c`, `0x124`, identified in the Bridge tables of this repository only as low words of 64-bit registers, **not yet matched**) and the PCI command word (`divo_init_pcicfg`) | E (ids); I (standard Bridge) |
| Widget identity | the widget behind the PCI function is a Bridge-family widget; which part number the XIO card's bridge reads is **U** (the driver registers on PCI ids, not on a widget) | U |
| `hinv` | `DIVO Video: controller 0 unit 0: Input, Output`; with `-mv`: `DIVO Board: barcode <serial> part 030-1305-001 rev E` (also `030-1046-002` rev F/H, `030-1305-003` rev A, `030-1387-001` rev E) at `Location: /hw/module/N/slot/ioK/divo`; `divohinv` adds `VL device 0 (name DIVO_0), AL subsystem DIVO_0` | E (captures) |
| Inventory | class 12 (`INV_VIDEO`), type 10 (`INV_VIDEO_DIVO`) from the shipped ioconfig line `12 10 -1 -1 divo 0 0x6d687767` | E |
| Interrupts | two per board, `divo_intr_0` and `divo_intr_1` (two pipes), allocated through `pciio_intr_alloc`; two error handlers; the interrupt service decodes "interrupt packets" from the board (`evaluate_int_packet`) and handles a "firmware panic" | E (names); U (formats) |
| DMA | PCI bus-master DMA through the Bridge (`pciio_dmatrans_addr`), buffers by the DMS fifo and block interface (`dms_block_*`, `dms_fifo_*`); "inline control" messages (`perform_inline_control`) | E (names); U (formats) |
| **On-board CPU** | the board runs firmware `usr/dmedia/ucode/DIVO/divofw`: a 32-bit big-endian MIPS ELF (mips2, entry `0x80022b14`, text and data 0x37240 bytes at `0x80000000`), with a boot PROM image `lincprom` (entry `0xbfc00000`) and a fourth image `divofw.dvc` for DVC variants. A board "linc" ASIC is initialised by `divo_init_linc` | E (headers); U (the board CPU model, memory map and mailbox) |
| FPGAs and flash | `rpc_out`, `rpc2_in/out`, `vidif_enc/dec`, `vidif28_*` `.mcs` files and 1344-byte `.pb`/`.ub` packer files (about 50, one per pixel packing); the user-space VL module `DIVO.so` programs the packer FPGAs through `divo_xilinx_load_intel` and `divo_load_vpacker`, and burns the ELF firmware and the FPGA images into on-board FLASH with `divo_flash_write_*` (checked at start, switch `_DIVO_CHECK_FLASH`); the `initdivo` boot script starts `videod` through `divo_cmd` so the flash check runs at boot ("required for DIVO audio to work, and for hinv to be correct") | E |
| Registers | read in [devices/divo](../divo/README.md): the per-LINC window, mailbox and packet ring. The on-board firmware is still unread | see that page |

**DIVO verdict.** The PCI front door and its identity are cheap and already visible (an existing Bridge model with a PCI function 10a9:0002 would enumerate), but behind the
door sits an embedded MIPS CPU running shipped firmware over a mailbox, plus a second ASIC. A faithful DIVO model needs either a MIPS core inside the device running `divofw` with a
model of the board's bus, or a stand-in for the firmware's mailbox replies. The first is large and its board-side memory map is unknown; the second is a stand-in for firmware behaviour that the
repository rules call an approximation. DM2 has no such layer. On RE load alone DIVO is **not** the cheaper fallback; its advantages are the better-documented user-level API and the
PCI-bridge reuse. Settling DIVO needs: the Bridge writes in `divo_init_bridge` matched to the Bridge register tables, the `divo_ioctl`/`divo_dma`/`divo_intr` bodies, and a read of `divofw` itself (a 0x37240-byte MIPS program, readable with the existing MIPS tooling) to recover the
mailbox protocol and the board bus map.

## Not yet done

- No hinv program, no `libvl` device-dependent source other than the shipped `DIVO.so` strings, and no Discreet binaries were read here.
- The inventory tables of this repository were not regenerated: the new binaries are outside the configured scope.
- The DM2 and DM3 share one driver set in three platform builds; the register-level comparison with the IP35 build is in [DM3](../dm3/README.md) section 2. The XTHD objects were not compared.

## Contract parts

- [VBOB control messages](vbob.md)
- [FPGA info table and load protocol](fpga-load.md)
- [DMA start path: map RAM entries, pipe control writes, start, completion, errors](dma.md)
- [Pixel formats: packings, how one is selected, what Flame 9.0 requests by default](pixel-formats.md)
- [Video interrupts and the status ring](interrupts-status.md)
- ioctl dispatch: every command, argument block and return code (the kudzu repository, `software/video/dm2-ioctl.md`)
- [GIF FPGA registers, XG register block and the widget block](gif-registers.md)
- Discreet's DM2 module against SGI's 1.1.3ml build: [start-up contract](../xthd/xt-digvid-startup.md), [which boards Discreet drives](../../software/video/discreet-hd-video-boards.md) and [what Flame 9.0 asks for](pixel-formats.md#4-what-flame-90-asks-for-by-default)

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers), [the PIO window and register map](#2-pio-window-and-register-map-reachable-from-the-driver-dm2) and [the GIF register file](gif-registers.md#4-gif-register-map) |
| reset values | Unknown: the hardware reset value of every register, because software never reads one before writing it; would be settled by a capture of a board's registers after power-on, under the physical-test agreement. See [Reset, read, clear](gif-registers.md#7-reset-read-clear) and, for what software writes after a reset instead, [what is rewritten](fpga-load.md#12-after-a-reset-or-a-reload-what-is-rewritten) |
| bring-up sequence | [attach and first-use order](fpga-load.md#11-attach-and-first-use-order-with-addresses-k30-the-gif-ident-is-not-read-at-attach) and [firmware](#6-firmware-what-loads-from-which-file-by-whom-how-dm2) |
| interrupts | [interrupt sources and their acknowledgement](interrupts-status.md#2-interrupt-sources-and-their-acknowledgement) and [the status ring](interrupts-status.md#3-the-ring-size-location-and-base-programming) |
| DMA and descriptor formats | [the start path](dma.md#4-sequence), [map RAM](dma.md#2-map-ram-e-unless-marked) and [the 0x80-byte status entry](interrupts-status.md#5-the-0x80-byte-entry) |
| byte order | [word layouts and packings](pixel-formats.md#2-bit-layouts) (big-endian words) and [addressing](gif-registers.md#2-addressing) |
| error behaviour | [XG error causes](#5-xg-error-causes-dm2), [DMA error handling](dma.md#6-error-handling) and [an invalid map-RAM entry and abort](interrupts-status.md#12-invalid-map-ram-entry-abort-and-what-the-driver-needs-the-board-to-post) |
| timing and ordering | [when a pipe runs](pipes-timing.md#5-when-a-pipe-runs), [completion signalling](dma.md#5-completion-signalling) and [UST and MSC](ust-msc.md#2-where-ust-comes-from) |
| revision differences | [build differences](dma.md#7-build-differences-e), [the IP27 and IP35 objects](interrupts-status.md#9-ip27-and-ip35-objects) and [the NIC record and the revision](fpga-load.md#13-the-nic-record-text-and-the-revision) |
| software expectations | [what the library reads back after a load](fpga-load.md#5-what-libdigvidso-reads-back-in-one-table-decides-a-load-worked-e) and [what Flame 9.0 asks for](pixel-formats.md#4-what-flame-90-asks-for-by-default) |
| pixel formats and arithmetic | [pixel formats](pixel-formats.md#1-what-the-dm2-offers) and [the rules a model needs](pixel-formats.md#5-rules-a-model-needs) |
| algorithms | [the board DMA address space formulas](dma.md#layout-of-the-board-dma-address-space-e-for-the-formulas-i-for-the-reasons) and [the output raster](pipes-timing.md#6-the-output-raster-from-the-vbob-timing-record) |
| errata and driver workarounds | [the error cause bits and the quirk](gif-registers.md#32-the-error-cause-bits-and-the-quirk) and [notes on the scoping page](dma.md#8-scoping-page-what-the-code-shows) |
| board wiring | [identity](#1-identity-dm2), [the VBOB link](#7-the-vbob-link-dm2), [genlock](#8-genlock-dm2) and [VBOB messages](vbob.md#6-vbob-ports-routing-and-jacks) |

Checklist: complete


## Cold read

Last read at 1831d0057cd3 on 2026-12-24: 19 gaps fixed, 18 hardware-only, 12 model approximations listed below. Partial: the line count the library uses as image height 1 on an interleaved path; whether the media library guarantees 16 KiB-aligned buffers; what equality of `interlace_mode` and `videodominance` selects in `xtdigvid_configure_raster`; the event record's payloads and the name of event 256; the IP27 and IP35 interrupt and VBOB handler bodies (compared by constants only); which diagnostics load the `diag_*`, `ixcc_2` and `oxcc_2` images; how Flame codes its project depth and its default colour space.

- Widget ID reads revision 0, part `0xc102`, manufacturer 682; status bit 5 reads clear; every unlisted register resets to 0.
- `0x64` reads `0x09` (32 K map-RAM entries), though the diagnostic accepts only the 64 K size code; `0x800084` reads `0x47494601`.
- Map RAM: valid is bit 29 set and bit 28 clear, `0x94` holds the entry's byte offset, a bad entry raises cause 13 and aborts the slot; no other cause is raised.
- FPGA loads finish by clock or byte count, INIT stays 1 and READY is always 1; the GIF register file is dead until GIF DONE.
- Valid bits are latches, abort posts ABORTED for each armed slot and control bit 16 gates nothing.
- Interrupts are a write of the vector to the destination address, gated by vector-word bits 8 and 17 and control bit 17.
- A widget reset zeroes the XG block and map RAM and leaves the FPGAs configured.
- A slot completes once per frame on a field boundary, so a single-field path runs at half rate (the page has one slot per field-sized buffer there).
- Word 0 ticks every 960 ns in a 32-bit counter; the first field has FIF 1; flag F on a frame's completing entry is the previous field's parity; current-valid and bytes 8 to 127 are 0; a full ring holds the entry.
- The pixel packing comes from the `x-packing` property, not the loaded image; 4:4:4 converts with BT.601 and converter and LUT writes are not applied.
- The VBOB is a virtual endpoint: its replies, lock rule and notifications are chosen, and transmit ack and received frames use the ring named by message byte 1.
- Field period comes from the last timing record (1001/60000 s before one); the NIC part is a DS2505 with part `030-1653-002`, revision `G`.
