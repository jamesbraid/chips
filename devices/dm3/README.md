# DMediaPro DM3 (XT-DIGVID on IP35 hosts): overview, identity and how it differs from the DM2

Also known as: DM3, DMediaPro DM3, XT-DIGVID (on IP35 hosts), "DM3 board"; its parts are the XG crosstalk ASIC, the GIF FPGA and the VBOB breakout box. The DM2 is the same design on IP30 hosts ([dm2](../dm2/README.md)).

Status: **first full pass, not independently reviewed.** This unit is the specification of the DM3 digital video
board as the IRIX 6.5 software for Tezro, Onyx 350 and Origin 3000 hosts sees it. It is written so that someone who
has not seen a binary can model the board. Every fact carries a grade; every gap is listed in
[questions.md](questions.md). No DM3 hardware was available; nothing here was read from a running board.

## Common questions

- **Is the abort store (`shadow | 0x10`) in all three builds?** The abort routine's store is in all three. The second self-abort, inside `xtdigvid_dma` when it leaves with an error and no board-reported cause, is in the IP27 and IP35 builds only; the Octane2 (IP30) build lacks it. [dma.md](dma.md) section 4.
- **Which Tezro rackmount slot and XIO widget takes a DM3, and does the rackmount accept one?** Host support is established: the DM3 guide names the Tezro "deskside and rackmountable" (printed p. xiii). The slot and widget are **unknown**: the rackmount hardware guide's list of "some of the PCI boards" (checked against the Library copy, printed p. 34) names DM6, DM8 and DM10 and no XIO video board; as a partial PCI list it does not rule one out, and its riser has no XIO slot drawn. Settled by the rackmount guide's slot diagram, or a published `hinv` of a rackmount with an `XT-DIGVID` board. [placement.md](placement.md) section 2.

## Grades

| Grade | Meaning |
|---|---|
| **established** (document) | stated by a published document (title, number, revision, printed page), or by the PROM or kernel text read in full |
| **established** (binary) | read in full from a shipped IRIX binary: what that software requires or does. It does not say what the hardware does. The `registers.toml` file grades these `established`, because the repository's scale has no separate word; its `doc` strings say which kind each is |
| **inferred** | reasoned; the reasoning is given |
| **unknown** | not settled; the route that would settle it is in [questions.md](questions.md) |
| **established** (capture) | printed by a published `hinv` or PROM-console capture from a real machine, for that machine only. Used only for captures |

Reset values: no shipped software reads a reset value of any DM3 register, and none is known. A read taken after
firmware or driver initialisation is not a reset value.

## Pages

| Page | Contents |
|---|---|
| [placement.md](placement.md) | where the DM3 sits on a Tezro, an Onyx 350 and an Origin 3000: slot, widget number, bridge, identity words the PROM and kernel read, interrupt and DMA targets |
| [video-paths.md](video-paths.md) | the video input and output paths: jacks, the LVDS links to the video breakout box, timings, packings, colour conversion, genlock, UST and MSC |
| [vbob.md](vbob.md) | the control channel to the video breakout box |
| [dma.md](dma.md) | map RAM, the DMA pipes, the status ring, start, stop and abort |
| [interrupts.md](interrupts.md) | the three interrupts, the error cause word, the status-ring flags and what software does with each |
| [firmware-load.md](firmware-load.md) | the eight FPGA configurations, how they are loaded, the identity text, the board-reset sequence |
| [guest-software.md](guest-software.md) | the software chain around the board: install set, tunables, attach checks, nodes and unit numbers, library enumeration, how Discreet's video layer selects it |
| [registers.toml](registers.toml), [registers.md](registers.md) | the register map of the 16 MiB widget window; the generated C header is `generated/c/dm3.h` |
| [questions.md](questions.md) | every open item with the smallest read-only test that would settle it |

## Sources

