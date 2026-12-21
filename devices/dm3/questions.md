# DM3 open questions and the smallest test for each

Status: current as of the first full pass. Every item the other pages grade **unknown**, and every claim carried over from
the DM2 reading without being re-read in the Tezro, Onyx 350 and Origin 3000 build, is listed here. No DM3 hardware is
owned, so none of the "hardware read" routes below is to be run; each is written so that someone with such a machine and the
owner's agreement could run it as a single read-only step. Software and document routes need no hardware.

## A. Placement and identity

| # | Question | Why it matters | Route |
|---|---|---|---|
| A1 | Which brick and slot of an Origin 3000 or Onyx 3000 takes a DM3, and its widget number | placement of the model on those hosts | document: an Origin 3000 option list after 2002; published `hinv` of such a system listing an `XT-DIGVID` board; software: none (the shipped driver is placement-agnostic; the IP35 kernel's slot table and the driver package's configuration files were re-read and name no DM3 slot, see [placement.md](placement.md) section 4) |
| A2 | Which XIO slot and widget does the DM3 use in a Tezro rackmount | placement and widget number on that host | document: the rackmount guide's slot and option text (007-4643-003); a published `hinv` of a rackmount with an `XT-DIGVID` board |
| A3 | The widget identification word (`+0x04`): revision, and that part and manufacturer read `0xc102` and 682 | the PROM and kernel dispatch on it | hardware, read-only, one 32-bit read of the widget's `+0x04` through the PROM monitor on a machine with a DM3 (a standard identification register, no side effect) |
| A4 | What `+0x64` bits 2:0 are (strap, fuse or register) and the map-RAM size and type codes | a model needs a value for each | hardware, one read of `+0x64`; software: the size code table is in B6, the type strings are known, the subsystem field strap or register nature is not |
| A5 | What assemblies `030-1927-003`, `-004` and `030-1928-004` differ in, and which is "the DM3" | whether a model needs variants | document or board photograph; published `xtdigvid_hinv` output giving name, part and serial |
| A6 | Hub widget numbers on Onyx 350 and Origin 350 (inferred 0xb; 0xa on a Tezro, observed) | the test vectors for control word `0x24` | a verbose PROM trace of such a machine, or one read of the Bedrock I/O widget control word; no register of the DM3 is read |
| A7 | Which chimera type (1, 2, 4, 5) an Onyx 350 module reports. Inferred 2: a retained Onyx 350 graphics-module console capture prints "8-brick attached to module 001c01" ([the brick-class note](../../software/firmware/ip35/ip35-prom-l1-brick-class.md) section 1, item 4), and the kernel maps the brick character `8` to type 2. Only types 0 and 3 skip the UST sample, so for 1, 2, 4 and 5 alike the board's UST path is used and the exact value does not change a model | the capture is a console line, not an L1 reply; an L1 brick-type query on that machine (read-only) would confirm it |
| A8 | `+0x0c` status bit 5: what it encodes | the "400MB/s XIO slot" warning | one read of `+0x0c` on a Tezro (800 MB/s port) and an Octane2 (400 MB/s port) |
| A9 | Whether an Origin 350 can host a DM3, and if so in which XIO slot and widget number | the IP35 driver (K35) runs on Origin 350 hosts, so a model needs to know whether that topology exists; [placement.md](placement.md) section 9 lists it as unknown | document: the Origin 350 sales configuration list for that system; a published `hinv` of an Origin 350 with an `XT-DIGVID` board; software: none |

## B. Register contract

