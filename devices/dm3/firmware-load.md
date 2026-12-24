# DM3 firmware: the eight FPGA configurations, how they are loaded, the identity text, reset

Status: **first full pass, not independently reviewed.** Grades and tags are defined in the [README](README.md). The
"firmware" of the DM3 is **eight FPGA configurations**, not code for a processor. The shipped IRIX software holds the
bitstreams as text files and the host programs them through the PIO window; nothing runs on the board but those
configurations. The kernel build for Tezro, Onyx 350 and Origin 3000 hosts (K35) and the library (L) are the same code
as the Octane2 pair for every access this page lists, except the reset case of section 6 (README section 2).

## 1. What is loaded

| n | Role | Library name | File (`.mcs`, Intel HEX text) | Image bytes | Programming style (kind) |
|---|---|---|---|---|---|
| 0 | GIF (DMA, local bus, PIO) | `gif_1.xla` | `gif_1.xla.mcs` | 179,233 | 1: bit-serial through `fpga_prog` |
| 1 | packer | `packer_<name>.xla` | 21 files | 104,066 | 0: handshaked byte port |
| 2 | unpacker | `unpacker_<name>.xla` | 21 files | 104,066 | 0 |
| 3 | output colour converter | `oxcc` | `oxcc.mcs` | 318,256 | 2: blind byte store |
| 4 | input colour converter | `ixcc` | `ixcc.mcs` | 318,256 | 2 |
| 5 | HDOC | `hdoc_hd.xla` or `hdoc_sd.xla`, with `_fast` or not | 4 files | 104,066 | 0 |
| 6 | VIF | `vif_hd.xla` (normal start-up), `vif_sd.xla` on an SD path | 2 files | 104,066 | 0 |
| 7 | CLINK | `clink` | `clink.mcs` | 35,428 | 0 |

Established (L `xthd_fpga_info`, eight records of seven 32-bit words). The files live in
`usr/dmedia/ucode/xtdigvid/` of the software set; the library takes the directory from the environment variable
`_XTDIGVID_MCS_ROOT` when it is set (an empty value counts), else uses the absolute path `/usr/dmedia/ucode/xtdigvid/`.
Diagnostic builds (`diag_*`, `ixcc_2`, `oxcc_2`) ship in the same directory; nothing but the diagnostic loads them.
The vendor part of each FPGA is **unknown**: no part name is in any bitstream. The first data byte of the 104,066-byte
images is `0xff`; the colour-converter files begin `ff ff ff ff 55 99 aa 66`, which is the Virtex-family sync word
with each byte bit-reversed (**inferred**; no Xilinx document was consulted), so the converters are likely Virtex-class
parts and the others earlier families.

Each record also carries: a **select word** (one-hot, the FPGA a control pulse is aimed at), a **port offset**, and
**DONE** and **INIT** masks for `fpga_prog`:

| n | Select | Port offset | DONE mask | INIT mask |
|---|---|---|---|---|
| 0 GIF | 0x00 | 0x0000 | 0x0001 | 0x0002 |
| 1 packer | 0x01 | 0x0800 | 0x0004 | 0x0008 |
| 2 unpacker | 0x02 | 0x1000 | 0x0010 | 0x0020 |
| 3 OXCC | 0x20 | 0x3000 | 0x0100 | 0x0200 |
| 4 IXCC | 0x10 | 0x2800 | 0x0040 | 0x0080 |
| 5 HDOC | 0x08 | 0x2000 | 0x1000 | 0x2000 |
| 6 VIF | 0x04 | 0x1800 | 0x0400 | 0x0800 |
| 7 CLINK | 0x40 | 0x3800 | 0x4000 | 0x8000 |

Each of the seven FPGAs behind the GIF owns a 0x800-byte region of the GIF register file at `0x800000` plus its
port offset: its **status port** is word 1 of the region (`0x800004 | off`) and its **data port** is the same with bit
19 set (`0x880004 | off`). The select word's role as a one-hot target and bit 7 of the control word as a program
strobe level are **inferred**; the values and the pulse shape are established.
The GIF's port offset is 0, but it loads through `fpga_prog`, so no ready poll is made at `0x800004` (`gif_reset`): the
bit 7 polls are at `0x800004 | off` with `off` of `0x800` and above (established, L libdigvid `.text` 0x4170f0). The register map's note that the
load path polls `gif_reset` for `0x80` means those ports.

## 2. File format

Intel HEX text, CR LF line ends, 16 data bytes per record with one short last record, extended-segment (type 2) records
setting a 64 KiB-aligned base, a type 1 end record. Established (L `xilinx_load_intel`):