| Tag | Source | Used for |
|---|---|---|
| G3 | SGI *DMediaPro DM3 Board User's Guide*, 007-4647-001 (August 2003), cited by printed page | hosts, IRIX release, block diagram, timings, packings, controls, genlock, restrictions |
| G2 | SGI *DMediaPro DM2/DM3 Board Owner's Guide*, 007-4317-001, cited by printed page | the same architecture described for both boards; Onyx 3000 and Origin 3000 wording |
| GV | SGI *Video Breakout Box Owner's Guide*, 007-4243-003 and *Flashing the VBOB for Use with HD GVO*, 007-4636-001 | the breakout box side |
| GT | SGI *Tezro Visual Workstation Hardware User's Guide* (tower), 007-4564-001; (rackmount), 007-4643-003 | slots; tower guide pp. 29, 38, 42 and 43 and the rackmount guide's PCI board list (p. 34) checked against the techpubs mirror PDFs; see [placement.md](placement.md) section 2 |
| GO | SGI *Onyx 350 Visualization System User's Guide*, 007-4632-001 | the riser slot for digital media boards; pages xvii, 6 and 59 checked against the PDF text |
| K35 | `usr/cpu/sysgen/IP35boot/xtdigvid.o`, sha256 `64c024a59b6b1dd7962af6d7857e83ff93ef29e498816b91c524a4d00fab1976`, of the SGI "DMediaPro DM2 and DM3 Software 1.1.3ml" set. The build used on every IP35 host | the driver that runs on the DM3 |
| K30, K27 | the same set's `IP30boot` (sha256 `952c3d9ecca0864360619236b807e38c58f5025a90e85745b956ee7a275d772b`) and `IP27boot` (sha256 `138ab5488ed6263b14582c61cf324a79929459ba62f29f92113fed36630f38ae`) objects | what is identical and what differs |
| L | the set's `usr/lib32/mlmodule/libdigvid.so`, sha256 `aacf8d4a64dcd34b523c4b2b7bc66153104b710171d42f7e65a588bcb95bc2ca`, and its debug build (sha256 `a6bcd5d2da2531c9191c5bec8e4c76bea8816d42f109ba4841b46fe6524fbc24`, which names structure members) | the user-space module that programs the board. Most accesses call the exported word routines `xhdWriteWord` (`.text` 0x40d9e0) and `xhdReadWord` (0x40dbe0): each ORs 0x800004 into the register number passed in `a1` and issues `ioctl` with request 0x68647602 (write) or 0x68647601 (read), so the `li a1` before the call gives the register. A cite `L libdigvid .text 0x... (routine)` is the production build and gives the address of the call or store that performs the access (for `xhdSendPIO`, the `ioctl` whose offset argument the preceding `lui` and `ori` build); reads are marked. Routine names not in the dynamic symbol table come from the module's debug info |
| IK | IRIX 6.5.30 `IP35boot/kernel.o` (sha256 `2e847fdcadfdb958f84acf54ac91325980a0bfcce282f89b6df70da1043b47c4`) | `get_nasid`, `get_chimera_type`, `set_sn12_type` |
| PR | the IP35 PROM image, SGI Version 6.210 (sha256 `d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318`) | how the PROM recognises the widget |
| H | published `hinv` captures: inventories of Tezro and Onyx 350 systems with `XT-DIGVID` boards and their hardware-graph paths, and Octane2 inventories for comparison. Each row's source is in [placement.md](placement.md) section 1.2 | identity, part numbers, widget numbers |
| S | the sibling pages in this repository: the DM2 pages in `devices/dm2`, the platform pages in `platforms/ip35`, `platforms/ip53` and `platforms/bricks` | the register-level reading of the same driver, and the host topology |

Where the objects are, by RE-root role (no host paths):

| Tag | Location |
|---|---|
| K35, K30, K27 | kudzu RE root, the `dmediapro-dm2-1.1.3ml` set: `usr/cpu/sysgen/IP35boot/xtdigvid.o`, `IP30boot/xtdigvid.o`, `IP27boot/xtdigvid.o` |
| L | kudzu RE root, the same set: `usr/lib32/mlmodule/libdigvid.so` and its debug build |
| IK | kudzu RE root, the IRIX 6.5.30 tree: `usr/cpu/sysgen/IP35boot/kernel.o`. The 6.5.22 copy has another hash and is not used |
| PR | chips RE root, `firmware/ip35prom.img` (the sha256 above) |
| G3, G2, GO, GV, GT | Library techpubs index. The Onyx 350 guide is in the Library cache; the Tezro guide is not reachable (see [placement.md](placement.md) section 2) |
| H | Library cache: the irixnet forum thread 3009 and a hinv article (paths in [placement.md](placement.md) section 1.2) |
| S | this repository |