| # | Question | Route |
|---|---|---|
| B1 | Reset (power-on) values of every register; the widget control, water mark and the GIF register file | no software reads one. Hardware: a read taken before the driver attaches, from the PROM monitor, of `+0x24`, `+0x64`, `+0x74` only (the GIF window answers only after the GIF is configured) |
| B2 | Whether `gif_ident` (`0x800084`) returns anything before the GIF is configured, and its version byte on a DM3 | hardware: one read of `0x800084` after the library has loaded the GIF (the driver reads it once per initialisation, so the read is one the board has seen) |
| B3 | Whether the DMA control valid bits latch, and the register's readback | hardware: a single read of `0x800014` or `0x80003c` on an idle pipe |
| B4 | Whether the board honours the one-wire accessor's delays. The protocol itself is answered (software expectation): the accessor stores the pulse flag shifted left 10 ORed with the sample flag shifted left 2, polls bit 1 until set, waits the caller's delay and returns bit 0; read in the IP30 kernel's copy, the IP35 copy was not disassembled | one read of a DM3's one-wire page on a live board; not needed to model software, which only needs the done bit to set |
| B5 | Whether the pairs `0x800064`/`0x800074` and `0x80006c`/`0x80007c` are what they are named for | software: the service routine's use of the completion counter; hardware: none needed |
| B6 | Which size code a real XG presents. The table is answered (software expectation, the diagnostic's `hdtv_xgid`): 0 = 256K entries, 1 = 32K, 2 = 64K (the only accepted size), 3 = 96K, 4 = 128K, 6 = 192K, 5 and 7 invalid | one read of `+0x64` on a board; `hdtv_xgram`'s size use was not read |
| B7 | Bit protocols of the HDOC, VIF, packer, unpacker and colour-converter control words | the FPGA configurations; no hardware read is proposed |

## C. DMA and the status ring

| # | Question | Route |
|---|---|---|
| C1 | Content of ring bytes 8 to 0x7f; whether word 0 bits 31:24 read 0; the board's write wrap and overrun behaviour; how many entries per field and per slot | the kernel's debugger dump of a pipe's ring on a running board (host memory, not a board register) |
| C2 | Whether the ring addresses `0x8000000` and `0x9000000` are built into the board | the GIF configuration; a transaction capture of the first ring write |
| C3 | Meaning of F (flag bit 1), FIF (bit 6) and CURRENT_VALID (bits 16 and 17) | the GIF configuration; a ring capture against a known video source |
| C4 | Whether the board's DMA requests target the widget in control bits 25:22 | a transaction capture |
| C5 | What the board posts for a slot after an abort write, and for an access to an invalid map-RAM entry | a ring capture around an abort and around an unmapped access |
| C6 | Map-RAM entry bits 1:0 and 31:30, the invalid pattern, byte order and true size | a capture |
| C7 | 16 KiB alignment of user buffers and use of a full 1024-page slot | software: the media module's buffer allocation (`mluComputePathParams...` and the allocator) |
| C8 | The tick unit of the 200-tick abort timer and the 175-tick signal-loss timer | the host kernel's clock rate |

## D. Video path

| # | Question | Route |
|---|---|---|
| D1 | The rate of the board's UST counter and whether the Octane2 ratio of 12 is a board or host property | hardware: compare the counter's word 0 against a known clock; software: the host `ust_to_nano` unit (kernel, not shipped in these objects) |
| D2 | Whether video enable starts the pixel clock at once or at the next field boundary | a ring capture across a start |
| D3 | The video meaning of F and FIF; that `FIF = 1` is the second field | a capture of the flags against a known source |
| D4 | What the `_fast` HDOC image differs by and what HDOC status bit 17 does | the FPGA configurations |
| D5 | Whether the VBOB derives its output raster from the timing record by the arithmetic in [video-paths.md](video-paths.md) section 4 | the VBOB operating code (not shipped) |
| D6 | The hardware meaning of LUT control bits 3 (8) and 4 (16), the two register pairs and the index reset. Answered from the diagnostic (inferred): the control values 1, 2, 4 select the component one-hot, and the data register auto-increments (runs of stores to one address). Details in [the DM2 register page](../dm2/gif-registers.md) section 4.4 | the Owner's Guide LUT description or the converter bitstream; no further software read |
| D7 | The signed range and padding of the 12-in-16 packings, the 3214 variants, alpha handling | the packer images; nothing shipped reads a pixel back |
| D8 | Why a change of timing, packing or colour space takes seconds | the library reloads images; the board side is unobserved |

## E. FPGA load

| # | Question | Route |
|---|---|---|
| E1 | The FPGA parts and families | the bitstreams (decoding the headers against Xilinx documents); no hardware |
| E2 | What READY and INIT mean electrically; the unit of `wait` | a capture of the port during a load |
| E3 | What the program pulse does to a block's registers; power-up values of every GIF register | register captures before and after a reload |
| E4 | What `xwidget_reset` does to the XG block and the FPGAs on a compute node, and why SN12 hosts skip it | the host kernel's widget reset service; the XG specification |

## F. VBOB

| # | Question | Route |
|---|---|---|
| F1 | Which ring carries each CLINK flag; what bytes 0 and 1 of a received frame hold; whether a reply is matched to a request | the VBOB operating code; a capture showing which ring raises CLINK_RCV_DONE for each frame |
| F2 | Whether the CLINK transmitter or the box generates the acknowledge | a capture with the box disconnected |
| F3 | The port codes of the routing messages and the meaning of the output-default and TV-standard messages | the VBOB operating code; the box's own documentation |
| F4 | The flash and boot protocol of the box | `vbob_flash` and the bootloader, not read |

## G. Carried from the DM2 reading and not re-read in the Tezro, Onyx 350 and Origin 3000 build

The IP35 driver build (K35) was compared with the Octane2 build (K30) function by function by a **constant fingerprint**
(the multiset of immediates and displacements outside string and structure addresses), not by reading each K35 body. Identical
fingerprints for `xtdigvid_init_xg`, `xtdigvid_init_gif`, `xtdigvid_init_ust`, `xtdigvid_write_mapram`, `xtdigvid_invalidate_mapram`,
`xtdigvid_verify_gif_loaded`, `xtdigvid_configure_raster`, the two video handlers and the error handler support the statement
that they touch the hardware identically, but are not a proof of identical behaviour. The following were read in full in K30 and
carried to K35 on that basis, and should be re-read in K35 by a second reader:

1. The body of `xtdigvid_dma` (start order, valid-bit writes, timers). The abort routine's store is in K27, K30 and K35 alike; the second self-abort inside `xtdigvid_dma` is in K27 and K35 only (README section 2). Whether the body differs elsewhere was not re-traced.
2. The unnamed video interrupt service routine (flag decode order). Differs in UST sampling, which happens after two type tests
   rather than at entry, and in the store of that sample to `2736(s7)`, both read in K35; the link from that store to the event is inferred.
3. `xtdigvid_ioctl` (command dispatch, the CLINK send and receive cases, the reset case). The reset case and the CLINK send were
   read in K35; the rest by constants only.
4. `xtdigvid_post_event`: differs in the UST branch, read in K35; the remainder carried.
5. The library `libdigvid.so` is one file for all hosts and was read in the DM2 work, not again here.

The DM2 pages' own unknowns (for example, "what `interlace_mode` equal to `videodominance` selects in the raster routine") carry
over unchanged.

## H. Claims that most need an independent check

Each is derived in this unit and none is confirmed by a second reader. Addresses are `.text` offsets of the objects named in the
[README](README.md).

1. The Tezro, Onyx 350 and Origin 3000 driver build (K35) refuses to attach unless `xg_config` bits 2:0 read 1 (K35
   `xtdigvid_init_board` 0x998 to 0x9e0), and the PROM builds a video-board record for that value (PROM 0x1fc4ae38 to 0x1fc4af38).
2. The PROM's board type byte for that record is `0x69` and its component structure type is 31 (PROM 0x1fc4af24 to 0x1fc4af38).
3. K35's board-reset case skips `xwidget_reset` and `xtdigvid_init_xg` when `get_chimera_type(get_nasid())` is non-zero (K35 0xd56c
   to 0xd5ac, 0xec54 to 0xedd4).