- Each line starts with `:`; `count`, 16-bit address and type are read in hex; the record checksum must sum to 0 mod 256.
- Type 2 sets the base to the segment value shifted left 4. Any other type than 2 stores its data at `base + address`.
  Type 1 ends the file.
- Acceptance: the last record is type 1 and the byte count equals the table's image size exactly. For kinds 0 and 1
  only, a length count is also checked: the bytes 1 to 4 of the image, each taken least-significant bit first (the
  high four bits of byte 1, all of bytes 2 and 3, the low four of byte 4), rebuild a 24-bit number; `|8 * size - number|`
  must be below 9. The shipped files carry numbers 7 below `8 * size`. Kind 2 skips the check.
- The first bytes of the GIF image are `ff 84 7a 08 f8`; of the 104,066-byte images `ff 04 d3 02 f9`; of CLINK
  `ff 04 a2 8c f9`.

A model that does not execute the bitstreams must still accept the byte stream as the protocol below delivers it; it
may ignore the contents. It can recognise which image was loaded only by the file name, which the guest never presents
to the board: the host reads the file, so the board sees bytes. A model that wants to know the selected packing has to
decode the bitstream's identity (**unknown**; no identity register is documented) or take it from a property
([video-paths.md](video-paths.md) section 5).

## 3. The load protocol

`wait(n)` below is the library's delay helper: it stores 0 to `xg_error_cause` (`0x6c`) `floor((n + 19) / 20)`
times. It is a store count, not a timer (established, L `write_word+0x80`). Stores of 0 to `0x6c` clear
nothing because the clear is a write of the value read. Counts: `wait(20)` 1, `wait(100)` 5, `wait(120)` 6,
`wait(300)` 15, `wait(400)` 20, `wait(1000)` 50, `wait(4000)` 200, `wait(5000)` 250, `wait(176000)` 8800,
`wait(4000000)` 200000.

### 3.1 GIF (kind 1), through `fpga_prog` (`0x120000`)