The Ghidra decompiler was run over K35 and K30 for navigation only. No function body was graded from decompiled
text. `xtdigvid_ioctl`, `xtdigvid_dma` and the unnamed interrupt service routine do not decompile; they were read
as disassembly.

### Source exposure

No IRIX source was read for this unit. The DM2 pages of this repository were read (they are this repository's own
readings of the same shipped binaries), and the kona repository's XG page was opened for its first screen only.
No vendor-source reader contributed text.

## 1. What the DM3 is

| Fact | Value | Grade |
|---|---|---|
| Product | SGI DMediaPro DM3: an uncompressed high-definition and standard-definition video input and output board on an XIO slot; two LVDS cables go to a video breakout box (VBOB), which carries all the SDI, analogue and genlock connectors. The board has no video connector of its own | established (G3 pp. 2, 6) |
| Hosts | Onyx 350 dual-head graphics systems and Tezro visual workstations, deskside and rackmount; IRIX 6.5.21 or later, installed by an SGI service engineer | the Onyx 350 and Tezro hosts: established as what G3 p. xiii states. The earlier guide pairs "DM2 and DM3" with "Octane2 V10 and V12 workstations and SGI Onyx 3000/Origin 3000 systems respectively" (G2 p. xiii), which names Onyx 3000/Origin 3000 as the DM3's hosts. The two guides disagree and nothing held says which is wrong (or whether both hold, the earlier guide predating the Onyx 350), so the DM3's Origin 3000 hosting is **unknown**; a photograph or inventory of a DM3 in an Origin 3000 or Onyx 3000 would settle it. See [placement.md](placement.md) |
| One board architecture | G2 p. 6 describes "The DMediaPro Board (DM2 and DM3)" as one design: an SGI "XG" ASIC on the Crosstalk side, a "GIF" FPGA with the DMA engines and the local bus controller, packer, unpacker, input and output colour-converter, video input formatter (VIF), high-definition output controller (HDOC) and control-link (CLINK) FPGAs. G3 p. 6 and Figure 1-2 draw the same blocks | established |
| One software set | the inst set "DMediaPro DM2/DM3 ML Execution Environment, 1.1.3ml" carries one kernel driver in three platform builds (IP27, IP30, IP35) and one user-space module for both boards. Nothing in the driver or the module is named DM2 or DM3; both say `xtdigvid` and `XT-DIGVID` | established (K27, K30, K35, L) |
| Widget identity the driver binds to | part `0xc102`, manufacturer `682` (`0x2aa`): `xwidget_driver_register(0xc102, 682, "xtdigvid_", 0)` in `xtdigvid_reg`, the same two immediates in all three builds (K35 text 0xb8 to 0xc0) | established. The widget identification register itself is not read by the driver; no capture prints it, so the value the DM3 returns there is **unknown**, though a board that did not return part `0xc102` would not attach |
| Inventory entry | class 12, type 14 (`INV_VIDEO`, `INV_VIDEO_XTDIGVID`), from the shipped `ioconfig` line `12 14 -1 -1 xtdigvid 0 0x6d687767`. `hinv` prints `XT-DIGVID Multi-standard Digital Video: controller 0, unit 0, version 0x0` | established (config file text); established (the line appears in Tezro and Onyx 350 captures) |
| Board assemblies on IP35 hosts | `030-1927-003` rev B (the Library's Tezro listing; the inventory store holds two Tezro records with this assembly, one IP53 and one IP59 four-processor node, [tezro-v12-placement](../../platforms/ip35/tezro-v12-placement.md)); `030-1927-004` rev A (an Onyx 350 expansion module); `030-1928-004` rev A (two Onyx 350 modules, `001c24` and `001c30`, from an unsourced report; a count of three has also been given; unknown, see [placement](placement.md)). For comparison the Octane2 captures print `030-1653-002` revs G and H and `030-1653-003` rev C | `030-1927` assemblies observed; `030-1928-004` unknown (no capture held). Which of 1927 and 1928 is "the DM3" and what separates them is **unknown**; no document gives either number |
| Board name text | the driver requires the board's one-wire identity text to contain `Name:XT-DIGVID`, or the reader's own text `page A data not available` (a reading workaround the driver names) | established (K35 `xtdigvid_init_board`) |

## 2. How the DM3 differs from the DM2 as the software sees it

The shipped IP35 driver (K35) runs on every IP35 host: Origin 3000, Origin 300 and 350, Onyx 350 and Tezro. It was
compared function by function with the Octane2 build (K30). Method: each function's instruction stream was
normalised (branch targets made relative, relocation names kept), and where the streams differ the set of immediate
and displacement constants outside string and structure addresses was compared. Functions whose sets are identical
touch the hardware identically. Result, all **established**:

| Function | K35 against K30 | Hardware consequence |
|---|---|---|
| `xtdigvid_init_xg`, `xtdigvid_init_gif`, `xtdigvid_init_ust`, `xtdigvid_write_mapram`, `xtdigvid_invalidate_mapram`, `xtdigvid_verify_gif_loaded`, `xtdigvid_configure_raster`, both video interrupt handlers, the error handler | same hardware constants and the same register offsets and widths. Only structure offsets and string addresses move | the register contract of [registers.toml](registers.toml) is the one both builds expect |
| `xtdigvid_init_board` (attach) | **adds** a test of the XG configuration word at window `0x64`: bits 2:0 must read 1, else the message `xg not an xtalk video device` and the attach fails (K35 0x998 to 0x9e0). K30 reads the word and prints it only. **Removes** the Xbow arbitration write (the two stores at the Xbow addresses `0x...11c` and `0x...124` and the tunable `xtdigvid_xbow_arb_reg_enable`). K27 carries the same message as K35 and, in addition, a Hub workaround (tunable `xtdigvid_hub_io_crb_enable`, an interrupt-acknowledge workaround message) that K35 lacks; all three builds range-check `xtdigvid_hub_io_crb_cnt` at registration (K35 0x154 to 0x1fc), and only K27 reads it again (K27 0x5824) | a DM3 must return 1 in `0x64` bits 2:0; there is no crossbar arbitration programming on IP35 (found by constant and pattern search, not a full trace) |
| `xtdigvid_ioctl` board-reset case | calls `get_chimera_type(get_nasid())` and, when the result is non-zero, **skips** `xwidget_reset` and `xtdigvid_init_xg` (K35 0xd56c to 0xd5ac, 0xec54 to 0xedd4). Zero for any node whose L1 brick-type character is not one of five (below), which is **inferred** to include the Origin 3000 compute node; non-zero for the SN12 family, which is the Tezro, Origin 350, Onyx 350 and Onyx 4 nodes | on Tezro and Onyx 350 the reset leaves the XG control word, interrupt vectors and error enable as attach left them |
| UST handling | for chimera types other than 0 and 3 the interrupt service uses a host clock sample (`update_ust`, `get_ust_nano`) where the other types use the board counter: taken on entry for the first ring entry of a pass, after two type tests, and again before each later entry is copied (K35 0x34f28 to 0x34fdc, 0x367c8 to 0x36810). At the field interrupt the sample is stored to `2736(s7)` (0x355e4, 0x3bc88), where types 0 and 3 store the extended counter (0x38ed8 to 0x38f28). The completion routine copies `2736` or its previous value `2744`, chosen or combined by mode, into `2704` (0x31bdc), and `xtdigvid_post_event` reports `2704` unchanged (0x10d70 to 0x10d78); for types 0 and 3 it first adds the board offset and applies `ust_to_nano` (0x11cb4, 0x12a64). The field-interrupt event passes `2736` the same two ways (0x35a70 to 0x35b28, 0x3baf0). The trace strings `Use sw_ust_at_intr` and `Use sw_ust_at_status_dma` name the two sites. **K35 and K27 do not multiply the board counter by 12 where K30 does** (K30 0x316e0 and 0x3559c). An instruction-level search of all three objects for the shift-subtract-shift form of a multiply by 12 (`dsll 2`, `dsubu`, `dsll 2`) finds it exactly twice in K30 and nowhere in K27 or K35; the three builds have equal counts of general multiplies (41) and of loads of the constant 12 (16), and K35 at 0x31684 and 0x3baf0 passes the counter on unscaled. A scale applied by another route (a table, or a call) was not ruled out by a full trace, so the absence is established | on a type-3 host (Tezro) the board's counter is expected to run at the host UST rate, not at one twelfth of it; on Onyx 350 and Origin 350 the board's counter is not used for UST. See [video-paths.md](video-paths.md) section 8 |
| `xtdigvid_dma` | the "video abort" block stores `shadow \| 0x10` to the pipe's DMA control register. The store is in all three builds: K27 at 0x150b8, K30 at 0x14bcc, K35 at 0x14b50, each inside `xtdigvid_dma_abort` with the same `lw`, `ori`, `sw`, `sync` sequence. K35 (0x21de0) and K27 (0x22348) also store it inside `xtdigvid_dma` on the exit path; **the Octane2 build K30 has no such second store**, so it is the one that lacks the self-abort when `xtdigvid_dma` leaves with an error. Established by reading all three objects | unchanged hardware contract; the abort bit is written |

The values of `get_chimera_type`: the kernel fills a per-node byte table with `set_sn12_type` (IK 0x13d0 to
0x14f8), called from a brick initialisation routine (IK 0x32ca0) and by `get_chimera_type` for a node not yet filled (IK 0x1518 to 0x1554). A node whose local-block word (`0x34000000` in the node's address space, masked `0xf000`) is `0x8000`, `0x4000`
or `0xc000` gets no type stored. Otherwise the L1 controller's C-brick type character decides: `'7'` gives 1, `'8'` 2, `'9'` 3,
`'0'` 4, `'Q'` 5. For any other character the function makes no store, so the byte keeps its initial value. That value is zero: both functions reach the table through a pointer slot in the small-data section whose relocation names the zero-initialised `.bss` (IK `.srdata` offset 0x28, a 64-bit relocation to `.bss`+0; the validity byte is at +128 plus the node number), and nothing else in the two functions writes it (**inferred** from the relocation; the table's allocation was not traced to a loader). `get_chimera_type` is at 0x14fc. The L1 page [brick-type-reply](../l1/brick-type-reply.md) maps the board-record text `IP35` to type byte `0x43` (`'C'`), which is none of the five, so an Origin 3000 compute node is **inferred** to read type 0; no capture of the character an Origin 3000 C-brick returns is held, and one read of the L1 brick-type reply on such a node would settle it. The PROM page
[prom-kona-widget-discovery](../../software/firmware/ip35/prom-kona-widget-discovery.md) maps the same characters to
products: `'8'` is the Onyx 350 graphics blade, `'9'` the Tezro; `'7'` is expected for the Origin 350. Which
character an Onyx 350 module with a DM3 reports is **unknown**; both `'7'` and `'8'` select the host-derived UST, and no
capture prints it.

NIC part number consequences are in [firmware-load.md](firmware-load.md): the library's HDOC image and one status
bit depend on the middle and last dash groups of the `Part` text; a part whose middle group is 1927 or 1928 takes the
non-1653 branches (the `_fast` HDOC images, status bit 17 left set). A DM3 model should therefore present `030-1927-003` rev B, the one sourced Tezro capture; a `030-1653-00N` part with last group below 3 would load the plain (non-`_fast`) HD images, which a DM3 does not (established).

## 3. The register window in one table

The driver maps 16 MiB of the widget (`xtalk_piomap_alloc(widget, 0, 0, 0x1000000)`, K35 `xtdigvid_init_board`).
Every register is a 32-bit word; each window store is followed by `sync`. Full map: [registers.md](registers.md).

| Offset | Block | Page |
|---|---|---|
| `0x04` to `0x3c` | standard Crosstalk widget words: identification (`0x04`), status (`0x0c`), control (`0x24`), request timeout (`0x2c`), interrupt destination (`0x34`, `0x3c`) | [interrupts.md](interrupts.md) |
| `0x5c` to `0x9c` | XG: interrupt vectors, configuration word, error cause, water mark, map-RAM error address, one-wire identity port | [interrupts.md](interrupts.md), [firmware-load.md](firmware-load.md) |
| `0x100000` | map RAM, one word per 16 KiB page of the board's own DMA address space | [dma.md](dma.md) |
| `0x120000` | GIF FPGA programming and status | [firmware-load.md](firmware-load.md) |
| `0x800000` to `0x803fff` | GIF register file: 64-bit slots at an 8-byte stride, software reaches the low word at slot base plus 4. Core file and DMA pipes, packer and unpacker (`0x800800`, `0x801000`), VIF (`0x801800`), HDOC (`0x802000`), input and output colour converters (`0x802800`, `0x803000`), CLINK (`0x803800`) | [dma.md](dma.md), [video-paths.md](video-paths.md), [vbob.md](vbob.md) |
| `0x880004` | data port for the seven FPGAs behind the GIF | [firmware-load.md](firmware-load.md) |

## 4. What software needs, minimally

To get a stock IRIX 6.5.21 or later guest to attach the driver, enumerate the board and open a path, an
implementation has to supply (all **established** unless marked):

1. A Crosstalk widget with part `0xc102`, manufacturer 682, a 16 MiB window, the widget words above, a cause word at
   `0x6c` that reads 0, a map RAM that accepts word stores, and `0x64` bits 2:0 equal to 1.
2. A one-wire identity reader at window offset `0x9c` (bit protocol in [registers.md](registers.md): pulse at bit 10, sample at bit 2, done at bit 1, data at bit 0) returning text containing `Name:XT-DIGVID` and a `Part:`
   field of the form `030-NNNN-00N`.
3. The GIF configuration port, per-FPGA select, port and ready bits that make every poll of
   [firmware-load.md](firmware-load.md) succeed, and the GIF identification `0x474946` at `0x800084`.
4. Three interrupts wired to the widget's destination: the XG error interrupt and one video interrupt per pipe.
5. The status ring in host memory and the CLINK message words, so a transfer start can complete.
6. A VBOB endpoint that answers the control channel, with a locked reference for the standard in use.

Pixel processing, the FPGA behaviour beyond the handshakes, and the colour-converter arithmetic are not needed to
attach, enumerate or open the board, and no shipped code reads pictures back; the video data path is
**unknown** at the level of hardware behaviour and is described in [video-paths.md](video-paths.md) only as far as
software constrains it.

## 5. Coverage summary

| Area | State |
|---|---|
| Assemblies and hinv text | established for the `030-1927` assemblies from captures; `030-1928-004` unknown ([placement.md](placement.md)) |
| Widget part `0xc102` and manufacturer 682 | established: the immediates the driver registers against; the identification register's own readback and its revision are unknown ([questions.md](questions.md) A3) |
| Placement on Tezro tower | established widget 13 on the interface board's second XIO port; established that a second XIO slot exists and the DM3 goes there |
| Placement on Onyx 350 | established widget 12 behind the module's PIC; the riser slot is established by the guide |
| Placement on Origin 3000 | **unknown**: no capture, no manual names a brick or slot; one candidate (X-brick) is inferred |
| Register offsets, widths, access order | established for every register the shipped software touches. [registers.toml](registers.toml) holds 95 registers (90 graded established, 5 inferred), 165 fields (139 established, 22 inferred, 4 unknown), 101 constants (94 established, 7 inferred) and 7 word layouts. A grade there says how the offset, width or formula was read, not that the hardware role is known: the roles of most HDOC, VIF, packer, unpacker and colour-converter control bits are unknown |
| Reset values | unknown, all registers |
| Hardware behaviour of the video path, FPGA internals, colour-converter maths | unknown |
| VBOB protocol | host side established; the box's own firmware is not shipped, so replies it generates are unknown |
| DM3 against DM2 in silicon | the shipped software cannot tell them apart beyond the NIC part number; whether the hardware differs is unknown |

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md#registers) and [the register window in one table](#3-the-register-window-in-one-table) |
| reset values | [Grades](#grades): no shipped software reads a reset value and none is known; [reset sequences](firmware-load.md#6-reset-sequences) list what software writes after a reset |
| bring-up sequence | [probe and attach](guest-software.md#2-probe-and-attach), [when the library loads what](firmware-load.md#4-when-the-library-loads-what) and [what software needs, minimally](#4-what-software-needs-minimally) |
| interrupts | [interrupts](interrupts.md#2-sources-and-the-registers-that-route-them) and [the status-ring flag word](interrupts.md#5-the-status-ring-flag-word) |
| DMA and descriptor formats | [map RAM](dma.md#2-map-ram), [the DMA control word](dma.md#31-the-dma-control-word) and [the status ring](dma.md#5-the-status-ring) |
| byte order | [map RAM](dma.md#2-map-ram) (entries are written as big-endian words; whether the board reads them so is unknown) and [pixel packings](video-paths.md#5-pixel-packings-and-how-one-is-chosen) |
| error behaviour | [errors and abort](dma.md#7-errors-and-abort), [the error interrupt](interrupts.md#3-the-error-interrupt) and [the error cause bits](interrupts.md#4-the-error-cause-bits) |
| timing and ordering | [start, run and stop of one stream](dma.md#4-start-run-and-stop-of-one-stream-xtdigvid_dma-one-call-per-transfer), [completion and stamps](dma.md#6-completion-and-the-stamps-it-carries) and [UST and MSC](video-paths.md#8-ust-and-msc) |
| revision differences | [differences from the Octane2 build](dma.md#8-differences-from-the-octane2-build) and [how the DM3 differs from the DM2](#2-how-the-dm3-differs-from-the-dm2-as-the-software-sees-it) |
| software expectations | [guest software](guest-software.md#1-the-software-set) and [how Discreet's video layer finds it](guest-software.md#5-how-discreets-video-layer-finds-it) |
| pixel formats and arithmetic | [pixel packings](video-paths.md#5-pixel-packings-and-how-one-is-chosen) and [colour spaces, converters and lookup tables](video-paths.md#6-colour-spaces-converters-and-lookup-tables) |
| algorithms | [timings](video-paths.md#4-timings), [genlock and sync loss](video-paths.md#7-genlock-signal-detection-and-sync-loss) and [geometry rules](video-paths.md#10-geometry-rules) |
| errata and driver workarounds | [common questions](#common-questions) and [errors and abort](dma.md#7-errors-and-abort) |
| board wiring | [placement](placement.md#summary), [the LVDS links and the breakout box](video-paths.md#3-the-lvds-links-and-the-breakout-box) and [the VBOB channel](vbob.md#1-the-channel) |

Checklist: complete

## Cold read

Last read at cb5c97047cc0 on 2026-12-24: 7 gaps fixed, 18 hardware-only, 12 model approximations listed below.

- Register reset values are zero, apart from the identification, configuration and one-wire words.
- Widget identification reads revision 0, part `0xc102`, manufacturer 682; status bit 5 reads clear.
- Configuration word `0x64` reads `0x09` (size code 1, map RAM type 0).
- Map RAM is 32768 entries, valid on bit 29 set and bit 28 clear; after a map error `0x94` reads the failing entry's byte offset in the map RAM.
- Offset `0x98` is unimplemented and reads zero, so the PROM's done-bit poll there would never end (inferred from the model and the PROM image, not run; [firmware-load](firmware-load.md#7-the-identity-text)).
- The identity part is a DS2505 behind the Bridge's one-wire layout; the part fitted is unknown.
- Interrupts and the board's DMA target the widget in `0x34` bits 19:16.
- The DM3 timestamp counter ticks every 80 ns, and the GIF identification version reads 1.
- FPGA loads finish on a clock or byte count, with READY reading set throughout a load and no bitstream parsed.
- An Origin 3000 takes the board at any of X-brick widgets 8, 9, 12 or 13, presented as `030-1927-003` rev B.
- The breakout box is a virtual endpoint; no video processing is done and only 32-bit accesses are accepted.
- The Origin 3000 L1 reports brick type `C` (kernel node type 0), from the board-record text; no capture shows it.