4. `get_chimera_type` is a per-node byte filled once by `set_sn12_type`. No store is made when the local-block word is `0x8000`,
   `0x4000` or `0xc000`. Otherwise the L1 brick-type character gives `'7'` 1, `'8'` 2, `'9'` 3, `'0'` 4, `'Q'` 5, and any other
   character gets no store, so the byte keeps its initial value (kernel 0x13d0 to 0x14fc). The table is zero-initialised `.bss` (the pointer
   slot's relocation, inferred), so the initial value is 0; the allocation was not traced to a loader.
5. K35 and K27 contain no multiply by 12 of the extended counter where K30 has two (K30 0x316e0 and 0x3559c). An instruction search
   for the shift-subtract-shift form finds it twice in K30 and nowhere in K27 or K35, with equal counts of multiplies and of loads of 12
   in all three, and K35 at 0x31684 and 0x35b24 passes the counter unscaled. Not a full trace.
6. For chimera types other than 0 and 3 the service samples the host clock (`update_ust`, `get_ust_nano` into `sp+16`) after two type
   tests, not at entry (K35 0x34f28 to 0x34fdc). The first test is on `get_chimera_type` of the value `get_nasid` returns, for 3; the second
   is `get_chimera_type` again, for 0. The `jalr t9` at 0x34f28 is `get_nasid`: `t9` is built at 0x34e84 to 0x34e9c from relocations that
   name it. The sample is loaded at 0x3bc80 and stored to `2736(s7)` by the delay-slot store at 0x3bc88, reached from the branches at
   0x3bb3c and 0x3bb44. The link from that store to the event posted by `xtdigvid_post_event` (0x10d68 to 0x11cec) is **inferred**; the
   loads of `2736(s7)` at 0x353e8, 0x35b24, 0x3982c and 0x3baf0 were not traced to it.
7. K35 has no Xbow arbitration write and no `xtdigvid_xbow_arb_reg_enable`, and K35's register-touching routines have the same
   constants as K30's (the method of README section 2; a second reader should re-run it, and read the K35 bodies of the five routines
   of section G). Both negatives come from constant and pattern search, not a full trace.
8. Resolved. The store `shadow | 0x10` in `xtdigvid_dma_abort` is in K27, K30 and K35 alike (K35 `ori a6,a6,0x10` at 0x14b50). The
   second copy inside `xtdigvid_dma` is in K27 (0x22348) and K35 (0x21de0) but not K30 (README section 2).
9. Placement: widget 13 on a Tezro inventory in the Library cache (`030-1927-003` rev B) and in two inventory records ([tezro-v12-placement](../../platforms/ip35/tezro-v12-placement.md)); widget 12 on four Onyx 350 listings of
   `030-1927-004` rev A. The `030-1928-004` rev A boards have no capture in the Library, so they are unsourced. The board is a direct
   widget with no bridge (inferred). See [placement.md](placement.md) section 1.2.
10. A DM3 whose part middle group is 1927 or 1928 loads the `_fast` HDOC image and leaves HDOC status bit 17 set (L `xhdInit`,
    `xhdCommitPathControls`).
11. The 24-byte VBOB message layout, the send path's 250-tick acknowledge and the register ids of [vbob.md](vbob.md) section 3
    (carried from the DM2 reading, spot-checked only by constants in K35).