Write layout: bits 7:0 a data byte, bit 8 a clock, bit 9 a strobe that is high in the idle and active-data states. Read
layout: bit 0 DONE, bit 1 INIT (the driver's message names it INIT_L, active low, so it reads 1 when not asserted),
bits 15:2 the DONE and INIT pairs of the table above. Names are **inferred**; values and tests are established.

| Step | Access | Value or test | Failure |
|---|---|---|---|
| 1 | store `0x300`, `wait(300)` | | |
| 2 | store `0x100`, `wait(400)` | | |
| 3 | store `0x300` | | |
| 4 | load | bit 0 (DONE) must be 0 | `gif_start_programming: DONE set at start` |
| 5 | `wait(176000)` | | |
| 6 | up to 1000 times: load; stop when bit 1 (INIT) is 1; else `wait(4000)` | INIT within 1000 reads | `gif_start_programming: INIT timed out` |
| 7 | `wait(5000)` | | |
| 8 | store `0x200`, `wait(20)`, store `0x300`, `wait(20)` | one clock pair, data 0 | |
| per byte | eight times: store `b \| 0x200`, `wait(20)`, store `b \| 0x300`, `wait(20)` | the byte is written unshifted eight times | |
| stop 1 | load | bit 1 (INIT) must still be 1 | `gif_stop_programming: INIT_L is active` |
| stop 2 | ten times: store `0x200`, `wait(20)`, store `0x300`, `wait(20)` | | |
| stop 3 | up to 10 times: `wait(120)`, load; stop when bit 0 (DONE) is 1 | DONE within 10 reads | `gif_stop_programming: DONE timed out` |

The shipped GIF image makes 1,433,875 clock pairs against a length count of 1,433,857 inside the image (an 18-pulse
margin; reason **unknown**). The kernel has its own byte-write ioctl (`0x6864760e`) that clocks a byte as eight rounds of
three `b|0x200` stores and three `b|0x300` stores; the library does not use it.

### 3.2 The other seven (kinds 0 and 2), through the GIF

Control goes to `gif_prog_control` (`0x80000c`), data to the per-FPGA ports. `sel`, `off`, `D`, `I` are the record's select,
port offset, DONE and INIT masks; `G` is the word read from `0x120000`. `check` is 1 at start-up (`xhdInit`) and 0 for
every reload at path commit.

| Step | Access | Value or test | Failure |
|---|---|---|---|
| 1 (`check`) | load | bit 0 (GIF DONE) must be 1 | `others_start_programming: gif not loaded yet` |
| 2 | store `0x80000c` = `sel \| 0x80`, `wait(300)` | | |
| 3 | store `sel`, `wait(400)` | bit 7 clear | |
| 4 | store `sel \| 0x80` | | |
| 5 (`check`) | load | `G & D` must not equal `D` | `others_start_programming: DONE set at start` |
| 6 | `wait(176000)` | | |
| 7 | with `check`: up to 1000 times load; stop when `G & I == I`; else `wait(4000)`. Without: one `wait(4000000)` and no read | | `others_start_programming: <name> INIT timed out` |
| 8 | `wait(5000)` | | |
| per byte (kind 0) | up to 10 loads of `0x800004 \| off`: bit 7 (READY) must be 1, no delay between; then store `b` (a word) to `0x880004 \| off`, no wait | | `others_program_byte: <name> READY timed out` |
| per byte (kind 2) | store `b` to `0x800004 \| off`; no read | | |
| last byte (`check`) | load `0x120000`: `G & I` must be non-zero | | `others_program_byte: INIT_L active!` |
| stop | with `check`: up to 10 times load; stop when `G & D == D`; else `wait(100)`. Without: one `wait(1000)`, no read | | `others_stop_programming: <name> DONE timed out` |

So bytes of kinds 0 and 2 are sent once each (not eight times). Without `check` the library reads only the per-byte
READY of kind 0: success is the fixed waits, the READY polls and one more wait. What READY means electrically and how long
it stays low after a byte is **unknown**; the library polls at most 10 times.

### 3.3 What the library reads back during a load, in one table

All established (L). A model must make each row pass.

| Register | Expected | When |
|---|---|---|
| `0x120000` bit 0 | 0 | GIF, after the `0x300`, `0x100`, `0x300` stores |
| `0x120000` bit 1 | 1 | GIF, within 1000 reads after `wait(176000)` |
| `0x120000` bit 1 | 1 | GIF, after the last byte |
| `0x120000` bit 0 | 1 | GIF, within 10 reads after the extra clock pairs |
| `0x120000` bit 0 | 1 | each other FPGA, before programming (`check`) |
| `0x120000` `D` bit | 0 | each other FPGA, after the select pulse (`check`) |
| `0x120000` `I` bit | 1 | each other FPGA, within 1000 reads, and again before the last byte (`check`) |
| `0x800004 \| off` bit 7 | 1 | each byte of a kind 0 FPGA, within 10 reads |
| `0x120000` `D` bit | 1 | each other FPGA, within 10 reads after the last byte (`check`) |

`xhdInit` stops at the first failing load: no retry, no fallback image, and the ML device never appears.

## 4. When the library loads what

`xhdInit` (once per daemon or first client): get-NIC ioctl (section 7); parse `Part`; load the GIF; **reset ioctl with
argument 3**; load the seven others in the order CLINK, HDOC, OXCC, UNPACKER, VIF, PACKER, IXCC; **reset ioctl with
argument 4**; reset the CLINK UART (store 1 then 0 to `clink_uart_reset`); pulse the CLINK reset again when an input
path is opened while the output pipe is idle. The initial packer and unpacker images are `packer_444_8` and `unpacker_444_8` (4:4:4, 8 bits, natural order).
`xhdCommitPathControls` reloads, with `check` 0, the VIF (standard or high definition), HDOC, packer and unpacker when a path
is committed with a different format; each reload is followed by a rewrite of the registers of that block, so the library
never relies on a value surviving a reload. The two colour converters and CLINK are never reloaded after initialisation.
The environment variable `_XTDIGVID_NO_VBOB_SUPPORT` makes `xhdInit` also write the CLINK pattern generator
([video-paths.md](video-paths.md) section 3).

## 5. Choosing the packer, unpacker and HDOC images

- **Packer and unpacker.** Named `packer_<name>` and `unpacker_<name>` from the path's packing and sampling
  ([video-paths.md](video-paths.md) section 5).
- **HDOC.** `hdoc_hd%s.xla` (HD paths) or `hdoc_sd%s.xla` (SD), the suffix being `_fast` unless the board's `Part` has middle
  dash group 1653 and last dash group below 3. For `hdoc_sd` the `_fast` and plain files are byte-identical. For a DM3
  whose part is `030-1927-00N` or `030-1928-00N` the suffix is `_fast` (the middle group is not 1653), so `hdoc_hd_fast` is the
  image the DM3 loads (established, L `xhdInit` and `xhdCommitPathControls`; the library repeats the test with the values
  kept in the path state). The difference between the two HD files is not known.
- **HDOC status word.** The library's final write to `hdoc_status` ORs bit 17 on, except that on a board whose part has middle
  group 1653 and last group 3 or more it clears bit 17 instead. A DM3 gets bit 17 set (established, L).
  What bit 17 does is **unknown**.

## 6. Reset sequences

The reset ioctl (`0x6864760b`, argument `a`) in K35, the same shape as K30 and K27 (established, read in full for
K30; K35's case compared by structure and constants):

| Step | Condition | Action |
|---|---|---|
| 1 | `a & 5` non-zero | store 0 to each pipe's video-control shadow |
| 2 | `a` bit 0 set | if the GIF is loaded (DONE), for both pipes: store 0 to the DMA control shadow and to the pipe's DMA control register (`0x800014` pipe 0, `0x80003c` pipe 1) |
| 3 | `a` bit 0 set | zero the pipe counters (`pipe + 0x838`, `+0x834`, `+0xa08`) |
| 4 | `a` bit 0 set | **chimera type 0 only** (every node the kernel does not classify as SN12 family, **inferred** to include the Origin 3000 compute node): `xwidget_reset(widget)`, then `xtdigvid_init_xg` (control, both destination words, vectors, request-timeout store and cause check, error enable, water-mark read-modify-write). On the SN12 family (Tezro, Onyx 350, Origin 350, Onyx 4; README section 2) the whole step is skipped |
| 5 | `a` bit 0 set | invalidate every map-RAM entry (`0x8000` entries, see [dma.md](dma.md)) |
| 6 | `a` bit 1 clear | `xtdigvid_init_gif(board, (a & 4) != 0)`: checks the board-alive flag, `xtdigvid_verify_gif_loaded` (DONE in `0x120000`), loads `gif_ident` and requires its upper 24 bits to equal `0x474946` (`GIF`); then per pipe sets up the status ring and its map-RAM entries, stores the initial DMA control shadows (`0xea040` pipe 0, `0xa040` pipe 1), and calls the UST initialisation; with the re-initialise flag also stores 0 to `gif_reset` |

The library calls it with argument 3 (bits 0 and 1: reset the XG and map RAM, skip the GIF initialisation) after the GIF load
and argument 4 (bit 2: GIF initialisation with the re-initialise flag) after the last load. Failures: `xthdInitHW: couldn't
reset board` and `xthdInitHW: couldn't reset local bus`. The sequence requires the GIF to stay configured across the widget reset
(the seven loads that follow check GIF DONE), which is **inferred** evidence that the widget reset does not unconfigure the FPGAs.
What the hardware does to the XG block on a widget reset is **unknown**; on SN12 nodes no widget reset occurs.

The GIF ident is **not** read at attach: no access to the GIF window occurs in `xtdigvid_attach`, `xtdigvid_init_board` or
`xtdigvid_init_xg`. What `gif_ident` returns before the GIF is configured is **unknown**.

## The PROM's early store to offset `0x800024`

The IP35 PROM writes this offset on the DM3 before any FPGA is loaded, and it is not meant for the GIF. It is the
PROM's widget-control setup, which treats every widget on a PIC crossbar as if it might have a second register half
8 MiB up, as a PIC does for its second bus.

In PROM 6.210 (`ip35prom-6.210.img`, image addresses) the port walker `0x1fc4c5e4` calls `0x1fc4bdb4` for each usable
link that is not the host's, before it reads the link's part number. That calls `0x1fc4d20c` with flags
`0x0f003200`. The routine stores `(flags & ~0xf) | link` to the widget's `+0x24` and, when the crossbar's own part is
`0xd100`, stores the same word to `+0x800024` (the delay slot at `0x1fc4d2f0`). For the DM3 on link 13 the word is
`0x0f00320d`. The routine reads back only `+0x24`. Established from the image.

A Tezro boot on the QEMU model (`sgi-origami` 53be8d70afb7) shows the same pattern: a store to `+0x800024` of widget 12
(the V12, which has nothing there) and then one to widget 13 (the DM3). Matching these to the walker is **inferred**;
the trace records neither the program counter nor the value, and the PROM version of that run was not checked.

So the board need not answer this store, and dropping it while the GIF is unconfigured loses nothing the PROM uses
(**inferred**). If the GIF is still configured when the PROM runs again, the same offset is `pipe_start_addr2` of
pipe 0 and takes the word; that software rewrites the register before using it is **inferred**, not checked. What a
real DM3 does with the store is **unknown**.

## 7. The identity text

- The kernel builds the board's `_nic` text from the one-wire part's two 32-byte pages as
  `Part:<part>;Name:<name>;Serial:<serial>;Revision:<rev>;Group:<hh>;Capability:<hhhhhhhh>;Variety:<hh>;Laser:<hex>;`, with the
  revision from page B bytes 6 to 9 (four characters). The text layout is the generic reader's; this driver supplies only the
  accessor (`nic_access_mcr32` at window `0x9c`), so the layout is **inferred** for this board. The published inventories print
  the same fields: `part 030-1927-004 rev A` and, on the next line, `Group ff Capability ffffffff Variety ff Laser 0000009846c9`
  (established for an Onyx 350 board).
- The driver runs the one-wire exchange twice at attach (`nic_info_get` in `xtdigvid_init_board`, then `nic_vertex_info_set`
  in `xtdigvid_attach`). It requires the text to contain `Name:XT-DIGVID`, or the reader's own `page A data not available`, which
  it accepts with the message `board is XT-DIGVID (NIC reading WAR)`. It never looks for `Part` or `Revision`.
- The library fetches the text with the get-NIC ioctl into a 1024-byte buffer, extracts the `Part` value (up to 31 characters
  to the next `;`), and takes `strtol(value + 4)` and `strtol(value + 9)` as the middle and last dash groups. Nothing else is looked up.
  A missing `Part` leaves both 0, which selects the `_fast` image and the "not 1653" branch.
- The PROM reads the same port and stores the name text in its board record
  ([placement.md](placement.md) section 1.1). In the IP35 6.210 PROM the accessor at `0x1fc061fc` does a 32-bit store
  of `(pulse << 10) | (sample << 2)` to widget offset `0x98`, then 32-bit loads of the same address until bit 1 (done)
  is set. The loop at `0x1fc06218` to `0x1fc06220` has no limit, so a port whose done bit never sets hangs the PROM at
  "Discovering local IO". It then waits the delay (call at `0x1fc06228`) and returns bit 0. There is no doubleword access.
  Established from the image. The reset step passes pulse `0x208`, sample `0x41` and delay `0x1f4` (`0x1fc2ab74` to
  `0x1fc2ab80`), which are 520, 65 and 500, the one-wire reset and presence timings in microseconds (units **inferred**).
  The routine at `0x1fc2aa04` then clocks in 64 bits and checks them against a CRC-8 table, returning 3 on a mismatch
  (`0x1fc2aa64` to `0x1fc2aaf8`): that is the part's 64-bit ROM. So the part answers as the [DS2502](../ds2502/README.md)
  does (**inferred**: same command flow, part not identified). The field layout is the kernel's (`xg_nic` above).
- The kernel uses offset `0x9c` and the PROM uses `0x98`. To a big-endian host these are the high and low words of the
  doubleword at `0x98`. Whether the board decodes both as the one register is **unknown**. Both programs ship for
  this board, which suggests it ignores address bit 2 here (**inferred**). A capture of a read at each offset settles it.
- The diagnostic searches for `Part:030-1653-` and `Revision:`, stores both in globals nothing reads, and its scripts
  expect the order `Part`, `Name`, `Serial`, `Revision`, `Group`.
- **What the DM3 must return:** text containing `Name:XT-DIGVID`; a `Part:` value of the form `030-NNNN-00N` with decimal groups
  at value offsets 4 and 9 (a DM3 uses 1927 or 1928; the number is checked only against 1653); any `Revision:`; nothing checks
  the serial. The accessor drives `xg_nic` with the pulse flag at bit 10 and the sample flag at bit 2, polls bit 1 (done) until it sets, waits the caller's delay and
  returns bit 0 (data); established from the Octane2 kernel's copy ([registers.md](registers.md), [questions.md](questions.md) B4). Whether
  the board honours the delay, and the timing of the pulse and sample, are **unknown**.

## 8. Unknown

| Item | Route |
|---|---|
| The FPGA parts, families and configuration images' function | the bitstreams; not decoded |
| What READY and INIT mean electrically; delay units of `wait` | a capture of the port during a load |
| The effect of the program pulse on a block's registers; power-up values of every GIF register | register captures before and after a reload |
| What `xwidget_reset` does to the XG block and the FPGAs; why SN12 hosts skip it | the host kernel; the XG specification |
| Whether `gif_ident` is readable before the GIF is configured | a capture |
| The `_fast` HDOC image's difference from the plain one, and what status bit 17 does | the FPGA configurations |
| The DM3 NIC `Part` strings and which of 1927 and 1928 is which | more published inventories |
