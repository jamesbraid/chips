# Scoping datasheet: OCTANE Digital Video option (Galileo 1.5 board on the XIO module; IRIX driver `srv`, VL module `mgv`)

Also known as: Octane Digital Video, Galileo, Galileo 1.5, VGI1, VideoOctane (the Discreet video layer's name for it). `GALILEO15` is its name in the diagnostics; the kernel driver is `srv` and the Video Library module is `mgv`.

Status: **scoping draft, not independently reviewed.** It records what the shipped IRIX 6.5 software for the
Octane (IP30) Digital Video option reveals about its hardware and what a "board present, enumerates, opens" model
needs. It is not a register manual. Labels follow [AGENTS.md](../../AGENTS.md): **E** = established, **I** = inferred, **U** = unknown ("observed" marks a capture from a real machine; a trace or count from a model run is software behaviour only). "Approximation" is not used on this page: no stand-in value is chosen here. A software-expectation fact is **E** here when the whole routine or table was read from a shipped binary,
and **I** when it is a reading from call lists or names.
Nothing here depends on a physical board. No IRIX source or restricted held document was read.

The question it answers: can IRIX's driver and the Digital Video layer (VL, `videod`) be made to accept a modelled
board, enough that Flame, Flint and Smoke on an Octane see a video device, open it and start? Short answer in
section 7.

## Common questions, answered

| Question | Answer |
|---|---|
| What do the setup-word bits other than 4:0, 23:16 and 44:32 mean (bit 47 included)? | Bit 47 is dynamic-round mode (0 repeat, 1 free; capture only, playback carries it and ignores it), bit 46 round type (0 simple, 1 dynamic), bit 5 output blank colour space (0 yuva, 1 rgba), bit 14 input round, bit 15 output expand, bit 6 field dominance (inferred), bit 45 packed-24-bit variant (inferred), bit 13 marks the second channel of a paired set-up (19.1), bit 7 is set when bit 6 is clear (the two-valued dominance control, inferred), bits 10, 11, 48 and 49 are set by the format code with unknown meaning, and bits 8, 9, 12, 16 to 22 outside the `mgv` byte and 50 to 63 have no writer in `srv.a` or the 6.5.30 n32 `mgv.so` and are read only by the board (unknown; 20.4). The observed playback word does carry bit 12. The channel-setup field names the standalone VGI1 diagnostic uses (gio format, video-out blank, trigger select and polarity, input round, output expand, round type, free-round, burst length, input and output trace, field mask and mask length, direction, field-inverse polarity, video source) agree with this list, but the diagnostic gives no bit positions. Table in section 20.4 |
| Does VL event 11 fire, given the event mask clears bits 11 to 13? | Yes. Events are numbered from 2 and the mask is an include mask: mask bit n selects reason n + 2. Smoke's mask `0xffffc7ff` clears reasons 13, 14 and 15 (the three vertical-retrace events) and keeps reason 11, `VLTransferComplete`, which `mgv` posts once per finished buffer. Section 20.5 |
| Where must the next capture request's first vertical land relative to the previous end-of-DMA? | On the very next field after the previous request's last vertical is allowed, but never together with the previous end-of-DMA: end-of-DMA must arrive as its own interrupt (status read) first, otherwise the driver sees a vertical while a request is in flight and aborts it. Sequence for a frame request: `0x21` at field n, `0x01` at n+1, end-of-DMA before n+2, next `0x21` at n+2. Section 22.1 |
| Does the driver queue two capture requests ahead? | Yes, at most two in flight: the one running and the next one, whose address and descriptor registers are written when the board reports the descriptor boundary (status bit 1). The end-of-DMA handler never programs the next request. Section 22.2 |
| What does Smoke count as a dropped frame? | Time, not a counter step: more than 1.1 frame periods (1,100,000 / frame rate microseconds) with no VL event, a sequence-lost, sync-lost or transfer-failed event, or (with a tape deck) a position that stays off. A missed field-counter step or a late transfer-complete alone does not count unless it makes the gap exceed that. Section 22.3 |
| What does a capture with a deck wait for that Live video does not? | The deck's STANDBY status (status Data-1 bit 7) staying set during play; nothing from the board. [Timecode-timed capture](#23-timecode-timed-capture-with-a-deck-what-smoke-waits-for) |

## Sources

| Tag | Source | Used for |
|---|---|---|
| B1 | IRIX 6.5.30 overlay product `impactvideo` (`impactvideo_6530m`, `.sw` sha256 `9bc8113b…`): `usr/cpu/sysgen/IP30boot/srv.a` (sha256 `829bae1f…4d6f59fe`, 28 members, ELF64 big-endian relocatable with symbols), `var/sysgen/master.d/srv`, `var/sysgen/mtune/srv`, `usr/lib32/dmedia/video/mgv.so` (sha256 `f1edf556…c1f656c2`, n32) and the 32-bit `usr/lib/dmedia/video/mgv.so` | kernel driver, tunables, VL module |
| B2 | Original 6.5 Octane Digital Video image (`octane_iv_6.5`, tar sha256 `59d5458e…`): the same product, an earlier build. `IP30boot/srv.a` sha256 `181d4a0b…50c32037`; also `IP22boot/mgv.a` and `IP28boot/mgv.a`, `master.d/{mgv,srv}`, `system/{mgv,srv}.sm` | release differences, the Indigo2 sibling driver, sysgen wiring |
| B3 | IRIX 6.5.30 overlay product `impactdm`: `usr/lib32/dmedia/video/impact.so` (sha256 `c1ade768…4c1bbff1`) | the other VL module that opens `/dev/mgv` |
| B4 | IRIX 6.5.22 kernel objects for IP30 (`giobr.o`, `gioio.o`, `gfx.o`, `mgras.a`, `mgvstubs.a`) and the 6.5.30 `usr/etc/videod`, `usr/lib32/dmedia/arch/{directvl,videodvl}/libvl.so.1`, `usr/include/dmedia/vl.h` | the GIO bridge the driver attaches through, the HQ4 side, the stub, the daemon and client library |
| M1 | SGI *OCTANE Digital Video and OCTANE Compression Installation Guide*, 007-3466-001 | board names, slots, flex cables, expected `hinv` text |
| M2 | SGI *OCTANE Digital Video Programmer's Guide*, 007-3513-001 (shipped as the `OctDigVid_PG` book in `impactvideo.books`) | VL nodes, formats, header names |
| H1 | Public Usenet posts, by message-id: `aud1v6$slq$1@news.lucky.net` (an Octane with the option: `videod -verbose` and `hinv -m -c video` output), `a43mev$8cn@netaxs.com` (board identifies itself as GALILEO15, part 030-0931-003 rev C), `WXvo9.1574$%25S.104377537@newssvr14.news.prodigy.com` (`/dev/mgv` missing), `35EADABF.ACB68815@cs.unc.edu` (the `MAKEDEV` stanzas), `32B054B6.2847@shoreline-studios.com` (what "mgv" stands for in SGI's own vocabulary), `6seppt$1t9q5@fido.engr.sgi.com` (Onyx2 video is DIVO) | product names, hinv captures, device node wiring |
| D1 | Discreet Smoke 5.0, Flame 7.6 (`7.6OCT`) and Flint 8.3.4 for IRIX 6.5 IP30, read from installed guest disks (product binary `smoke_IRIX_6.5_ip30`, `flame_IRIX_6.5_ip30`, `flint_IRIX_6.5_ip30`; the shipped `init.cfg`). Licence and key files not read | the DL video layer (section 9) |
| G1 | The IMPACT graphics workspace (jamesb/gr4): `devices/mgras/registers.md`, `board-identity.md`, `readings/mgras.a-mgras_mco.o.md` | the HQ4 window as the graphics driver sees it (8.3) |
| T1 | Model-run traces of Smoke 5.0 on IRIX 6.5.13f against the QEMU Galileo model, 2026-11-18 to 20: `vgi1-dma/`, `csc-trace/`, `bgr24-and-stall/` and the DCB trace summary, kept in the Origami evidence store under `evidence/octane-digital-video-20261118/` (README and SHA256SUMS there), **not in this repository**. They record what the guest wrote to a model, so they show software behaviour; they are never evidence of what the board does. Every hardware fact on this page rests on code (E, I) or the cited documents, and each trace-derived value is named in the text | what the guest writes at set-up and per request; request rate in the model |
| C1 | This repository: [bridge](../bridge/README.md), [crosstalk](../crosstalk/README.md), [dm2](../dm2/README.md) | Bridge identification and mode bit, widget conventions, sibling video board |

Disassembly is `mips64-linux-gnuabi64-objdump` and `nm` over the extracted objects through the retools
container. Ghidra was not run. Every fact graded E below was read from disassembly of the whole routine or from the
object's own data and string tables; routine names are the symbols the objects carry. No decompiled text, firmware
bytes or listings are in this page.

## 1. Identity

| Fact | Value | Grade |
|---|---|---|
| Marketing name | "OCTANE Digital Video" option (the guide's title and the `impactvideo` product description, "IMPACT Video Execution Environment"); the Usenet question about the board's other name asks whether it is the "D9-OCT-DIGVID" option and is unanswered in the corpus | E (guide, product), U (the order code D9-OCT-DIGVID) |
| Board name in `hinv -m` | `GALILEO15 Board: part 030-0931-003 rev C` (two public posts, same board). The project's archive of public `hinv -mv` listings (2026-12-17) adds three Octane listings: `030-0931-003` rev C with `Digital Video: unit 1, revision 4.2`, and `030-0931-004` rev C (two boards) with `revision 5.2`, all with `TMI: revision 2, CSC: revision 1`. The graphics board beside it prints `GM20 Board: part 030-0957-003 rev H` in the first post and `MOT20` at port 12 in the three archive listings | established (captures; five boards) |
| Location in `hinv -mv` | `/hw/node/xtalk/11` in all three archive listings, with the graphics board (`MOT20`, `Graphics board: EMXI`) at `/hw/node/xtalk/12`. The board's own widget is therefore Crossbow port 11. An older IDE-miniroot listing prints `GIO Bus: GALILEO15 (11)` | established |
| Chip family name | The driver's sysgen files and strings call it "Galileo 1.5" (`srv: ... video driver (Galileo 1.5)`). The ASICs on the board that the driver addresses are named by the driver as VGI1 (DMA engine), CC1, CSC, AB (alpha blender) and TMI (texture/video map interface) | E (names), U (which are SGI ASICs, FPGAs or third-party parts) |
| Attach | A board in **slot B** of the Octane **XIO module** (the four-slot tray; graphics in slot A, or A and D), tied to the graphics board in slot A by **flex cables**, with a daughterboard on the video board. Software reaches it two ways: **registers** through the graphics board (HQ4, the ImpactSR family; see 2.3) and **DMA and interrupts** through a **Bridge widget in GIO mode** (that this Bridge is the board's own widget, Crossbow port 11, is inferred from the location row below) | E (guide for slots and cables; driver for the two paths) |
| Widget behind the GIO path | `giobr_init` registers for crosstalk part `0xc002`, manufacturer 54: the same identification as the PCI Bridge. `giobr_attach` accepts it only when widget status bit 5 is **clear** (GIO mode); the PCI attach path refuses a Bridge part whose bit 5 is clear, so the two drivers split one part number by mode ([bridge](../bridge/README.md)). That this Bridge sits on the XIO module beside slot B, rather than on the graphics board, is I | E |
| Kernel driver | sysgen module **`srv`**, prefix `srv_`, flags `soc`, objects in `usr/cpu/sysgen/IP30boot/srv.a`, shipped by the `impactvideo.sw.eoe` subsystem, **not** in the IRIX base. Its `master.d` and `mtune` names: `gal15itimeout`, `srv_ignore_2vgi1`, `srv_ignore_vgi1_warning`, `srv_reset_delay`, `srv_check_for_missing_interrupt`, `csc_reset_delay`, `i2c_reset_delay`, `srv_poolsize` (default 50 MiB), `srv_number_of_pools` (default 2) | E |
| Driver for the Indigo2 sibling | `mgv` (`IP22boot/mgv.a`, `IP28boot/mgv.a`, prefix `mgv_`), a GIO-bus driver with fixed vectors at `0x1f400000` and `0x1f600000`. It is the same video board generation on a different host | E |
| **Is the base-kernel `mgvstubs` this board's driver?** | **No.** `mgvstubs.a` (all of IP22, IP27, IP30, IP32, IP35 in 6.5.22) holds one function, `srvVidTextureXfer`, a stub for the hook the HQ4 graphics driver (`mgras.a`, `MgrasVidTextureXfer*`) calls when the video option is not installed; its master file declares only the module `oxu`. `mgv` is the product-family name; the driver on Octane is `srv`. A `USE: ... mgvstubs` line in `irix.sm` is how a kernel without the option satisfies that symbol | E |
| `/dev` node | `MAKEDEV` on IP30 links `/dev/mgv` to `/hw/srv` when that node exists (quoted in two public posts). `srv_attach` creates the hwgraph character device `srv` (prefix `srv_`) and adds it to the hwgraph root | E |
| `hinv` inventory entry | `_srv_init` calls `add_to_inventory` with class 12, type 11, controller 0, unit = the board count, state = board revision byte in bits 7:0, TMI revision in 11:8, CSC revision in 15:12. That matches the printed `Digital Video: unit 1, revision 4.2, TMI: revision 2, CSC: revision 1` | E (call arguments), I (class 12 type 11 as the hinv type name; the symbol names are not in the object) |
| IRIX releases | Present from the original 6.5 image through 6.5.30 (B1, B2 differ only in build). Not in the 6.5.22 base kernel set | E |
| User software | `impactvideo` (VL module `mgv.so`, demos, the Programmer's Guide), `impactdm` (the shared `impact.so` VL module, which also opens `/dev/mgv`), base `videod` and `libvl`, header `vl_mgv.h` (linked as `vl/dev_mgv.h`) and `vl_impact.h` per the guide | E |

## 2. What the driver touches

### 2.1 Probe and attach order

All of this is `srv_main.o`, read in full (`_gameraProbeVideo`, `_srvProbeVideo`, `_srv_init`, `_srv_init_intrs`,
`srv_attach`, `srv_reg`, `srv_ioctl`).

| Step | What happens | Grade |
|---|---|---|
| Registration | `srv_reg` calls `gioio_driver_register` twice with keys `0x11000000` and `0x11110000`, flags 0, prefix `srv_`. The keys look like four packed 8-bit GIO product ids (below): product `0x11` in slot 0, and in slots 0 and 1 for the two-VGI1 case | E (literals), I (the packing) |
| GIO bridge attach | `giobr_attach` (6.5.22 `giobr.o`, read in full) maps 16 MiB of the widget, refuses a Bridge with status bit 5 set, adds a `nic` vertex (the one-wire part that gives the `GALILEO15 Board` part number), then probes **four GIO slots** by reading a 32-bit word at slot offset + 4 with `badaddr_val` and masking to 7 bits. Slot offsets in the widget window are `0x200000`, `0x600000`, `0x700000`, `0x800000` with sizes `0x400000`, `0x200000`, `0x100000`, `0x400000`. The four ids are packed into one word, slot 0 in bits 31:24 down to slot 3 in bits 7:0, and `gioio_device_register` / `gioio_device_attach` match that word against the driver keys. If no slot answers, it logs and stops | E |
| Product id | `_srv_init` stores the value 17 (`0x11`) as the board's product id and the probe below expects the same value | E |
| Presence probe | `_srvProbeVideo` calls `_gameraProbeVideo`, which for each of two graphics-board records (`MgrasBoards`) writes `0x4210` to graphics register base + `0x61000`, then reads one byte at base + `0x70008` and requires `0x11`. On a match it records the graphics base and the HQ4 revision (a byte of the graphics record). Without a match the driver prints `No SpeedRacer Pro Video (srv)` and fails | E |
| PIO windows | `srv_attach` calls `giobr_bridge_config`, then `gioio_piotrans_addr(conn, 0, 0, 0, 0x400000)`: **4 MiB** at GIO slot 0, which is the VGI1 register file. When `srv_ignore_2vgi1` is 0 it also maps **2 MiB** at slot 1 (second VGI1). The default is 1 (ignore) | E |
| Per-board record | A 9,504-byte record is allocated; board name `mgv` is copied in at +8; locks, sync variables and small tables (sizes 39, 129, 38, 20, 6, 172, 15, 15, 15 bytes) are set up | E |
| Registers, one-time init | `srv_init_regs`: `_srv_reset` (below), then `_srv_init_edh`, `_srv_input_standard_detection`, `_srv_init_xpoint`, `_srv_init_videoin`, `_srv_init_videoout`, `_srv_init_genlock`, `_srv_init_CC`, `_srv_init_AB`, `_srv_init_CSC`, `_srv_init_TMI`, `_srv_init_cc1_io`, `_srv_setup_srv_bd`, `_srv_init_CC1Int`, `srv_gio_dma_init` (with mode 6), `_srv_init_i2c` | E (order), U (the values) |
| Hang-off | `ksync_attach` registers the board with the kitchen-sync (framelock) layer; `idbg` commands `srv`, `srvintrlog`, `srvlog`, `srvpcc`, `srvpdrb`, `srvvgi1`, `srvvgi1d` | E |
| Low memory | After init, if installed memory is above 1.5 GiB (`0x18000` pages, 16 KiB), the driver reserves `srv_number_of_pools * srv_poolsize` bytes of low memory with `srv_grab_lomem`; failure prints `Can't load srv driver:not enough low memory` and returns 12. The board's DMA reaches only low memory | E |

`_srv_reset`: set DCB control (below); write 1 to Galileo direct register 3, delay 300, **read** direct register 2 (the plain board revision byte, stored);
read the TMI revision (indirect register 147, stored at record +48); read the CSC revision (CSC direct register 3, plus 1,
stored at +64). Only the board revision byte gates anything: a low nibble below 4 clears the I2C workaround flag
(`srv_iic_war`). The TMI and CSC values are stored and never tested here, and nothing in the routine fails or bails; with the
`showconfig` tunable set it prints a line about the revision. Then Galileo indirect register 38 is written 0, delayed 300,
then written `0x80`. Read in full; E. What registers 2, 3 and 38 are is **U**.

### 2.2 The two register paths

**Path A: the DCB window on the graphics board (E for addresses and widths, I for what each block is).** The driver
holds the graphics board's register base (`HQ4 base`, from `MgrasBoards`) and reaches the video chips through the
HQ4 **display control bus** window:

| HQ4 offset | What the driver does | Grade |
|---|---|---|
| `0x61000` | probe stores `0x4210` here before reading the id | E |
| `0x61010` | cleared to 0 when the HQ4 revision is 1 | E |
| `0x61050`, `0x61060`, `0x61068`, `0x61070` | `_srv_init_dcbctrl` stores `0x208a`, `0x1004`, `0x4210`, `1` (32-bit stores). These are the display-bus control words of devices 10, 12, 13 and 14 (Octane and Origin layout, `0x61000 + 8n`; see the DCB control stores row in 8.3) | E (stores and layout), I (device numbers by slot) |
| `0x70008` (byte) | board id, must read `0x11` | E |
| `0x72800` | block **AB** (alpha blender) | E (base), I (name from `srv_ab*` routines) |
| `0x73000` | block **CC** (CC1: crosspoint, input and output control) | E, I |
| `0x73400` | block **GAL** (the Galileo control block; also holds the TMI indirect pair) | E, I |
| `0x73800` | block **CSC** (colour-space converter) | E, I |

Inside each block the access rule is the same, read from `srv_ccdir`, `srv_cscdir`, `srv_abdir`, `srv_galdir` and their
indirect twins: a **direct** register *n* is the **byte** at `block + (n & 7) * 0x80 + 8` (so n=0..7 at stride `0x80`,
bounds checked: 8 for CC, CSC and GAL, 7 for AB). An **indirect** register is reached through a pair of direct registers, and the pair differs by block
(checked against `srv_galind`, `srv_cscind`, `srv_ccind`, `srv_abind` and `srv_tmiind_hwread`): **GAL and CSC**: index
written to direct register 0 (`block + 0x08`), data at direct register 1 (`block + 0x88`); **CC**: index to direct register 1
(`+0x88`), data at direct register 2 (`+0x108`); **TMI** (inside the GAL block): index to GAL direct register 6 (`+0x308`), data at
direct register 7 (`+0x388`); **AB**: a 16-bit address, high byte written to direct register 4 (`+0x208`) and low byte to
direct register 3 (`+0x188`) by `MgrasWriteBfifo` (a graphics-driver write routine, not a plain store), then the data at
direct register 1 (`+0x88`) for the kind-1 file (registers 0 to 38) or direct register 2 (`+0x108`) for the kind-2 file (0 to 3).
So in the GAL and CSC blocks direct registers 0 and 1 are the indirect pair, and GAL direct register 2 is a plain register (the board
revision read) and direct register 3 a plain control register. Indirect ranges from the bounds checks: GAL 0 to 39 and 240 to 255, CC 0 to 80, CSC 0 to 5, AB 0 to 38, TMI
0 to 149. All accesses are 8 bits wide and serialised with a spin lock per block. E for the rule, ranges and widths. The
meaning of any single register is U except where the driver's own names give it (see the ioctl names in 2.6).

**Path B: the GIO window through the Bridge (E for existence, size and slot, U for the map).** The VGI1 register file is
a 4 MiB window in GIO slot 0 (second one 2 MiB in slot 1). The driver's own debug tables name the global registers
`gioid`, `sysmode`, `chipid` and the per-channel registers `setup`, `intenab`, `hparam`, `vparam`, `trig`, `status`,
`stride`, `debug`, `dataaddr`, `descaddr`; two channels per chip ("VGI1 Channel 1/2 registers"). `srv_dma_getreg` and `srv_dma_setreg` read and write a software shadow of the registers,
so the `srv_vgi1_*_regs` tables are ioctl register numbers, not window offsets. The offsets come from the hardware stores in
`srv_dma_setup`, `srv_dma_req`, `srv_dma_h_params` and `srv_gio_dma_init`, decoded in sections 11 and 14: GIO_ID at `+0x00`,
SYSMODE at `+0x10`, CHIP_ID at `+0x20`, channel registers at `+0x1000` and `+0x2000`. E for the offsets, I for what each field means.

### 2.3 Why the graphics board matters

The presence probe and every Galileo register access go through the HQ4 window, so the video option cannot attach
unless the ImpactSR (MGRAS) graphics driver has attached and filled `MgrasBoards`. The kernel's HQ4 driver also calls
back into the video driver for texture transfer (`MgrasVidTextureXfer*` calls `srvVidTextureXfer`) and the video
driver calls `MgrasGetVertLineCnt`, `MgrasWriteBfifo` and `MgrasVidTextureXfer*` in the other direction. E (symbols
and calls). A model of the board therefore needs a **graphics board model that provides the DCB window and the HQ4
revision byte**, or a shim at that boundary. The graphics repositories own that board; this page records only the
boundary the video driver uses. Whether the flex cables are the DCB itself or a separate sideband is **U**.

### 2.4 Interrupts

`_srv_init_intrs` allocates GIO interrupt lines 4, 6 and 7 on the board's connection (and line 5 for the second VGI1)
and connects two handlers: `srv_dma_interrupt` on line 4 (VGI1 DMA and, from inside it, the TMI interrupt
`srv_tmi_interrupt`) and `srv_cc1_interrupt` on line 6 (CC1: field and frame events, trigger, auto-wipe). Line 7 is
allocated and not connected there. `giobr_intr_alloc` / `giobr_setgioint` program the Bridge's GIO interrupt routing.
E for the allocations and handler names. The line 4 handler's status register and bits are decoded in section 14.3
(`srv_llvgi1_interrupt.o` and `srv_llvgi1_interface.o`, read in full) and the CC1 handler's reads in 18.2; U for which signal on
the board raises each line. The driver also arms a periodic timeout every `gal15itimeout` ticks (default 25; the tunable's own
comment calls it the number of ticks between timer calls) that checks for a missed interrupt and force-resets the chip
(`srv_force_reset`); `srv_check_for_missing_interrupt` defaults to 1. With the IRIX clock at 100 ticks a second (I; the tick
rate was not read from the IP30 kernel) the period is 250 ms. E for the timer and its default.

### 2.5 DMA

VGI1 is a scatter-gather DMA engine on the GIO side. E for the following, read from the debug printers and the
interface routines: a **descriptor** is a list of 64-bit entries printed with a page frame number and a GIO address
(`%2d: %12llx (PFN:%x GIOaddr:%x)`), with a "more entries" link to a further descriptor page; a **request block (DRB)**
carries `dma_start`, `dma_end`, `status`, type, `msc`, two `ust` and `seq` pairs, two `ident` and `offset` pairs and a
count; a **channel** carries `setup`, `status`, `int_enab`, `trig`, `h_param`, `v_param`, `stride`, `data_adr` and
`desc_adr`. Buffers come from the digital-media streaming layer (`dms_*`) and are pinned (`userdma`, `kvtophys`),
the GIO-side address comes from `gioio_dmatrans_addr`, and cache handling uses `cache_operation` plus the
`srv_coherency_war` and `_heart_invalidate_war` switches. The register offsets and the channel words are decoded in sections 14.1 and 19.3 and the [register map](srv-register-map.md); 19.3 gives the descriptor entry the driver writes (a page address and a last-entry marker in bits 35:32), and what the board does with each field is **U**. The burst-length controls (`SRV_VGI1_READ_BURSTLEN`, `SRV_VGI1_WRITE_BURSTLEN` in `mgv.so`) remain **U**.

### 2.6 FPGA and microcode loading

No firmware load path was found. `srv.a` has no `*flash*`, `*ucode*` or `*download*` routine (the Indigo2 `mgv.a` was
not read for one either), and `impactvideo` ships no `usr/dmedia/ucode` tree in the file list. The only one-time
programming is the register init above and the two-wire (I2C) sequences for the EDH and ML parts
(`i2c_start`, `i2c_send`, `i2c_rcv`, `srv_I2C_edh_seq`, `srv_I2C_ml_seq`, `srv_edh_*`), both E. Treat the board as
**fixed-function with a register-programmed configuration** until a pass proves otherwise (I). Compare
[DM2](../dm2/README.md), which loads FPGAs.

### 2.7 The user interface

`srv_open` and `srv_close` take no board number (one device node for all boards). `srv_poll` supports `poll` for
board events. `srv_ioctl` (read in full) dispatches by command word:

| Command | Meaning | Grade |
|---|---|---|
| `0x76640001` (`VID_GETNUM_BOARDS`, name from `mgv.so` messages) | return the board count (`srv_nboards`) as the ioctl's return value | E |
| `0x76640002` (`VID_GETBOARDINFO`) | argument block `{int index; u32 buffer; u32 length}` (12 bytes for an n32 caller, widened to 24 in the kernel); `copyout` of `min(length, 64)` bytes from per-board record +8 to the buffer; the ioctl's return value is the byte count | E |
| `0x76640004` (`VID_ATTACH_BOARD`) | not a case of `srv_ioctl`; it falls to `srvPrivate`, which logs `srv_Private: Invalid ioctl` at note level and **returns 0**. Every command the driver does not know therefore succeeds | E |
| `0x7664000a` | initialise the board: `srvInitialize` calls `srv_reset(board, 0)`, which writes CC indirect register 38 and re-runs `srv_init_regs` (the register sequence of 2.1) | E |
| `0x6d67....` ("mg", 71 distinct sites in `mgv.so`) | the board's private commands: get and set config, window, mux select, CC1, CLUT load and read, digital in and out control, TMI control, key and effect read and write, auto-wipe, genlock and ksync control, EDH, trigger setup and wait, `PutFrame`, MSC and UST read, event queue and poll select, register read and write (`MGV_GETREG`, `MGV_SETREG`), VGI1 setup, DMA and unsetup, diagnostics | E (names; the numbers are in 8.1 and 10.3), U (structures) |
| `0x6b73....` ("ks") | kitchen-sync (framelock) controls | E |

## 3. What the Digital Video layer needs

What follows is the **minimum for the video list to include the board and for a client to open it**, from `videod`,
`libvl` and `mgv.so`. Binary evidence is E; it was read as imports, exports, strings and the one probe routine, not as
whole-function traces.

| Step | What the software does | Needs from the model | Grade |
|---|---|---|---|
| 1 | `videod` scans `/usr/lib32/dmedia/video/*.so`; for each it loads the DSO (`Loading DSO (%s)`) and calls its device-dependent bind function (`mgvBind` in `mgv.so`). A bind that finds no hardware prints `no device found` and the module is dropped; `videod` exits `no devices found` only if every module is dropped. A transcript of a real Octane shows `impact.so` binding one board while `mgv.so` found none | the DSO, the base `videod` and `libvl` are all that is needed on the guest | E (strings, public post) |
| 2 | `mgv.so`'s device init (`mgvDeviceInfo` callback) calls `RM_Open`, which opens `/dev/mgv` and runs the exact sequence in section 8.2; any failure drops the module. The 2002 post reports exactly this symptom for a machine with the option but the node absent | the `srv` hwgraph node and section 8.2 | E |
| 3 | `mgv.so` also opens `/dev/graphics` (and `/dev/opengl`) and asks it for board info, to find which graphics board hosts the video (strings `IMPACTSR`, `IMPACTPC`, `_mgvManagedBy`) | an ImpactSR graphics device that answers | E (strings), I (purpose) |
| 4 | `impact.so` (from `impactdm`) `impactBind` opens `/dev/mgv`; on failure it prints `impactBind: can't open %s: %s`, opens `/dev/null` instead and **still adds the device**. So `impact` lists with or without the video board | none | E |
| 5 | VL clients call `vlOpenVideo` (connects to `videod`), `vlGetDeviceList`, `vlGetDevice`, `vlGetNode`, `vlCreatePath`, `vlSetupPaths`, then `vlBeginTransfer` and buffers (`vlCreateBuffer`, `vlRegisterBuffer`, `vlGetNextValid`, `vlPutFree`). `libvl` exports all of these (`directvl` and `videodvl` variants). The device-independent calls need nothing from the hardware | the daemon running; enumeration and open succeed once step 2 does | E (exports) |
| 6 | "Products start" needs only steps 1 to 5. Running video needs the DMA, interrupt and register behaviour in section 2, plus a signal source model | defer | I |

The Discreet DL layer is read in section 9.

## 4. Holdings

| Item | Where it lives | Status |
|---|---|---|
| `impactvideo` and `impactdm` 6.5.30 overlays | the IRIX 6.5.30 Overlays (2 of 3) disc image, directory `/dist/unbundled` (`impactvideo_6530m.sw`, `impactdm_6530m.sw`); not in the chips reverse-engineering root. An extractor that walks only the disc's `/dist` misses them | held. Checked 2026-12-21: `impactvideo_6530m.sw` has the sha256 `9bc8113b…` cited in the sources table, and the files it unpacks have the cited hashes (`srv.a` `829bae1f…`, n32 `mgv.so` `f1edf556…`; `impact.so` `c1ade768…` from `impactdm`). The 32-bit `mgv.so` is `874b9531…` |
| Original Octane Digital Video 6.5 image | the 6.5 driver mirror (`octane_iv_6.5`) | held |
| Octane Compression 6.5 image | same mirror (`octane_ic_6.5`) | held, not read; the compression board is a separate option on the same module |
| IP30 kernel objects for the GIO bridge and the HQ4 driver | the 6.5.22 and 6.5.30 kernel object sets | held |
| `videod`, `libvl`, `vl.h` | the DIVO/VL extract (`vl-6.5.30m`) in the chips root | held. `vl_mgv.h` (revision 1.47) ships in the 6.5.30 `dmedia_dev` overlay, `usr/include/dmedia/vl_mgv.h`, and was read 2026-12-21: it holds the public VL control numbers and values and two look-up-table structures, none of the driver's private `0x6d67....` commands. `vl_impact.h` is named in M2 but is not shipped: not in the file lists of `impactvideo`, `impactdm` or `divo` (the `dmedia_dev` headers are `vl.h`, `vl_divo.h`, `vl_mgv.h`, `vl_mvp.h`) |
| Installation guide 007-3466-001, Programmer's Guide 007-3513-001 | the SGI printed manuals library (guide); the Programmer's Guide inside `impactvideo.books` | held |
| Discreet products with the DL video layer | Smoke 5.0, Flame 7.6 and Flint 8.3.4 are held as installed Octane guest disk images (section 9); install media for Flame 7.x, Flint 7.7.2SE and Smoke 4.0.3 are not in the software mirror by name | held as disks; Flame 7.0, Flint 7.7.2SE, Smoke 4.0.3 not read |
| A real board's register captures, VGI1 window map, firmware | none | missing, and not expected: the driver shows none |
| Owner's or service manual with block diagram of the Galileo 1.5 board | none | missing; 007-3466-001 is installation only |

## 5. Unknowns, sized, and what settles each

| Unknown | Size | Route |
|---|---|---|
| VGI1 reset values and the meaning of the setup-word and status fields | the whole DMA contract; needed only to run video. Offsets, widths and the descriptor entry layout are decoded (sections 11, 14, 19.2, 19.3); the setup-word bits are in 20.4 and the status fields in 16.1 | the reset values need a read-only capture of the board after power-on; what the chip does with each field needs a capturing board or the VGI1 chip documentation; neither is held |
| What the HQ4 DCB window is, and the HQ4 revision byte the video driver reads | answered in 8.3: the probe contract, the DCB address decode and the revision byte's effect | the chip-side meaning of each DCB block needs the HQ4 datasheet or a capture |
| Meaning of GAL direct 2 and 3, GAL indirect 38, TMI indirect 147 and the other init values | needed for a faithful reset. 2.1 gives the reset order; 10.4 gives the values written per block; the roles of the registers stay U | the init routines are small; a board capture or the Galileo documentation would give each register's role |
| Which signal on the board raises each interrupt line | needed for events. The status registers and bits the handlers read are decoded (sections 14.3, 16.1, 18.2) | a board capture or schematic; not held |
| The argument structs of the `0x6d67....` ioctls | needed for any control beyond count and info. The numbers are in 8.1 and the handler per number in 10.3; the structs are U for most commands | `vl_mgv.h` is read and does not hold them; only reading each handler's argument use in `srv.a` (held, section 4) settles it |
| What `/dev/graphics` info `mgv.so` needs | answered in 8.2 and 13 | |
| What the Discreet layer calls | answered in sections 9 and 10; Flame 7.0 and Smoke 4.0.3 are not read | read the other Discreet versions' video imports against `libvl` and `/dev/mgv` |
| Flex-cable function; DV daughterboard role; GIO slot assignment on the XIO module | background | not needed for a software model; settle only if a capture exists |
| Widget number the XIO module takes on an Octane | answered: Crossbow port 11 in three archived `hinv -mv` listings (section 1) | |

## 6. Plan

The four planned passes are done: sections 8 to 22 hold their results. What is still unknown is in section 5.

## 7. Verdict

A "present, enumerates, opens" model is **reachable from what is shipped**, and needs less than the DM2: no firmware,
three fixed ioctls (count, info, init), a character device `srv` in the hardware graph, and the probe contract against
the graphics board. The hard coupling is that the board is addressed **through the ImpactSR graphics board's DCB window
and through a GIO-mode Bridge widget on the XIO module**, so the work belongs with the graphics model and the XIO
module model rather than as a standalone widget. Real video (DMA, interrupts, the other 70-odd private commands) is mapped in sections 9 to 22 at the level of
what the driver writes and expects; what each field does on the board is unknown (section 5). This is I, not E: it rests
on the 6.5.30 and early 6.5 drivers and the VL module, not on a run.

## 8. Present, enumerates, opens: the model contract

What a QEMU model must present so that **unmodelled IRIX 6.5.30 `srv.a` and `mgv.so` attach, enumerate and open**,
and `videod` lists the board. The device node, the three ioctls and the hinv line are produced by the unmodified guest
driver; the model supplies hardware only. Graded as in the rest of this page.

### 8.1 Ioctl numbers

The `0x6d67....` commands are the driver's private interface and no shipped header names them (`vl_mgv.h` holds only the public VL controls, `vl_impact.h` is not shipped; section 4); the numbers
below are the immediates that precede an `ioctl` call in `mgv.so`, matched to the nearest exported function, so the
function column is approximate (E for the number, I for the attribution). The names `VID_GETNUM_BOARDS`,
`VID_GETBOARDINFO` and `VID_ATTACH_BOARD` are the module's own message strings (E).

| Command | Name or caller | Argument | Grade |
|---|---|---|---|
| `0x76640001` | `VID_GETNUM_BOARDS` | none; count is the return value | E |
| `0x76640002` | `VID_GETBOARDINFO` | `{int index; u32 buf; u32 len}` (n32, 12 bytes); return value is bytes copied, at most 64 | E |
| `0x76640004` | `VID_ATTACH_BOARD` | `{int index; 8 zero bytes}`; driver returns 0 as an unknown command | E |
| `0x7664000a` | initialise | none | E |
| `0x6d670021` | set-genlock-control command (`srvSetCtrl` -> `_srvGenCtl`, pair of `0x6d670022`), sent once after init | a block built by `mgvGetCtrlTriggerInfo`, about 32 bytes; return value must be 0 or more | E (number, handler), U (layout) |
| `0x6d670001`..`0x6d67003f` | the private set seen at call sites: `1 2 3 5 7 8 9 a f 10 11 14 15 17 18 1a 1b 1c 1d 1e 1f 20 21 23 24 26 27 28 29 2a 2e 2f 30 3f` | per command | E (numbers), U (structs) |

`mgv.so` call sites also use `/dev/graphics` commands 101, 102 and 103 (8.2).

### 8.2 What the open path requires

`mgvDeviceInfo` (name `mgv`) names an init callback. It calls `RM_Open`, which reaches `SUPP_Open`, `MGV_OpenFD` and
`MGV_FindResources` in `mgv.so`, read in full. Any failure returns nonzero and `videod` drops the module
(`no device found`). The sequence, with the condition each step needs:

| Step | Call | Required | Grade |
|---|---|---|---|
| 1 | `open("/dev/mgv", O_RDONLY)` | succeeds (the `srv` hwgraph node exists, 8.5) | E |
| 2 | ioctl `0x76640001` | returns above 0 | E |
| 3 | for each board *i*: ioctl `0x76640002` with length 20 | returns 20 or more; the buffer starts with a NUL-terminated name | E |
| 4 | if the name equals `mgv`: open `/dev/mgv` again, ioctl `0x76640004` | returns 0 or more | E |
| 5 | ioctl `0x7664000a` | returns 0 or more | E |
| 6 | ioctl `0x6d670021` with the trigger block | returns 0 or more | E |
| 7 | ioctl `0x76640002`, board 0, length 64 | returns 64 (the driver copies exactly 64) | E |
| 8 | read word at buffer +40 (board record +48, the TMI revision byte) | below 13 or equal to 15 marks features available; 13, 14 or above 15 prints `Warning - Video texturing not supported on old TMI hardware` and clears the texture resource | E (code), I (meaning of the printed text) |

`/dev/graphics` is opened by a separate routine of `mgv.so` that never fails the bind: `open("/dev/graphics",
O_RDWR|O_NONBLOCK)`, `fcntl` close-on-exec, ioctl 101 for the board count, ioctl 102 per board with a 204-byte buffer,
matching the name against `IMPACTPC` or `IMPACTSR`, reading a one-byte refresh code at buffer +42 (50, 60 or 72 select a
floating-point value) and a flag at +53, then ioctl 103. Failure of any step prints through `ErrorF` and returns 0 (`mgvdd:
Couldn't find gfx! Default to IMPACT on board 0`). The graphics driver is a separate model (section 2.3); it is not part
of this contract. E. `/dev/opengl` is opened by `impact.so`, not `mgv.so`.

### 8.3 The graphics-side coupling

Read in full: `_gameraProbeVideo`, `_srvProbeVideo`, `_srv_init_dcbctrl`, `_srv_reset` of `srv_main.o`/`srv_init.o`,
`giobr.o`. The IMPACT graphics workspace's pages, which record the same HQ4 window from the graphics driver's side
(`devices/mgras/registers.md`, `board-identity.md`, `readings/mgras.a-mgras_mco.o.md`), are cited where they cover it.

| Fact | Value | Grade |
|---|---|---|
| `MgrasBoards` | a table of two records of 88 bytes, filled by the graphics driver before `srv` probes. Record +0: the uncached register base of the HQ4 window (64-bit pointer); +8: a pointer to the graphics driver's per-board structure; +24: a nonzero word when the entry is valid. The structure at +8 holds, at its +200, a pointer to a block whose byte at +55 is the HQ revision (1 = rev A per the graphics workspace's `HQ_REVISION`) | E (offsets), I (meaning of +55) |
| Probe | for each valid record in order: store the 32-bit value `0x4210` at base `+0x61000`; load the byte at base `+0x70008`; the first record whose byte is `0x11` wins and its base becomes the video chip window. No match returns 0, the driver prints `No SpeedRacer Pro Video (srv)` and fails | E |
| Same byte, other reader | the graphics driver's multi-channel-option probe reads the same offset and accepts a high nibble of 4 as "option present", `0xff` as absent. A video board therefore reads `0x11`, which is not a multi-channel option, and a missing board reads `0xff`. The graphics workspace calls this the option ID byte at DCB device 0 | E (both probes), I (that one byte serves both) |
| DCB address layout | the graphics workspace decodes a DCB address as device in bits 14:10, register select in bits 9:7, data width in bits 4:3 (1 is one byte), the low bit pattern `...8` being a one-byte access. Decoding this driver's windows with that rule: `0x70008` is device 0 select 0, the AB block `0x72800` is device 10, CC `0x73000` is device 12, GAL `0x73400` is device 13, CSC `0x73800` is device 14, each with one-byte accesses at select *n* (the `(n & 7) * 0x80 + 8` rule of 2.2) | I (the graphics workspace grades the layout inferred) |
| HQ4 revision byte effect | when the byte is 1 the driver writes 0 to base `+0x61010`; any other value leaves it | E |
| DCB control stores | `_srv_init_dcbctrl` stores `1`, `0x4210`, `0x208a`, `0x1004` at base `+0x61070`, `+0x61068`, `+0x61050`, `+0x61060`. On Octane and Origin, device n's display-bus control word is the 32-bit word at `0x61000 + 8n` (gr4 `devices/mgras/registers.toml` at 5bc995f, `DCBCTRL_OCTANE_BASE`, from the IRIX 6.5.22 and 6.5.30 IP27 and IP30 kernels; `software/kernel/default-video-bringup.md` at 4f4380f). So these four stores are the control words of devices 10, 12, 13 and 14, which the DCB address decode above gives as AB, CC, GAL and CSC. | E (stores; layout from gr4), I (device-to-block mapping by slot) |
| Video option bit | the graphics workspace records that bit 7 of the byte at HQ4 `+0x071708` is **clear** when a video option board is present. The video driver does not read it | I (source grades it inferred) |

### 8.4 Hardware accesses the model must serve (every one on the attach and init path)

All register facts E unless marked. A model that answers every other access with zero is, per the code read, accepted
(section 8.6); only the rows marked **required** change the outcome.

**GIO-mode Bridge widget (the XIO module's video board)**

| Access | Required behaviour | Grade |
|---|---|---|
| Widget ID word at offset 4 | part `0xc002`, manufacturer 54; revision field as any Bridge revision the kernel accepts | E |
| Widget status word at offset `0xc` | bit 5 **clear** (GIO mode) **required**: with it set `giobr_attach` returns -1 and the PCI path would take the widget instead | E |
| Window of 16 MiB | `xtalk_piotrans_addr` of 0x1000000 at offset 0 | E |
| Slot probe | 32-bit reads at window offsets `0x200004`, `0x600004`, `0x700004`, `0x800004` through `badaddr_val`: a bus error means no board in that slot. Slot 0 returns a word whose low 7 bits are `0x11` **required** (it is the low word of the 64-bit GIO_ID register at slot offset 0, section 11); slots 1 to 3 must fault or return 0 | E (offsets, mask), I (the value is the product ID: the driver's key `0x11000000` and stored board product ID 17) |
| Slot windows | slot 0 4 MiB at `0x200000` (VGI1 registers, mapped by `srv_attach`), slot 1 2 MiB at `0x600000` (second VGI1, mapped only if `srv_ignore_2vgi1` is 0), slot 2 1 MiB at `0x700000`, slot 3 4 MiB at `0x800000`. The overlap of slots 1 and 2 is the kernel's own table: the 6.5.30 IP30 `giobr.o` data holds five records of base, size and flags (`0x2000`/`0x4000`, `0x200000`/`0x400000`, `0x600000`/`0x200000`, `0x700000`/`0x100000`, `0x800000`/`0x400000`), so slot 1's 2 MiB range does run over slot 2's start (E for the table); how the hardware decodes that range is U. `srv_attach` asks the bridge for `0x400000` bytes at offset 0 of slot 0 and `0x200000` bytes at offset 0 of slot 1, and never maps slot 2 or 3, so those two sizes are what the driver uses. As the table is read, slot 1's 2 MiB (`0x600000` to `0x7fffff`) overlaps slot 2's window at `0x700000`; the driver never touches slot 2, so the overlap does not affect it. The 6.5.22 `giobr.o` read in 2.1 gives the same four slot offsets and sizes, so a misread is unlikely | E (driver requests, slot offsets), U (how the hardware decodes the overlap; a board capture or the Bridge GIO-mode documentation would settle it) |
| Bridge register file | `do_giobr_hw_init` and `do_giobr_bridge_config` read and write the usual Bridge widget registers (control, interrupt, request-buffer, ATE) and size the SSRAM by writing and reading back a 64-bit pattern at the Bridge's SSRAM window (offset `0x80000`); behave as a Bridge | E (access), U (which registers differ in GIO mode) |
| NIC | `nic_bridge_vertex_info` reads the board's one-wire part: supplies `GALILEO15 Board: part 030-0931-003 rev C` to `hinv -m` | E (call), I (the strings are from captures) |
| GIO interrupts | lines 4, 6, 7 allocated; 5 for a second VGI1. The model need not raise any of them for open | E |

**HQ4 window (graphics model)**

| Access | Required behaviour | Grade |
|---|---|---|
| base `+0x61000` 32-bit write `0x4210` | accepted | E |
| base `+0x70008` byte read | returns **`0x11` required** | E |
| base `+0x61010`, `+0x61050`, `+0x61060`, `+0x61068`, `+0x61070` 32-bit writes | accepted | E |
| GAL direct register 3 (`+0x73400 + 3*0x80 + 8 = +0x73588`) byte write `1`, then 300 delay units, then direct register 2 byte read | the read is the board revision byte stored at record +32; `0x24` is consistent with both the printed `4.2` and the driver's `& 0xf >= 4` test; by the same reading `0x25` gives the `5.2` of the `030-0931-004` boards (section 1) | E (access), I (0x24, 0x25) |
| TMI indirect register 147 (index to GAL direct 6, data at direct 7) byte read | the TMI revision byte; `2` matches the printed `TMI: revision 2`. Values 13, 14 and above 15 disable texturing in `mgv.so` (8.2 step 8) | E (access), I (value 2) |
| CSC direct register 3 byte read | the driver stores the value plus 1 as the CSC revision; read `0` for the printed `CSC: revision 1` | E (access), I (value 0) |
| GAL indirect register 38 writes (`0`, then `0x80` after a 300 delay) | accepted; made by `_srv_reset` | E |
| all other block accesses in `srv_init_regs` (`_srv_init_edh`, `_srv_input_standard_detection`, `_srv_init_xpoint`, `_srv_init_videoin`, `_srv_init_videoout`, `_srv_init_genlock`, `_srv_init_CC`, `_srv_init_AB`, `_srv_init_CSC`, `_srv_init_TMI`, `_srv_init_cc1_io`, `_srv_init_CC1Int`, `_srv_init_i2c`) | byte writes and reads in the ranges of 2.2; their return values are ignored on the attach path (they set test bits only in the diagnostic ioctl) | E for the ignored returns of `srv_init_regs` |

**Process conditions**

| Condition | Effect | Grade |
|---|---|---|
| installed memory above 1.5 GiB (`maxmem` above `0x18000` pages) | the driver reserves 2 x 50 MiB of low memory; if that fails the load fails with `Can't load srv driver:not enough low memory` | E |
| i2c engines (`i2c_*`, EDH and ML sequences) | polled with `us_delay` and the `srv_i2c_timeout` and `i2c_reset_delay` (300000) tunables. A model that never acknowledges costs delay time and returns errors that `srv_init_regs` ignores; not traced to a hang | U |

### 8.5 The node, the three ioctls and the hinv entry

| Item | Value | Grade |
|---|---|---|
| Hardware-graph node | `/hw/srv` (character device `srv`, driver prefix `srv_`), made by `srv_attach`; `/dev/mgv` is a link made by `MAKEDEV` at boot when `/hw/srv` exists | E |
| Ioctls | `VID_GETNUM_BOARDS`, `VID_GETBOARDINFO` and `VID_ATTACH_BOARD`/init as in 8.1, all served by the guest driver | E |
| `hinv` line | `Digital Video: unit 1, revision 4.2, TMI: revision 2, CSC: revision 1`, from `add_to_inventory(class 12, type 11, controller 0, unit = board count, state = rev | TMI << 8 | CSC << 12)` with the revisions above | E (call), I (the byte for 4.2) |
| `hinv -m` board line | `GALILEO15 Board: part 030-0931-003 rev C` from the widget NIC | I |

### 8.6 What may be left unmodelled for this milestone

E for each, from the code read: the second VGI1 (default ignored); every VGI1 register beyond those of sections 11.1 and 11.2 (a status read of 0 is accepted) and every descriptor; GIO interrupt sources (no handler runs without an interrupt, and the
missed-interrupt timer acts only while a transfer is active); video signal sources and sinks; the EDH and ML parts
behind I2C (until a path uses them); the OCTANE Compression board; the `0x6d67....` set beyond `0x6d670021`. **Not**
safely unmodelled: anything the Discreet layer drives after the board opens (section 9), because `vlSetupPaths` runs the
private ioctls that program the DCB blocks.

## 9. The Discreet DL video layer (established)

Read from the shipped monolithic product binaries of Smoke 5.0, Flame 7.6 (build `7.6OCT`) and Flint 8.3.4 on IRIX
6.5 for IP30 (n32, with a symbol table). All three carry the same video layer (`libimpact/Video.C`, `videoOctane.C`,
`videoIOOctane.C`, `videoImpact.C`) and the same strings. Disassembly of Smoke 5.0; Flame 7.6 and Flint 8.3.4 compared by
string sets only. Licence and key material on the disks was neither read nor copied. Grade here: **established**
(shipped-binary behaviour), written E for read in full and I for call-list readings.

**Requirements beyond VL enumeration (lead finding)**

1. **The screen nodes need the graphics path.** The output path is a `VL_SCREEN` source into a `VL_VIDEO` drain (plus a
   `VL_INTERNAL` colour-space node and an optional `VL_VIDEO` loopback); the input path is a `VL_VIDEO` source into
   `VL_MEM` and `VL_SCREEN` drains. `VL_SCREEN` nodes are the graphics board's, so the DL cannot run video on the Digital
   Video board alone. E (message strings `SetupSrcNode (VL_SCREEN) failed`, `SetupDrnNode (VL_VIDEO) failed`,
   `SetupDrnNode (VL_MEM) failed`, `SetupCscNode (VL_INTERNAL) failed`, `SetupExtNode (VL_VIDEO, loopback) failed`).
2. **Starting the product with `Video OctaneVideo` configured already opens a screen-to-video path.** `VideoInit`
   reads the configured device type; type 1 (`OCTANEVIDEO`) calls `InitVideoOctane`, which tail-calls
   `VideoOctaneVideoOutput(1, 0)`. That builds the path and runs `vlSetupPaths`, whose work in `mgv.so` is the private
   `0x6d67....` ioctl set, hence DCB block writes. "Board present, enumerates, opens" may therefore be enough for the
   listing but not for the products' first screen. E (call chain), I (that `vlSetupPaths` reaches the DCB).
3. **The X server's `XSGIvc` extension.** The DL queries its version, the video screen info, gamma maps and sets the
   screen input sync source; it prints `Failed to query video screen info from XSGIvc` and `Cannot set gamma: XSGIvc
   extension not supported by X server` when it is missing. This belongs to the graphics model and X server, not the
   board. E (strings and imports).
4. **Digital-media buffers.** Transfers use the `dmBuffer*` pool calls and `vlDMPoolRegister`, ring size from the
   environment variable `DL_VL_RING_SIZE` (`vl_ring_size` and `vl_ring_size_ui` globals). Only after a transfer starts.
   E (imports).
5. **Environment switches that change behaviour on Octane:** `DL_OCTANE_Y_OFFSET_WORKAROUND`, `DL_OCTANE_CONST_HUE`,
   `DL_MGV_FLIP_DOMINANCE`, `DL_HDCAM_OCTANE_OUTPUT_KEEP_GFX_GENLOCK`, `DL_OCTANE2_BIG_MESH_FIX`,
   `DL_OCTANE2_MESH_LAST_ADD`. Not required. E (strings).

**What it lists, opens and treats as failure**

| Step | Behaviour | Grade |
|---|---|---|
| Configuration | `init.cfg` line `Video <device>, <input>`: Smoke 5.0 ships `Video OctaneVideo, Serial1`; Flint 8.3.4 ships `Video OctaneVideo, DEFAULT, Serial1`. The device names the parser holds are `OCTANEVIDEO`, `XT-DIGVID`, `DIVO` and `NO_VIDEO`; `NO VIDEO` is the menu label | E |
| No device configured | `VideoInit` returns at once when the stored device type is unset (-1) and its second flag is clear | E |
| Connect | `Video::Video` calls `vlOpenVideo(NULL)`, then `vlGetNode(server, VL_DEVICE, 0, 0)` (`VL_DEVICE` is 3 in `vl.h`). Each failure logs `(file,function,line) error:  vlOpenVideo failed` or `vlGetNode failed` and the constructor still returns an object | E |
| No server | `SetupPath` begins by testing the connection and returns the stored error (-1) at once | E |
| Device list | `SetupPath` calls `vlGetDeviceList`, reads 48-byte `VLDevice` records (`vl.h`: device id, name, node count, node list pointer, private) and compares each name with the wanted name. The wanted name is **`impact`**: the `ImpactVideo` constructor copies it, and `OctaneVideo` inherits it | E |
| Name not found | `(...) warning:  Found no video device named "impact".  Using device named "<first>"` and the first device is used. With no device at all `vlOpenVideo` fails first and the empty-list path is the one in 10.10 | E (message and branch), E (empty list, 10.10) |
| Open path | `vlCreatePath`, `vlAddNode`, `vlSetupPaths(server, path, 1, VL_SHARE, VL_SHARE)` (the stream and control usage arguments are both 2), `vlSelectEvents`, `vlBeginTransfer`; each failure logs `<call> failed` and the caller returns | E (call order and arguments from the listing), I (argument meaning) |
| "No video list" | the string does not occur in the three binaries. The nearest paths are the `NO_VIDEO` configuration and the `Found no video device` warning above | E (absence by string search) |

**Consequence for the model.** `videod` must list the device `impact` (always bound by `impact.so`) and the Digital Video
nodes must be reachable through it; a missing or failed `mgv.so` bind leaves the DL with a list that has no
`VL_VIDEO` or `VL_MEM` serial nodes, and it logs node-setup failures while the product keeps running. How `mgv.so` hangs
its nodes under the `impact` device is traced in 10.8.

## 10. Start-up path: from the Discreet layer to the DCB registers

Companion table of every register access, bit by bit: [srv-register-map.md](srv-register-map.md). Grades as
above (E read in full, I reasoned, U unknown). Kernel objects are the 6.5.30 `impactvideo` overlay's `srv.a` and
`mgv.so`; the held Discreet guest disks carry **none of them** (10.1).

### 10.1 What the guests have today

The three installed guests (Smoke 5.0, Flame 7.6, Flint 8.3.4, all IRIX 6.5.21f on Octane) carry `videod`, `libvl`
(`dmedia/arch/videodvl`) and `libdmedia`, and in the kernel object set only `mgvstubs.a`. There is no
`/usr/lib32/dmedia/video` directory, no `impact.so`, `mgv.so` or `srv.a`, and no `/dev/mgv`. E (directory reads). So
today the video list is empty (10.10); a model needs the `impactdm` and `impactvideo` overlays installed first. Whether
the 6.5.30m overlays run on a 6.5.21f kernel is unknown (U); the original-6.5 Octane Digital Video image is the other
candidate and its `srv.a` differs in size and checksum.

### 10.2 The call chain

| Stage | What happens | Grade |
|---|---|---|
| 1. DL | `VideoInit` with device type `OCTANEVIDEO` calls `InitVideoOctane`; Smoke 5.0 and Flame 7.6 tail-call `VideoOctaneVideoOutput(1, 0)`, Flint 8.3.4 `InitVideoOctane(bool)` calls it | E |
| 2. DL | `VideoOctaneVideoOutput` builds an `OctaneVideo` (a `Video` with device name `impact`), converts the configured timing, sync, field dominance and format to VL values, sets up a `VL_SCREEN` source, a `VL_INTERNAL` colour-space node and a `VL_VIDEO` drain (`SetupSrcNode`, `SetupCscNode`, `SetupDrnNode` through the object's methods), sets controls (`vlSetControl`) and calls `vlSetupPaths(server, path, 1, VL_SHARE, VL_SHARE)`. `vlBeginTransfer` is not called here: `VideoOctaneStartOutput` and `VideoOctaneSetInput` do that later | E |
| 3. videod and `impact.so` | `vlSetupPaths` reaches the meta device `impact` (10.8), which routes to the `mgv` sub-device's `mgvSetupPath` | E (call), I (routing detail) |
| 4. `mgv.so` | `mgvSetupPath` allocates the path's resources and activates them. Each resource that changes runs its `MGV_SetParams_<resource>` through the resource manager's `RM_AddUser` (the call site is the resource record's SetParams slot). The 38 resource records, by resource type: Vin (3), Vout (3), Csc (1), Screen (6), Board (1), CC1Cbar (1), Trigger (1), VBAR (1), Tex (1), CC1 (1), Events (1), and 18 records with a no-op handler. Order inside a path follows the resource list index and the path's nodes; not traced further | E (records), I (order) |
| 5. ioctl | each `SetParams` issues the private ioctls of 10.3 on the `/dev/mgv` descriptor | E |
| 6. `srv` | the handler of each ioctl reads or writes DCB registers (10.4) | E |

### 10.3 Ioctl number to handler (every case of the driver's switch)

Read by running the driver's compare tree over each number `0x6d670001` to `0x6d670043` (E). A number not listed
reaches the default branch, which logs `srv_Private: Invalid ioctl` and returns 0. Command names in quotes are
the module's own strings; the others are the handler names.

| Number | Handler | Number | Handler |
|---|---|---|---|
| `01` | `srv_setreg` ("MGV_SETREG") | `1f` | `srvSetCtrl` -> `_srvMuxSel` |
| `02` | `srv_getreg` ("MGV_GETREG") | `20` | `srvGetMuxSel` |
| `03` | `srvSetWin` ("MGV_SETWIN") | `21` | `srvSetCtrl` -> `_srvGenCtl` |
| `04` | `srvGetWin` | `22` | `srvGetGenlockCtl` |
| `05` | `srvCC1PutFrame` | `23` | `srvSetCtrl` -> `_srvcc1Ctl` |
| `07` | `srvSetCtrl` -> `_srvClutCtl` | `24` | `srvGetcc1Ctl` ("MGV_GETCC1_CTL") |
| `08` | `srvGetClutCtl` ("MGV_GETCLUT_CTL") | `25` | `srv_force_reset` |
| `09` | `srvSetConfig` ("MGV_SET_CONFIG") | `26` | `srvSetTMICtl` |
| `0a` | `srvGetConfig` ("MGV_GET_CONFIG") | `27` | `srvGetTMICtl` ("MGV_GETTMI_CTL") |
| `0b` | `srvTriggerWait` | `28` | `srvVgi1DMA` |
| `0f` | `srvSetCtrl` -> `_srvDVinCtl` | `29`, `2a` | `srvVgi1Setup`, `srvVgi1UnSetup` |
| `10` | `srvGetDVinCtl` ("MGV_GETDIN_CTL") | `2b` | `srvTriggerSetup` |
| `11` | `srvSetCtrl` -> `srvEffectWrite` | `2c`, `2d` | `srv_vgi1_reg` (VGI1 register read and write) |
| `12` | `srvEffectRead` | `2e`, `2f`, `30` | `mgvTriggeredCtrlPost`, `Ready`, `Flush` |
| `13`, `14` | `srvSetPollSel`, `srvGetPollSel` | `32` to `3c` | diagnostics (`srvDiag*`, EDH) |
| `15` | `srvSetCtrl` -> `srvKeyerWrite` | `3d`, `3e` | `srvGetKsyncCtl`, `srvSetKsyncCtl` |
| `16` | `srvKeyerRead` | `3f` | `srvQueueEvent` |
| `17` | `srvSetCtrl` -> `srvYUVColor` | `1c`, `1d` | `srvGetAutowipe`, `srvSetAutowipe` |
| `18` | `srvSetCtrl` -> `srvLoadClut` | `1e` | `srvGetMSCandUST` |
| `19` | `srvReadClut` | `1b` | `srvGetDVoutCtl` ("MGV_GETDOUT_CTL") |
| `1a` | `srvSetCtrl` -> `_srvDVoutCtl` | | |

`srvSetCtrl` commands dispatch through a 29-entry jump table in `srvDoCtrlChange` (indexed by number minus `0x6d670007`; every other entry is the default). They copy in a 112-byte structure (72 bytes of control data, then a 40-byte trigger block), then either apply it at once through
`srvDoCtrlChange` or enqueue it as a triggered control that a CC1 or VGI1 interrupt applies at a named field
(`mgvMSCTriggeredCtrlWakeup`, `mgvGPITriggeredCtrlWakeup`, `mgvInLineTriggeredCtrlWakeup`). The choice is made in `srvSetCtrl` and is
immediate unless the trigger block's first word (offset 72) is 1 and either the block carries a non-zero trigger value (offset 76)
or earlier controls are already queued; the CLUT-load command (`0x18`) and any command that `mgvIsDblBuffered` accepts are always immediate.
The block comes from a process-wide default in `mgv.so` that `mgvSetCtrlTriggerInfo` fills and `mgvGetCtrlTriggerInfo` hands out, and is
all zero until something sets it. The first screen-to-video set-up (10.2) only calls `vlSetControl` and `vlSetupPaths`, so its
controls apply at once. E for the decision, I that nothing sets a trigger on that path. The model should still deliver the CC1
interrupt (10.7), because later triggered controls wait for it.

### 10.4 Register writes in order, per block

The full decoded sequences are in [srv-register-map.md](srv-register-map.md): the bit-id accessor with its 389-entry
table, the attach-time sequence (steps 0 to 15, with every default table value), and the program-order accesses of each
control handler above. Summary of what is established:

| Block | Attach-time writes | Start-up-time writes (handlers) |
|---|---|---|
| HQ4 DCB control (`+0x61000..0x61070`) | `1`, `0x4210`, `0x208a`, `0x1004`, and 0 at `+0x61010` for revision 1 | none |
| GAL direct (`+0x73400`) | 3 = 1, then 2 read | none outside reset |
| GAL indirect | crosspoint 240..255, DV in reg 2, DV out regs 8..13, genlock regs 14..16, 20, 21, 26, 39, cc1-io regs 5..7, 0 (detected input standard), 38 (reset), I2C regs 36 and 37 (only when the I2C workaround flag is set, 10.5) | DV in regs 2 to 4 (`_srvDVinCtl`), DV out regs 8 to 13, mux/genlock regs 33 to 35, 17 to 24 (timer) |
| CC direct (`+0x73000`) | 0, 3, 4 | 0 bit 0 (frame control), 4 |
| CC indirect | the default table (38 = `0xa0`; the 71 pairs are listed in [the register map](srv-register-map.md) step 8, established), 38 final `0xa2`, 40, 41 | 0, 1, 3, 9, 16, 32, 36, 38 (`_srvconfig`), 54 to 56 (CC1Cbar and window), others per `srvcc1Ctl` |
| AB direct and indirect (`+0x72800`) | direct 6 written `10`, `21`, `42`, `83` in turn; direct 5 from the board record; kind-2 indirect 0 = 4; kind-1 table 0..7, 16..23, 32..38 | AB 5, 6, 21, 22, 37, 38 around window enable and `_srvconfig` |
| CSC (`+0x73800`) | direct 2 = 1, delay 20, direct 2 = 0 | indirect 0 and 1 bits (`_srvClutCtl`) |
| TMI (via GAL 6/7) | GAL direct 3, 5, 6, 7 writes, 17 defaults at 0x80..0x95 and 18 at 0x60..0x71 (16-bit, through `MgrasWriteBfifo`), four 500 microsecond delays | none unless a texture node is used |
| EDH, ML (I2C, GAL 36 and 37) | part select and a sequence | none seen |

Values written at start-up come from the VL controls the DL layer set (timing, sync source, format, precision) through
`mgv.so`'s resource parameters: they are parameters, not constants, so a per-product value list was not produced. What
the three products differ in is below.

### 10.5 Read-backs, polls and waits that change the outcome

| Where | What is read | Exit or check | Effect on a RAM model | Grade |
|---|---|---|---|---|
| Probe | byte at `+0x70008` | must be `0x11` | required value | E |
| `_srv_reset` | GAL direct 2, TMI 147, CSC direct 3 | stored only; revision nibble below 4 clears the I2C workaround flag | any value, but the byte decides whether the slow I2C path below runs. The archived real boards print revisions 4.2 and 5.2; if the print is high nibble then low nibble the byte is `0x42` or `0x52`, whose low nibble 2 is below 4, so real boards skip that path (I: the print order is not read; route: read the inventory print in `_srv_init`) | E |
| Init tables (`_gal_reg_check`) | read-back of each table entry | skipped on the attach path (diagnostic ioctl `0x6d670036` only) | none | E |
| `i2c_poll` (every I2C byte: EDH and ML parts) | GAL indirect 37 bit 7 | loop `us_delay(10)` until bit 7 clears or `srv_i2c_timeout` (1000) polls, then it writes `0xc3` to register 37 and returns -1 | **RAM fails**: `_srv_init_i2c` leaves register 37 = `0xc1` (bit 7 set), so each poll waits 10 ms and errors. `_srv_init_i2c` itself runs only while the I2C workaround flag is set, and `_srv_reset` clears the flag when the board revision byte's low nibble is below 4; a revision byte of `0x24` leaves it set. The result is ignored on the attach path, so it still attaches, slowly | E |
| `srv_itimer` (every `gal15itimeout` = 25 ticks, armed at attach) | GAL indirect 17 bit 0 and, if set, 17 & `0x50` until clear; 3, 4, 14, 15, 22 to 24; CC indirect 38 bit 7 | a RAM model reads 0 and idles. If bit 0 of 17 reads set and `0x50` never clears, the timer spins | return 0 for GAL 17 bits 0, 4 and 6 | E (flow), I (meanings) |
| `srv_field_wait` (window enable, `srvCC1PutFrame`) | CC indirect 38 bits 7 and 5 | if either is set: sleep on `srv_fieldwait_sv` for that many CC1 field interrupts; if both clear: spin `delay(1)` that many times | **interrupt required** (10.7); CC indirect 38 is `0xa2` after attach, so the wait is interrupt-driven | E |
| `_srv_enab_win`, `_srv_enableBC` | AB 37, 38, 22, 21, 6 bits and CC 54, 55 fields | each read is followed by a write that clears then restores the same bit around a field wait; no compare of the value | RAM satisfies | E |
| `_srvWaitForTMIXferStart`, `_srvWaitForVertLineCnt` | TMI and graphics line counter | texture transfers only | not on the path | E |
| `_srvWaitForFifo` (`srvCC1PutFrame`) | CC FIFO count | framebuffer put-frame only | not on the path | E |

### 10.6 Are plain write-through RAM arrays enough?

For the CC, AB, CSC, TMI and GAL blocks: **yes for storage and read-modify-write, no for four registers**, so a model
should be RAM plus these overrides (I for the overrides' exact bit meanings, E for the code that needs them):

1. GAL indirect 37 bit 7 (I2C busy) must read 0 so `i2c_poll` returns at once; otherwise start-up works but spends
   about 10 ms per I2C byte.
2. GAL indirect 17 bit 0 and bits 4 and 6 (`0x50`) must read 0 unless a field event is pending, so `srv_itimer` idles.
3. CC1 field interrupts (GIO line 6) must be delivered at the field rate once CC indirect 38 bits 5 or 7 are set, or
   every `srv_field_wait` blocks in `sv_wait_sig`.
4. The probe byte `0x11` at `+0x70008` and the three revision reads of `_srv_reset` (10.5).

No read-back compare of a written value was found on the attach path or in the handlers of 10.4. Not examined: the
handlers `srvEffectWrite`, `srvKeyerWrite`, `srvYUVColor` and `srvLoadClut` (`0x11`, `0x15`, `0x17`, `0x18`; their
register paths use the same accessor), `srv_edh.o`, and the VGI1 paths. U.

### 10.7 Interrupts and DMA the path waits for

CC1 field interrupts on GIO line 6 (`srv_cc1_interrupt` wakes `srv_fieldwait_sv`): needed by `_srv_enableBC` and
`_srv_enab_win` (reached from the `0x6d670003` window command, which `MGV_SetParams_CC1Cbar` sends for its window
parameters) and by triggered controls. No VGI1 DMA or line 4 interrupt is waited for by a screen-to-video path: the DMA
engine is used by the `VL_MEM` nodes, which this first path does not use. A model that never raises line 6 hangs
`vlSetupPaths` inside `videod` on the first window enable. E for the wait, I that the first path reaches it.

### 10.8 How `mgv.so` hangs its nodes under the device `impact`

`impact.so` is a **meta device**; `mgv.so` is one of its sub-devices. E from the code:

- `videod` loads `impact.so` and calls `impactBind`, which opens `/dev/mgv` (falling back to `/dev/null`) and calls
  `AddDevice`, which runs `__meta__AddDevice`.
- `__meta__AddDevice` opens the sub-device's file (`/dev/mgv`, with the message `__meta__AddDevice: can't open /dev/mgv:
  <error>` on failure), loads the sub-device DSO through `__meta__loadDSO`, runs the sub-device's init and its
  cross-device init, and on any failure prints `deviceInit fails` or `XDevInit fails` and skips that sub-device.
- `__meta__loadDSO` builds `/usr/lib32/dmedia/video%s/%s.so` (the `_VL_ROOT` variable prefixes `video`), `dlopen`s it,
  `dlsym`s `<name>DeviceInfo` and `<name>XDevInfo`, refuses a DSO whose version differs from `videod`'s
  (`is not the same version as videod`) or whose cross-device protocol is not version 4 (`have different cross-device
  protocols`).
- `mgv.so` exports `mgvDeviceInfo` (name `mgv`; its init callback runs `RM_Open`, 8.2) and `mgvXDevInfo` (protocol 4, six
  callbacks). `impact.so` runs `metaXDevInit` and `metaBuildFlowGraph` to merge the sub-device's nodes into the meta
  device's node list (`__meta__MergeDevice`), so a client sees one device `impact` with the `mgv` nodes inside. The
  `mgv` side calls back into the meta device for source queries (`metaQuerySource`, `metaFindDevPathNode`,
  `metaIsMetaNodeOnMetaPath`, `metaTrapSetupPaths`, `metaTrapSetConnection`, event notifiers).
- `videod` also loads `mgv.so` on its own (the transcript in section 3 shows both DSOs loading), through
  `mgvDeviceInfo`. The stand-alone load adds no second device: for every DSO `videod` looks up `<name>Bind` (the daemon's string `%sBind`) and calls it, and a zero return prints `no device found.` and hands the DSO's handle back (`videod` 0x1001c9f4 to 0x1001ca64; E, with the release call inferred to be `dlclose`). `mgvBind` is `return 0` in both the n32 build (0x41c7a0) and the 32-bit build (0x41af4c), so `mgv` shows up only as a sub-device of `impact`, which matches the real-Octane transcript in section 3. E. The n32 `mgv.so` also lists `impact.so` as a needed library.

Consequence: with the `mgv` sub-device missing or failing, `impact` still lists but without the `VL_VIDEO` serial
nodes and the video-side `VL_MEM` nodes, so the DL's `SetupDrnNode (VL_VIDEO)` fails.

### 10.9 Flame 7.6 and Flint 8.3.4 against Smoke 5.0

Disassembled and compared function by function (call names, immediates, string references), addresses ignored:

- **Flame 7.6 against Smoke 5.0: identical** in `InitVideoOctane`, `VideoOctaneVideoOutput`, `VideoOctaneVideoInput`,
  `VideoOctaneStartOutput`, `VideoOctaneSetInput`, `VideoOctaneSetOutput`, `SetupSrcNode`, `SetupDrnNode`,
  `SetupExtNode`, `BeginTransfer` and the `Video` constructor. The only difference is a string constant in `SetupPath`.
  E.
- **Flint 8.3.4 differs in four ways, none in the VL skeleton:** `InitVideoOctane` takes a flag and calls
  `VideoOctaneVideoOutput` itself; timing comes from `VideoGetCurrentTiming` with `convertDLVideoTimingToVlTiming`
  (Smoke and Flame use `GetVideoStandard` with `convertDLVideoStandardToVlTiming`), which carries the HD timings;
  `VideoOctaneSetInput` also calls `VideoOctaneSetOutputDigitalFilterState` and `VideoOctaneVideoOutput(1)`;
  `SetupPath` takes a second argument. The device name, node kinds, `vlSetupPaths` arguments and the error strings are the
  same. E.
- **Same driver-side demands**: because the VL calls are the same, the `mgv.so` resources and ioctls of 10.2 to 10.4
  apply to all three. A different timing value changes register values, not the set of registers. I.

### 10.10 An empty VL device list

- `videod` with no usable DSO exits: the string `no devices found` and the public transcript `Fatal server error: no
  devices found` (a 1996 post). E (string), I (exit).
- In the DL layer: `vlOpenVideo(NULL)` returns no server, `Video::Video` logs `vlOpenVideo failed`, then `vlGetNode failed`,
  and returns an object anyway; `SetupPath` returns -1 at once. `VideoOctaneVideoOutput` then logs its node-setup
  failures and the product keeps running with no video. E (code), I (that the products start; the earlier guest runs
  with `Video OctaneVideo` configured and no board agree).
- With `videod` running and a list that has devices but none called `impact`, the DL warns and uses the first device.

### 10.11 What is still unknown

- The actual register values for each product's configuration (they are VL parameters); the `srvEffectWrite`, `srvKeyerWrite`,
  `srvYUVColor` and `srvLoadClut` handlers; the register values of any `srvSetCtrl` case that a trigger delays (the first path applies at once, 10.3).
- The meaning of GAL indirect 17, 22 to 24 and CC indirect 54 to 56 beyond the roles their routine names give.
- Behaviour of 6.5.30m overlays on a 6.5.21f kernel (10.1).
- Settle by: a trace of an unmodified run once a model answers the 10.6 overrides; reading `srv_edh.o` and the remaining
  `srvSetCtrl` cases in `srv.a` (held, section 4). `vl_mgv.h` does not hold parameter structures for the private commands.

## 11. VGI1 presence (`srv_gio_dma_init`)

From `srv_llvgi1_interface.o` of the 6.5.30 `srv.a`, read in full. `srv_attach` ends with `srv_gio_dma_init(board, 6)`
(through `srv_init_regs`); the board record's +152 holds the mapped slot-0 window ("giobase", 4 MiB, section 2.1) and +160 the
optional second window.

### 11.1 The identification register

| Fact | Value | Grade |
|---|---|---|
| Register | GIO_ID, a **64-bit** register at slot-0 window offset `0x00`, read with one 8-byte load (`ld`) | E |
| Test | `(value & 0x7f) == 0x11` (17), nothing else compared | E |
| Byte order | the guest is big-endian: the doubleword's bits 6:0 are in the **byte at offset 7**, and bits 31:0 are the 32-bit word at offset 4. A model returns bytes `00 00 00 00 00 00 RR 11` at offsets 0 to 7 (`RR` below). The giobr slot probe's 32-bit read at slot offset `+4` is the same register, so a model that already answers that read at `+4` but returns 0 for an 8-byte read at `+0` has implemented only the low word | E |
| Other bits | bits 15:8 are stored as the VGI1 revision (board record +44) and printed as `mgv_gio_dma_init: VGI1 rev 0x...`; the whole value is kept at +56 and printed as `GIO_ID` when the `showconfig` tunable is set. No other bit is tested; use `RR` = 0 or a plausible revision | E |
| Width | 8 bytes; a 4-byte-only device answers the `+4` word but fails this read | E |
| Failure | `srv_gio_dma_init: No VGI1 present` at warning level, the board record's VGI1 state pointer is cleared and the routine returns 2. The caller ignores the result, so the driver still attaches and `hinv` still prints | E |

### 11.2 Everything else the presence path does

In order, after the ID test, in `srv_gio_dma_init`:

| Step | Access | Required | Grade |
|---|---|---|---|
| 1 | read 8 bytes at `+0x20` (CHIP_ID) | none: stored at state +8; with `showconfig` printed as revision (bits 31:28), part (bits 27:12), manufacturer (bits 11:1). Return any value | E |
| 2 | **write** 8 bytes at `+0x10` (SYSMODE) | accept; the value is `((page-size code & 3) << 8) | 1`. The routine sets the kernel page size constant to 16 KiB and the code to 1, so the value is **`0x101`** | E |
| 3 | **write** 8 bytes of 0 at `+0x1000` (channel 1 register 0, the "setup" register; the routine reads the word at +40 of the board's VGI1 state record and writes at `(((word & 1) + 1) << 9) << 3`; `srv_gio_dma_init` itself zeroes that word when it builds the record (0x128 in `srv_llvgi1_interface.o`), so 0 selects channel 1. E. The word's name and any other writer of it were not searched for, U) | accept | E |
| 3a | the initial abort of each channel (14.2): write `0x10` to intenab, `2` then `0` to trig, read status, clear bit 4 and write it back. An ordered model-run GIO trace (`impact-bit-rerun/gio-trace-impact-bit.txt` in the folder of row T1; software behaviour) shows only the two intenab writes at attach, before the SYSMODE write; the trigger and status accesses first appear at the first EditDesk entry, followed by the SYSMODE and channel 1 setup writes again. Whether they run at first attach is **U** (route: re-read `srv_gio_dma_init` and `srv_dma_abort_chan`) | accept; a status read of 0 will do | E (14.2), U at first attach |
| 4 | software only: `srv_dma_alloc_drbs` allocates the DMA request blocks; failure logs `Unable to allocate DRB memory`, releases them and fails | the guest's memory allocator | E |
| 5 | a counter of attached boards is incremented; a second board logs `only %d srv boards supported` | one board | E |

No poll, no wait and no interrupt is used, and the only further reads are the two channel status reads of the abort (step 3a). The second VGI1 is examined only when the tunable
`srv_ignore_2vgi1` is 0 (default 1): it then reads 8 bytes at the second window's offset 0 through `badaddr_val` (a fault means
absent), applies the same `& 0x7f == 0x11` test, prints `second VGI1 present` or `NOT present`, and repeats steps 1 to 3 on its
window; with the default it prints `second VGI1 present but ignored` only under `showconfig`. E.

Register layout that follows from the driver's own debug tables and address arithmetic: global registers at 8-byte
register index 0, 2 and 4 are GIO_ID, SYSMODE (`+0x10`) and CHIP_ID (`+0x20`); a channel register's **byte offset** is
`c * 0x1000 + (byte offset in the channel)`, with *c* = 1 or 2 (the driver builds it as `((c << 9) | r) << 3` with *r* the register **index**, the byte offset divided by 8). Channel 1 starts at `+0x1000` and channel 2 at `+0x2000`. E for the arithmetic, I for the names
beyond GIO_ID.

### 11.3 What depends on VGI1 being present

| Consumer | Without VGI1 | Grade |
|---|---|---|
| `hinv` line, `/hw/srv`, `VID_*` ioctls, `mgv.so` open and bind, the 24 nodes | unaffected: nothing on the open path tests VGI1 (the 24 nodes `vlinfo` listed in a model run come from static resource records, so `VL_MEM` nodes are listed though unusable) | E (open path), I (nodes) |
| `srvVgi1Setup`, `srvVgi1UnSetup`, `srvVgi1DMA` (`0x6d670028` to `2a`) | check the state pointer and return an error | E |
| `srv_vgi1_reg` (`0x2c`, `0x2d`), `srvGetMSCandUST` (`0x1e`), `srvTriggerSetup` (`0x2b`), `srv_force_reset` (`0x25`), frame-accurate triggered controls, the line-4 interrupt handler | dereference the cleared state pointer with no check: a **kernel fault** | E |
| `mgv.so` `mgvGetFrontierMSC` (`vlGetFrontierMSC`, and with it `vlGetUSTMSCPair` users) | issues `0x6d67001e`: the fault above | E |
| `VL_MEM` memory nodes: `mgvvgi1ManageTransfer` and the DMA descriptor machinery of 2.5 | cannot run | E |
| `srv_itimer` | checks the pointer; idles | E |

For the three products: the screen-to-video start-up path of section 10.2 uses neither DMA nor MSC reads (I), so
`vlSetupPaths` for it does not need VGI1 beyond the presence test. Their transfer code does (`VideoOctaneStartOutput`,
`VideoOctaneSetInput`, grab and put frame use `VL_MEM` nodes and the UST/MSC calls), in all three products because the
Discreet video layer is the same (section 10.9). So present VGI1 at least to the extent of 11.1 and 11.2 now; the register
file behind it (descriptor and channel registers, section 2.5) is needed before any frame transfer.

## 12. TMI indirect register 129: who polls it, and what makes the loop exit

TMI indirect register 129 (`0x81`) is the TMI status register: the bit ids 259 to 263 of
[srv-register-map.md](srv-register-map.md) are its bits 0 to 4, read from hardware (index 129 written to GAL direct 6, `+0x73708`,
then one byte read from GAL direct 7, `+0x73788`, section 2.2). Read in full, in both the 6.5.30m `srv.a` and
the original-6.5 image's `srv.a`:

| Reader | Bit and use | Bound and exit | Reached from | Grade |
|---|---|---|---|---|
| `_srvWaitForTMIXferStart` | bit 1 (id 260): loop A waits until it reads 1; loop B then waits until it reads 0 | each iteration is one status read plus `us_delay(10)`; the shared bound is `2000 * gal15itimeout` iterations, **50,000** at the default of 25 (about 0.5 s). After a first loop that waits for a software flag to clear, loop A runs to the bound if bit 1 never rises; loop B likewise if it never falls. Success returns 1; a timeout returns 0 and the caller logs through `srv_add_log` and carries on (the timeout is not fatal) | a texture transfer start (`_srvStartTMITransferToTRAM`, `_srvChangeTMIBeginXferStatus`) | E |
| `_srvStartTMITransferToTRAM` | bits 0 and 1 (ids 259, 260), single reads after the wait | no loop of its own | `srvVidTextureXfer` (`MgrasVidTextureXfer`, the graphics driver's video-texture hook) | E |
| `srv_tmi_interrupt` | bit 0 (id 259), one read | none | the VGI1 line-4 interrupt handler | E |
| `srv_tmiind_update_timing` | bit 2 (id 261), one read | none | `_srvconfig` (SET_CONFIG), twice | E |

What this means:

1. **The attach and open paths do not poll TMI indirect 129.** `_srv_init_TMI` and `srvInitTMIRegs` (section 10.4, Step 11) only write; `_srv_reset` reads TMI
   indirect **147** once. A poll of 129 is therefore a texture-transfer start (a graphics client using video as texture, or the line-4 interrupt handler running) and
   the loop above is the only one with a bound near this size.
2. **What exits at once:** make TMI indirect 129 bit 1 read 1 on the first status read and 0 on the next (a start pulse seen by loop A, then loop B), and
   have the software flag it first waits on clear (it is zero unless a transfer is pending). Any value with bit 1 stuck at 0 spins loop A to its 50,000-iteration bound
   and returns the timeout; a value stuck at 1 passes loop A then spins loop B to the bound. With the default `gal15itimeout`, a stuck loop costs 50,000 reads and about
   0.5 s; two stuck loops 100,000 reads. A model that reads 0 always costs one bound per call.
3. **A count of about 100,000 reads of one register in a model run was this poll.** The DCB trace summary of the first
   model run (guest booted, Smoke started; the folder of row T1) has 100,074 writes of GAL direct 6, the TMI index port, and
   100,002 reads of GAL direct 7, the TMI data port; its README reports them as reads of TMI indirect 129 that were never
   satisfied, which matches two loops at the 50,000 bound. With the start pulse of point 2 added to the model the count fell to
   78 (software behaviour). Which caller reached the wait is **U** (route: a guest stack at the first read of 129).
   `i2c_poll` on GAL indirect 37 (section 10.5) is a second possible source of long polls: it reads the I2C status up to 1000
   times per call (`srv_i2c_timeout`), through GAL direct 0 and 1 (`+0x73408` taking `0x25`, then `+0x73488`), and is cured by
   bit 7 reading 0 (section 10.6, override 1).

## 13. The graphics query behind "Unable to find IMPACT Graphics. Assuming board 0"

From the 6.5.30 `impact.so`, and the 6.5.30 `mgras.a` and `gfx.o` of the IP30 kernel (read by disassembly; the matched 6.5.13m overlays and a 6.5.21f kernel were not
disassembled, so the same logic there is I). Cross-checked against the IMPACT graphics workspace (jamesb/gr4) `devices/mgras/board-identity.md`.

### 13.1 Where the message comes from and what it asks

| Fact | Value | Grade |
|---|---|---|
| Printer | `impact.so`, the routine `_mgvManagedBy` (one routine of about 700 bytes at `0x40d930`, called while a meta device is added); the string is its `fprintf(stderr, ...)` | E |
| Device opened | `/dev/graphics` and `/dev/opengl`, each `open(..., O_RDWR|O_NONBLOCK)`, tried in turn according to a static flag (the flag starts so `/dev/opengl` is tried first; a failure falls back to the other); then `fcntl(fd, F_SETFD, FD_CLOEXEC)`. Both failing prints `_mgvManagedBy: (opengl) opened failed` and the routine returns 0 | E |
| Ioctl 101 (`GFX_GETNUM_BOARDS`, a name given here) | no argument; the return value is the board count. A count of 0 or less skips the search, so the message is printed with board 0 assumed | E |
| Ioctl 102 (`GFX_GETINFO`, a name given here) | argument `{int index; void *buf; int len}` (n32, 12 bytes), `len` = **204**, once per board index from 0 to count-1 | E |
| Fields read from the 204-byte reply | **+0**: NUL-terminated name, compared with `IMPACT`, then `IMPACTPC`, then `IMPACTSR` (any of the three matches); **+53**: one byte, must be **non-zero**; **+16**: a string searched for a `.` (`strrchr`), whose tail after the dot is `atoi`'d into a global (board number). An empty +16 is skipped | E |
| "Found" | a board whose name matches AND whose byte +53 is non-zero (the loop then breaks; with `_VL_DEBUG` set it prints `_mgvManagedBy: IMPACT gfx and video found`). A name match with byte +53 zero is **not** a hit and the loop continues. If every board fails, the message prints and board 0 is used | E |
| Ioctl 103 (`GFX_ATTACH`, a name given here) | argument `{int board; u32 value}`, `value` = `0x02000000`, sent for the found board (or 0 after the message). Failure prints `_mgvManagedBy:: gfx attach failed: <errno>` | E |
| Consequence of the message | the DL and VL keep running on board 0; the message is a missed match, not an error return | E |

So a reply that makes the search succeed is: count of at least 1; for the board, name `IMPACTSR` (the only name the 6.5.30 kernel sets) and byte +53 = 1.

### 13.2 Where the kernel gets the reply

| Step | What the kernel does | Grade |
|---|---|---|
| 101 | `gfxioctl` stores `GfxNumberOfBoards`, a counter that `GfxRegisterBoard` increments, once per HQ4 widget that attached (`mgras_attach` calls it) | E |
| 102 | `gfxioctl` copies in the 24-byte (kernel-width) argument, requires `index < GfxNumberOfBoards` and a non-null `GfxBoards[index]` (else error 19, ENODEV), and calls the board's function-table entry 0, **`MgrasInfo`** (`mgras_gfx_fncs[0]`) | E |
| `MgrasInfo` | calls `MgrasGatherDynamicInfo`, then `copyout`s `min(len, 204)` bytes of the per-board info record (the pointer at board +200) and returns the byte count | E |
| Info record | filled once at attach by `MgrasGatherInfo` (`mgras_init.o`): `bzero` of 204 bytes, then **name `IMPACTSR`** copied unconditionally into +0 (`strncpy`, 16 bytes), **204 stored at +36**, the HQ4 revision nibble at **+55**, and so on | E |
| Byte +53 | `1` when **bit 7 of the byte at HQ4 base `+0x71708` is clear** (the CMAP and RA revision byte), else 0. It is then cleared to 0 and byte +54 set if the multi-channel-option probe (`mgras_mco_probe`) finds a board, or if a flat-panel probe (`mgras_fp_probe`) does. So a machine with a video board and a multi-channel option or flat panel gets byte +53 = 0 and byte +54 = 1: the DL's search for a board whose byte +53 is non-zero finds none (the "Found" row in 13.1), and the query outcome there is the "every board fails" path, not a hit (E from this routine; whether the option and the video board can coexist on one machine was not checked). Per gr4's `board-identity.md` that bit is "clear when a video option board is present" | E (code), I (the bit's meaning; gr4 grades it inferred) |
| Other reads on the same path | `+0x70008` read by `mgras_mco_probe` (a video board's `0x11` has high nibble 1, not the nibble 4 the probe accepts, so it is "absent", correct); the HQ4 word at base `+0x0` bits 31:28 (revision; 1 prints a prototype rev-A warning and continues); the HQ FIFO status at `+0x20100` polled until its low five bits are 12 or below; the board-version words at `+0x72408` and `+0x72488` (gr4 `board-identity.md` rows 2 and 3); stores of `0x108d` and `0x765b900f` at `+0x1000` and `+0x1008` (the DCB set-up) | E |
| 103 | `gfxioctl` copies in `{board, value}`, requires `GfxBoards[board]` non-null and the caller not already attached (error 16), then calls function-table entry 1, **`MgrasAttach`**, which returns 22 (EINVAL) unless `value & 0x3fff` is 0 (so `0x02000000` passes) and then only maps and records, with no register access | E |

What the QEMU MGRAS model must therefore present: at least one registered graphics board whose HQ4 window answers **bit 7 of `+0x71708` clear**, with the ordinary graphics ID reads the existing model already gives (the kernel computes the name and the 204-byte record itself, so no register holds "IMPACTSR"). The board count comes from the kernel's registration, not a register. If `hinv` already shows the graphics board, the likely cause is bit 7 of `+0x71708` reading 1 (a graphics-only configuration): that byte is the entire difference between "graphics only" and "graphics and video option present" for this query. The same byte makes the multi-channel option probe's `+0x70008` read matter, so the video board's `0x11` at `+0x70008` must not be disturbed by the graphics model.

## 14. VGI1 channel registers for playback

From `srv_llvgi1_interface.o`, `srv_llvgi1_interrupt.o`, `srv_llvgi1_lib.o` and `srv_llvgi1_drb.o` of the 6.5.30 `srv.a` (read in full). Byte offset in the slot window = `c * 0x1000 + (byte offset in the channel)`, *c* = 1 or 2, using the byte offsets in the table below (the driver computes it as `((c << 9) | r) << 3` from the register index *r*, which is the byte offset divided by 8; the `Slot` column is that index, not a further multiplier). Channel 1 is at `+0x1000` and channel 2 at `+0x2000`; all accesses are 8-byte (`ld`/`sd`). Names are the driver's own debug strings (section 2.2); offsets come from its register table; roles are I unless stated.

### 14.1 Channel register map

| Offset in channel | Slot | Name | Role | Written by | Grade |
|---|---|---|---|---|---|
| `+0x000` | 0 | setup | channel configuration: pixel format and mode bits (whether it also carries the transfer direction is not established, see 20.4); a software shadow holds it (the driver never reads it back) | `srv_dma_setup`, once per transfer set-up, value from the per-channel setup word | E (write), I (fields) |
| `+0x010` | 2 | intenab | interrupt enable; shadowed | `0x10` at abort (`srv_dma_abort_chan`) and in `srv_gio_dma_init`; at set-up the status-clear value ORed with `0x10` | E |
| `+0x020` | 4 | hparam | horizontal parameters (active pixels, per `srv_dma_h_params`) | `srv_dma_h_params` | E (reg), I (fields) |
| `+0x030` | 6 | vparam | vertical parameters (`srv_dma_v_params`) | `srv_dma_v_params` | E (reg), I (fields) |
| `+0x040` | 8 | stride | line stride in bytes (a 16-bit value from the request, `lhu +20`; section 19.2 puts the stride at request offset +28, so the +20 load reads a different structure or one of the two is misread, U, re-read `srv_dma_setup`) | `srv_dma_setup` | E (write), I (units) |
| `+0x100` | 0x20 | debug | debug register | not touched on the playback path | U |
| `+0x200` | 0x40 | trig | trigger: `1` arms (`srv_dma_enable_trig`), `2` then `0` aborts a pending trigger (`srv_dma_trig_abort`, the `2`-then-`0` pair seen at `0x1200` and `0x2200`), `0` disables (`srv_dma_disable_trig`). Written on both channels when the channels are paired | `lib` | E |
| `+0x210` | 0x42 | dataaddr | 32-bit start offset of the transfer within its first page, from the request block | `srv_dma_start_dma` | E (write), I (meaning) |
| `+0x220` | 0x44 | descaddr | GIO address of the descriptor page in bits 39:0, with flag bits above (bit 48 set in one mode); written last, after dataaddr | `srv_dma_start_dma` | E (write), I (flags) |
| `+0x300` | 0x60 | status | interrupt and event status, read by the handler and **cleared by writing the read value back**; bit 4 is cleared by an explicit read-modify-write at abort; also written at set-up with the mask the driver is about to enable | handler, `srv_dma_abort_chan`, `srv_dma_setup` | E (access), I (clear-on-write) |

### 14.2 Sequences, in order

| Operation | Accesses to a channel | Grade |
|---|---|---|
| **Initial abort** (`srv_gio_dma_init`, once per channel, both channels attempted) | write `0x10` to intenab (`+0x1010`, `+0x2010`); trigger abort: write `2` then `0` to trig (`+0x1200`, `+0x2200`); read status (`+0x1300`, `+0x2300`), clear bit 4, write it back | E |
| **Set-up for playback** (`srv_dma_setup`) | write setup (`+0x000`); write stride (`+0x040`); write status (`+0x300`) with the interrupt-mask value (`0x2f0b` when request flag bit 0 is set, as in the playback and Input Clip traces; `0x211` when it is clear, a path no trace has taken; 19.1); write intenab (`+0x010`) with that value ORed with `0x10` | E |
| **Transfer start** (`srv_dma_req` queues the request, `srv_dma_start_dma` issues it) | write dataaddr (`+0x210`), then descaddr (`+0x220`); then `srv_dma_enable_trig` writes trig = 1 when the transfer is triggered rather than free-running. The descriptor is a page of 8-byte entries in guest memory (16 KiB pages, one entry per page; layout in 19.3: low 20 bits the GIO page address shifted right by the page shift, `0xf` in bits 35:32 of the last entry) that the chip reads by DMA | E (order, layout) |
| **Next descriptor** (`srv_dma_next_dma`) | the same two writes, dataaddr then descaddr, for the next request of the same channel | E |
| **Abort** (`srv_dma_abort_chan`) | trig abort pair, intenab = `0x10`, status read-modify-write clearing bit 4 | E |
| **Poll** | nothing is polled in a loop on the channel registers; every status read is inside the interrupt handler | E |

### 14.3 Interrupt and completion

| Item | Behaviour | Grade |
|---|---|---|
| Line | the DMA interrupt is GIO line 4 (`srv_dma_interrupt`); line 6 is the CC1 field interrupt of section 10.7 | E |
| Handler | reads status of **both** channels, masks to 14 bits, ignores bit 5 for logging, passes each channel's status to `srv_dma_drb_intrs`, then writes each status value back (clear) | E |
| Status bits | bit 0: field or frame pulse, updates the UST/MSC timestamp pair (`srv_dma_do_mscust`) and runs timed controls; bit 1: descriptor consumed, driver starts the next request (`srv_dma_next_dma`); bit 3: request complete, the driver moves the request block to the completion queue and calls the per-block callback (`srv_dma_drb_to_compqueue`); bit 4: trigger event, handed to the TMI handler when the board is in TMI mode; **bits 15:8: error**, the driver disables the trigger and calls `srv_dma_post_errors` (callbacks to `mgv.so` as a transfer error event); bit 2: routed to rate handling (`_srv_vgi1_sw_rate`, `_srv_vgi1_init_rate`), role not decoded (the two routines are in `srv_llvgi1_interrupt.o` of the `impactvideo` overlay, which is not held in the reverse-engineering roots; the route is to read what they do with status bit 2 and with field parity, bit 32) | E (routing), I (names), U (role) |
| What a transfer needs to complete | a status of bit 3 (and bit 0 each field for the clock), then the line-4 interrupt; `intenab` bit set for what is raised. No further register read is required: completion is the interrupt plus the written-back status | E |
| Missed-interrupt timer | with a transfer active, each call of the 25-tick timer (section 2.4) compares a 64-bit word at offset 352 of the VGI1 state with the copy it saved at offset 360 on the previous call, once an active-request word (offset 496) is non-zero; if the word did not move it logs and force-resets the chip. So one silent timer period (250 ms at 100 ticks a second) is enough, and a model that completes nothing resets the board. Offset 352 falls on channel 1's UST word (channel records start at state +24 and are 480 bytes apart; the setup routine initialises the MSC, UST and next-MSC words to "none"), which the vertical-interrupt path rewrites each field; only that channel is watched | E (compare and reset), I (which word, and the 250 ms tick) |
| Not decoded | the `dataaddr` units; the setup-word bits listed unknown in 20.4; what status bit 2 means (bit 5 is read as the start-of-frame marker in 16.1, inferred). The descriptor entry layout is in 19.3 and `hparam`, `vparam` and stride in 19.2 | U |

## 15. Exercising the transfer path from Smoke 5.0

Reading of the Smoke 5.0 `smoke_IRIX_6.5_ip30` product binary (call graph from its DL video functions) and the shipped `init.cfg`; the menu paths come from the Autodesk Smoke 2007 user guide held in the Library mirror (no Smoke 5.0 guide was found in the Library mirror, so the paths are I: later release, same menus). Nothing here was run.

| Item | Finding | Grade |
|---|---|---|
| What startup already does | `VideoInit` with `Video OctaneVideo` runs `VideoOctaneVideoOutput(1, 0)`: it builds the screen-to-video path only, which is why srv initialises both channels and programs no transfer. `vlBeginTransfer` is not reached there | E |
| What reaches `vlBeginTransfer` | `VideoOctaneSetInput`, `VideoOctaneStartOutput` and `Video::BeginTransfer`. Their callers are `VideoSetInput`/`VideoSetOutput`/`VideoGrabFrame` and the VTR layer (`VtrStart`, `VtrOutputClipDivo`, `VtrNextFrame`, `VtrVideoIdleCB`, `VtrEndInput`, `VtrEndOutput`), the digital-disk-recorder layer (`DdrStartCommon`, `DdrEnd`) and Paint's frame-grab set-up (`PaintSetLibraryFileInit` calls `VideoGrabFrameStart`). So **clip input and output through the VTR layer is the path** | E (call graph) |
| Prerequisite: a VTR line | the `Vtr` keyword in `init.cfg` must be uncommented. The shipped file has all `Vtr` lines commented out. The one that needs no tape machine is the last, `Vtr none, Live video, SERIAL1, HOUSE, SERIAL1, HOUSE, /dev/tty4d1, AUTO, -3, 0, 0.50, 1.00, 0.00, 0.00, 8, vtrcueing`; its serial device is not used for control. The line already present, `Video OctaneVideo, Serial1`, selects the board and its input; `Sync House` selects the sync | E (file), I (the `none` line needs no serial device: the guide says Live Video is for devices without RS-422 control) |
| Output | EditDesk: enter a clip library, select a clip, click **Output Clip** (or SHIFT+F9 on the EditDesk); in the Output Clip menu set the **VTR Device / Device Name** box to **Live Video** (Start and Stop mode then fix to Start On Pen and Stop On Pen); enable the video tracks; click **Process**; after a moment the application asks to click anywhere to start; click, and click again to stop. This starts the video-out transfer (`VtrOutputClipDivo` and the frame loop) | I (2007 guide), E (the functions exist in 5.0) |
| Input (record) | enter the destination clip library, click **Input Clip** (F9), set the VTR Device box to **Live Video**, name the clip and enable the tracks, click **Process**, click anywhere to start and again to stop (capture also stops when the framestore is full). This starts the capture transfer (`vtr_input_clip_error`, `VideoSetInput`) | I |
| Project format | the project's video standard and frame size must be one the board supports in the non-square-pixel serial digital modes (the Programmer's Guide says the serial I/O produces valid output only in CCIR non-square pixel mode); the `Sync` and `Video` lines set the timing | I |
| Not this path | the **Preview** and playback to the broadcast monitor use the screen-to-video path already set up at start; the DDR device lines in `init.cfg` (`Audiodevice`, and external disk recorders) are serial-controlled devices, not the board | I |
| What this does to the model | a Live Video output start makes srv program a channel, and the first `Process` is where the descriptor, trigger and line-4 interrupt behaviour of section 14 first matter | I |

## 16. Why srv aborts after each request, and the CSC control failure

From `srv_llvgi1_interrupt.o` (`srv_dma_interrupt`, `srv_dma_drb_intrs`, `srv_interrupt_check`, `srv_interrupt_check_loop`, `srv_dma_do_mscust`, `srv_dma_next_dma`), `srv_clut.o`, `srv_hq4_dma.o`, and `mgv.so`/Smoke 5.0 for the CSC control (6.5.30 build; read by disassembly). The model-run trace T1 (`vgi1-dma/`) was read: it shows set-up and then only status polls (`0x1`, then `0x0`) with no `bit 5`, no `bit 3`, and none of the field-count bits below, so it does not itself show the failure; the cause below is from the driver code. Grades: E read in full, I reasoned, U unknown.

Values taken from the T1 traces (Sources), so the sections below can be read without them:

- Playback set-up per channel, as the guest wrote it: setup `0x9fff0080184c` (channel 2 `0x9fff0080384c`), stride `0xb40`, status `0x2f0b`, intenab `0x2f1b`, hparam `0x05a00110`, vparam `0x00f3001100f30011`. First request descaddr `0x10000810e4000`, the next `0x810e8000`; only channel 1 is ever queued.
- CSC set-up (section 17): every `0x6d670007` ioctl returned success, including the ones after a rejected `csc_in_packing` = 32; `csc_out_packing` = 5 was accepted. Over about five minutes the graphics register at `0x20000` was read 41,436 times and always returned `0x13` (bit 12 clear), with 108 DMA kicks.
- Request rate (sections 17.5, 18.4): at twice the field period 147 requests in 10 s. At the default period the first Output Clip ran 213 requests, then the driver queued no more; the status field counter stepped by 2 or more 28 times in the run, 3 before the stall.

### 16.1 Status register fields the driver consumes (beyond the low bits of section 14)

| Bits of the 64-bit status | Use | Grade |
|---|---|---|
| 0 | vertical (field) pulse | E |
| 1 | descriptor boundary: start the next request (`DB_DN ... do next`) | E |
| 2 | rate/timing event, not decoded | U |
| 3 | end of DMA (`E_DMA`): completion of the request in flight | E |
| 4 | trigger event (handed to the TMI handler) | E |
| **5** | **start-of-frame marker: must accompany the vertical that begins a request** (16.2). Masked out of the interrupt log, but the sequence check depends on it | E (use), I (meaning) |
| 15:8 | error bits: any set takes the error path of 16.3. The handler masks the status to 14 bits (14.3), so only bits 13:8 can come from the board; bits 15 and 14 reach this path only as the driver's own synthetic values `0x8000` and `0x4000` | E (use), I (which of the bits the board drives; route: read the mask constant in `srv_dma_interrupt`) |
| 26:16 | line counter at the event (read by `srv_dma_do_mscust`) | E (use), I (name) |
| **32** | **field parity**: used (as `status << 31 < 0`) to pick the field in `_srv_vgi1_sw_rate`, `_srv_vgi1_init_rate` and in the field-order bookkeeping | E (use), I (name) |
| **47:33** | **free-running field counter** (15 bits): `srv_dma_do_mscust` takes the difference from the previous value to count fields and compute the MSC | E |

A status register that returns only the low bits gives the driver a constant field counter and parity.

### 16.2 The event-sequence check (this is what decides abort)

`srv_interrupt_check` takes `status & 0x2b` (bits 0, 1, 3, 5) and runs `srv_interrupt_check_loop`, a small state machine with two software counters per channel: C (starts seen, `pcc+472`) and F (DMA in flight, `pcc+476`). It returns "error" (1) or "ok" (0). I executed the routine's instructions over every combination of those bits (with `srv_ignore_vgi1_warning` at its default 1, so no messages print). The result, with s the status low bits:

| Event | When it is legal | Effect |
|---|---|---|
| vertical + start marker (`0x21`, or `0x23`) | any time (but see 22.1: with C >= 1 and F = 0 it also sets F = 1) | C = C + 1 |
| vertical alone (`0x01`) | F = 0 | if C ≥ 1 then F = 1 (the request is now in flight); a vertical while F = 1 is an **error** ("missing end-of-DMA") |
| end of DMA (`0x08`, `0x0a`, `0x28`), **not** coincident with a vertical | F = 1 (or C ≥ 1) | C = C − 1, F = 0 |
| end of DMA with C = 0 and F = 0 | never | **error** (end-of-DMA with no start seen) |
| end of DMA coincident with a vertical (`0x09`, `0x0b`) while F = 1 | never | **error** |
| any interrupt with F = 1 that carries no end-of-DMA bit | never | **error** |
| bit 1 alone (`0x02`) while F = 1 | never | **error**; with F = 0 it is ignored |

So a two-vertical (frame) request makes the channel produce, in this order: a vertical carrying bit 5; a plain vertical; then a **separate** end-of-DMA interrupt before the next vertical. A one-field request (capture modes 1 to 3, 22.1) needs no plain vertical: the table lets end-of-DMA follow the `0x21` once C is 1. A model that signals start with bit 1 and completion with bit 3 but never sets bit 5 leaves C at 0, and the end of DMA then hits "end-of-DMA with C = 0": error. A model that raises bit 3 together with the next vertical hits the coincident case: error. Either gives exactly an abort after every request. E (code), I (the C and F names).

### 16.3 What an error does (the abort and requeue)

In order, in `srv_interrupt_check` and then `srv_dma_drb_intrs`:

1. `srv_dma_trig_abort`: write `2` then `0` to trig on this channel and its paired channel.
2. `status |= 0x8000` (a synthetic error bit) and the channel state word gets `0x80000`; `srv_dma_next_dma` returns at once while that state bit is set, so nothing is requeued until recovery clears it.
3. Because bits 15:8 are now set: `srv_dma_disable_trig` (trig = 0); if bit 8 is set, read the debug register (`+0x100`) into the channel (`pcc+104`); save intenab, then write intenab = `0x11` and status = `0x2f0b` (clear all) to this channel and the paired one; clear the counters (C, F and the outstanding-request count); mark error recovery; `srv_dma_post_errors` calls the channel's error callback (a transfer-error event to `mgv.so`).
4. On the next event without bit 5 ("Error Recovered"): restore intenab from the saved value, clear the recovery flag, and if the channel was running, "Error Restart": zero the request's counts and set the channel's request-pending state so the same request is issued again on the next start.

That sequence, repeated per request, is the observed "abort and requeue". E.

### 16.4 What a correct completion looks like

| Step | Register-level behaviour | Grade |
|---|---|---|
| Queue | driver writes dataaddr, descaddr (and trig = 1 if triggered); no readback | E |
| Start | on the next vertical: status `0x21` (bits 0 and 5), plus bit 1 as the descriptor boundary if the model has one; the driver reads status, writes the read value back to clear, and starts the next descriptor request on bit 1 | E (0x21), I (bit 1 timing) |
| In flight | next vertical: status `0x01` | E |
| End | a separate interrupt with status `0x08` (end of DMA) before the following vertical | E |
| Request retired | `srv_dma_drb_intrs` counts end-of-DMA events in the request (`+40`); the request completes when that count equals its required count (`+112`; 0 means "complete at first end-of-DMA") and, in count mode (channel state bit `0x80`), moves to the completion queue and calls the buffer callback | E (flow), I (field meanings) |
| Field counter | bits 47:33 advance by one per field and parity (bit 32) alternates; the MSC step treats a jump of 2 or more as a missed field and does a trig abort with synthetic status `0x4000` (also an error path) | E |
| Watchdog | one timer period (25 ticks, 250 ms at 100 ticks a second) with the counter of 14.3 unmoved during a transfer force-resets the chip (section 2.4). A separate 200-tick test in the same routine re-asserts GAL indirect 240 and 241 and does not touch DMA | E (code), I (counter, tick rate) |
| Readbacks | status (both channels) every interrupt; GAL indirect 25 bit 0 on the trigger-mode path; the debug register only after an error | E |

### 16.5 What ends a Process after about 1300 requests

Not determined. No comparison against a count of that size exists in the VGI1 driver (`srv_llvgi1_*`, `srv_vgi1_dma`); the driver has per-channel counters (starts, completions, outstanding) with no limit. The candidates left are in the user-space layer: Smoke's output loop (`VtrOutputClipDivo` and `ImpactVideoOut::WaitNextFrame`, which logs `failed due to event: <name>` when a video event other than a frame arrives, E for the string) counting frames or giving up on repeated transfer-error events (`srv_dma_post_errors` raises one per abort), or the clip length itself (the evidence clip's last frame is 300). With the abort loop fixed the count may stop mattering; if it still ends at 1300, log the number of `srv_dma_post_errors` calls: a match means an error counter. U.

### 16.6 `vlSetControl failed (CSC)`

| Fact | Value | Grade |
|---|---|---|
| Caller | Smoke 5.0 `OctaneVideo::SetCSCControls` sets, in this order, the controls `csc_in_packing` (`0x4d470052`), `csc_out_packing` (`0x53`), `csc_in_range` (`0x50`), `csc_out_range` (`0x51`), `csc_const_hue` (`0x54`), `csc_alpha_correction` (`0x55`) and optionally `csc_output_filter_disable` (`0x60`). Each failure prints the same text, prefixed with the file, function **and source line**: **373** in_packing, **377** out_packing, **381** in_range, **385** out_range, **389** const_hue, **393** alpha_correction. The line number in the Smoke log names the control | E |
| Values Smoke passes | the packing and range literals, and the global flag that picks them, are in 17.1; `convertDLFrameFormatToVLPacking` does not supply them | E |
| What `mgv.so` does | `MGV_SetParams_Csc` copies the parameters into a request and sends two private ioctls, `0x6d670018` (load colour-space tables) and `0x6d670007` (set the CSC bits). It has **no** numeric range test of its own: if either ioctl returns negative it marks every parameter of the request as failed (state 3). The control table gives defaults only (in/out range default 4 `yuv_ccir`, packing default `rgba_8`), with no minimum or maximum | E |
| What `srv` does (the load runs in the guest trace; its failure branch does not, 17.4) | `_srvClutCtl` writes each field through the single-bit accessor (masks, no error); `srvGetClutArgs` fails with EFAULT on a bad copy or returns 1 when the coefficient flag is set. The only ioctl failure source on a normal start is the **table load**: `_srv_csc_load` calls `_srv_csc_hq4_tdma`, which sets up a graphics-board DMA of the 1024-byte tables (`srv_hq4_setup_vdma`) and `_srv_hq4_wait_dma` polls an HQ4 busy bit (bit 12 of the register at graphics offset `0x20000`, 17.4) up to 200 times at about 500 ns, then aborts the transfer by setting bit 1 of the HQ4 control word at `+0x81010`, logs, and returns an error | E (flow; offset from 17.4) |
| Does a model register feed the check? | **No**: the rejecting component is `videod`'s enumeration check, not the driver, and the guest trace shows every ioctl returning OK and the HQ4 busy bit always clear. The HQ4 text above describes a real but unfired path (17.4) | E |

## 17. The CSC `vlSetControl` failure, traced end to end

Inputs: a guest trace from the model run (T1 `csc-trace/`, Smoke 5.0 on IRIX 6.5.13f, `videod` request log plus the kernel ioctl and HQ4 counts); Smoke 5.0 `smoke_IRIX_6.5_ip30`, the guest's `videod` (6.5.13f disk), and `mgv.so`, `impact.so`, `srv.a` read by disassembly. Addresses below are for the 6.5.30 `mgv.so` (576100 bytes); I compared the value tables with the original-6.5 overlay's `mgv.so` (494048 bytes, the "Octane Impact Video" set) and the value lists are identical, so the conclusions hold for the 6.5.13 overlay set that the trace used (not itself available to me; U for any difference there). Grades: E read in code or data, I reasoned, U unknown.

### 17.1 What Smoke sends, and why it is the same on real hardware

| Fact | Value | Grade |
|---|---|---|
| Where the numbers come from | `OctaneVideo::SetOutputCSCControls` (0x10f3a5a0, playback) and `SetInputCSCControls` (0x10f3a500, capture) compute the packings and ranges from literals, then call `SetCSCControls` (0x10f3a140). `SetMemoryControls` (0x10f39a70) sets the memory node's packing the same way. The earlier "constant 55" function (0x10f389c0) is a one-instruction stub that these paths do not call | E |
| The switch | one Smoke global, `VideoInputHDCAM` (0x11dc164c, `.bss`, so 0 unless `VideoInputHDCAM_Set(bool)` runs), read with a conditional move. Flag 0: input packing **32 (`bgr_8_p`)**, input range 2 (`rgb_full`); flag non-zero: packing 27 (`yuv422_10`) and input range 8 (`yuv_ccir`) | E |
| Playback, flag 0 | `csc_in_packing` = 32, `csc_out_packing` = 5 (`yuv422_8`) when the pixel depth argument is 8 and the colour space is not 10, 27 (`yuv422_10`) for depth other than 8, 19 or 21 (`yuva4444_8` / `_10`) for colour space 10; `csc_in_range` = 2, `csc_out_range` = the colour-space value (8 in the trace). These match the trace exactly (in 0x20, out 5, in-range 2, out-range 8) | E |
| Capture, flag 0 | the same table with the roles swapped: `csc_in_packing` = the computed 5/27/19/21 and **`csc_out_packing` = 32**. So line **373** (`csc_in_packing`) fails on playback and line **377** (`csc_out_packing`) on capture. The trace shows 373; a log showing 377 means the capture variant ran: check which | E (code), U (which variant the 377 log came from) |
| Does it depend on what the model reports? | No. The choice uses only the Smoke flag, a bit-depth argument and the colour space. Nothing is read from the board, the `vlinfo` node list or the option ids | E |
| Does Smoke stop at the failure? | No. `SetCSCControls` prints and falls through to the next control, so csc_out_packing, the ranges, hue and alpha are always attempted. "Later controls never reached" is not what the code does; in the trace they are all sent | E |

### 17.2 Why 32 is rejected: `videod`, not the driver, not a register

1. `videod` `ProcSetControl` (0x10007d40) looks the control up, copies the value, and calls the device vector slot at +0x88: for device `impact` that is `__meta__SetControl` (in `impact.so`), which hands controls it does not own to the sub-device `mgv`'s handler (`__meta__SetControlSubdev`, 0x407c20, vector +136). E.
2. `mgv`'s CSC node handler (0x410700 in `mgv.so`; table of 17 case addresses at 0x43c8b4 indexed by control id minus `0x4d470050`; `csc_in_packing` goes to 0x410a34, then 0x410ff0) first calls `videod`'s **`ddNormalizeControl`** (0x10008db0) on the value. (I did not trace the hop from the +136 slot to this handler through `mgv`'s node tables; the order in the trace, ioctl before the reply, matches it. I.) For an enumerated control this calls the helper at 0x10008d00, which searches the control's item list (36-byte items: 32-byte name, then the 32-bit value at +32). If the value is **not in the list** it **overwrites the value with the first item's value and returns 25**. E.
3. The handler does not stop on that result. It keeps the replaced value, stores it, runs its resource helpers, calls `ioctl(0x6d670007)` (this is the ioctl in the trace right before the reply), and finally returns the normaliser's 25 unless a helper failed (then 17 or 2). `videod` turns the non-zero return into the 160-byte error reply; `libvl` makes `vlSetControl` return -1, and Smoke prints its message. E.
4. The CSC node's `csc_in_packing` and `csc_out_packing` list has **11 items** (records at 0x441f20 in 36-byte steps, list at 0x441b48): `rgba_8` 1, `yuv422_8` 5, `yuva4444_8` 19, `yuva4444_10` 21, `abgr_8` 22, `auyv4444_8` 23, `yuva4224_10` 26, `yuv422_10` 27, `auyv4444_10` 28, `rgba_10` 29, `abgr_10` 30. **32 (`bgr_8_p`) is not in it.** The range list (0x441ab8) is `rgb_full` 2, `yuv_full` 5, `yuv_ccir` 8, `rgb_rp175` 13. E.
5. Consequence: the replaced value is the first item, **`rgba_8` (1)**: the CSC input packing ends up programmed as 4-byte RGBA, while the framestore is 3-byte BGR. Playback of 24-bit frames still goes to the ioctl and the hardware; the colour order and byte count the CSC assumes differ from the memory. E (replacement), I (effect on pixels).
6. `mgv.so` also contains a 15-item packing list (at 0x441cd8; first 11 equal to the CSC list, then `a2_bgr_10` 24, `bgr_8_p` 32, `a2_uyv_10` 25, `uyv_8_p` 33), and `_mgvFindPackingAndCsc` (0x42b7e0, jump table 0x43e2c0) accepts 32 as an RGB-class packing. The file's own debug section names the lists: `CscRangeList` (0x441ab8), `CscPackingList_mgv` (0x441b48, the 11-item list the CSC node's two packing controls point at) and `CscPackingList_srv` (0x441cd8, the 15-item one). No word in the loadable data points at `CscPackingList_srv`, so no node's control table offers it; it is a table the code consults, and the CSC node's own list stays the 11-item one. The packing lists that the memory nodes' control tables point into (three pointers, each into an item of the 11-item lists at 0x4458e8 and 0x445ae0) contain no 32 either; the only list with `bgr_8_p` among the node lists, a 9-item one at 0x445db0, has no data pointer. So by the tables a request for packing 32 on the memory node is replaced like the CSC one (consistent with the trace, where node 1 control 7 = 32 also drew an error reply). E for the table contents and pointers, I for the node assignment of the lists.

Real hardware: the value lists are static tables in `mgv.so` (`MGVMakeControlAttribs`, 0x40e700, does no hardware query), the normaliser is in `videod`, and Smoke's choice is independent of the board, so the same request is rejected the same way on real hardware. I (the identical `mgv.so` and `videod` are the only inputs). Smoke treats the failure as non-fatal. E (no abort in code), I (that this is why it runs on a real Octane).

### 17.3 Every way the ioctl path can fail, and what the driver does

There is no negative ioctl return on this path in the trace, and the code allows few. `mgv.so` `MGV_SetParams_Csc` (0x42fb80) returns non-zero only for an unknown parameter id (it prints with `printf` on stdout, not syslog) or when `ioctl` itself returns negative; it then marks all its parameters state 3. The driver side, in `srv.a`:

| Source | Return | Logged | Fed by a register? |
|---|---|---|---|
| `srvGetClutArgs` copy-in failure | EFAULT (14) | no | no |
| `_srv_csc_load` argument copy-in (`copyin_xlate`) failure | 14 | no | no |
| `_srv_csc_load` calling `_srv_csc_hq4_tdma`, which fails when `srv_hq4_vdma` fails | 5 | `cmn_err` | the HQ4 busy poll, 17.4 |
| `_srvClutCtl` (0x6d670007) | none: every field is written through the single-bit accessor with masks | no | no |
| `srvDoCtrlChange` default case | none seen for CSC | no | no |

No CSC block read feeds any of these: `_srv_csc_read` is a separate read ioctl, `_srv_csc_load` has no read-back or compare. E.

### 17.4 Does a CSC table or coefficient load need a status read?

The load is one HQ4 DMA plus register writes, with one status poll, and the trace shows it is never the failure.

| Step of `_srv_csc_load` (flag bit `0x4000`: table, `0x2000`: coefficients) | Access | Grade |
|---|---|---|
| strobe | CSC direct 2 = 0, then = 4 | E |
| address | CSC indirect 2 = low byte, indirect 3 = high byte of (block number << 10) + offset | E |
| select data port | CSC direct 0 (index) = 4 | E |
| the table (up to 1024 bytes, each 16-bit value sent low byte first) | **HQ4 video DMA**: `_srv_csc_hq4_tdma` builds a descriptor and calls `srv_hq4_setup_vdma` / `srv_hq4_vdma` / `srv_hq4_unsetup_vdma`; the bytes are meant for the CSC data port selected just before (the DMA's destination argument not decoded). Graphics-side writes: `0x81018` = `0xc`, `0x81010` = `0x11` (kick), `0x81000` = descriptor | E (flow), I (destination), trace (counts) |
| coefficients (up to 9 values) | CSC indirect 2 = 0, indirect 3 = 0, direct 0 = 5, then each value as two writes to direct 1 (low, high) | E |
| end | CSC direct 2 = 0, then = 8 | E |

The wait: `_srv_hq4_wait_dma` polls bit 12 (`0x1000`) of the HQ4 register at graphics offset `0x20000` up to 200 times with a 500 ns delay, then sets bit 1 of the control word at `0x81010`, writes a `cmn_err` and fails the load. The trace shows 41436 reads of `0x20000` all returning `0x13` (bit 12 clear), so the wait never runs and prints nothing; that is why SYSLOG has no HQ4 or timeout line. The HQ4 theory is not the cause of this failure; it remains the only way a CSC table load can fail with a message. E.

**What this means for black frames:** the table bytes reach the CSC **only through the HQ4 DMA**. If the model's graphics side clears the busy bit and counts the kicks but does not read the descriptor's buffer and write the bytes into the CSC data port, the CSC keeps its power-up table. Whether that makes the output black depends on whether the model applies the CSC to the data. The QEMU manual page for the board says it does not: the model completes the HQ4 table load at once and neither reads the descriptor's buffer nor applies the tables, so the CSC keeps its power-up table. This is the one register-level path from "no CSC programmed" to black. I (mechanism), E (what the model does, from its manual page).

### 17.5 How often the VGI1 vertical pulse comes, and what the driver does with it

| Fact | Value | Grade |
|---|---|---|
| Per-board constants | `srv_dma_setup` (in `srv.a`, interface object) sets, from a standard byte at board-record +228: **0 (525-line, 59.94 Hz): field period 16,683,350 ns (`0x00fe9156`), line period 63,556 ns (`0xf844`)**; non-zero (625-line, 50 Hz): field period 20,000,000 ns (`0x01312d00`), line period 64,000 ns (`0xfa00`). The field period is kept only for request mode 4; other modes zero it | E (values), I (which standard the byte selects; consistent with the numbers) |
| Uses | request end UST = start UST + field period (mode 4); UST of a field start = interrupt timestamp - (status line counter, bits 26:16) x line period | E |
| The pulse | the vertical (status bit 0) is **per field**. The field counter in status bits 47:33 must grow by **exactly 1 per vertical pulse** (15-bit wrap); a step of 2 or more takes the "missed field" path: log, trig abort, synthetic status `0x4000`, error recovery | E |
| MSC | advances by the field-counter step in mode 1 (once per field), and once per **two** fields (step >> 1) in modes 2 and 3; modes 0 and 4 depend on the field-order flag. I read mode 1 as interleaved frames, 2 and 3 as one field type only, 0 and 4 as separate fields, from the public capture-type names (not checked against the header) | E (arithmetic), I (names) |
| Per request | for a frame request, two verticals (the first with bit 5) and a separate end-of-DMA, as in 16.2: both fields in one request (the trace has `vparam` with two field ranges). A one-field request (capture modes 1 to 3) has one vertical | E (frame), I (one-field; from 16.2's table and 19.2's modes) |
| Wall clock | on the VGI1 path the driver never compares the interval between interrupts with a period. Its only time check there is the 250 ms (25-tick) no-interrupt watchdog (2.4, 14.3). The CC1 path does use elapsed time (18.2) | E |

So the faithful cadence is **one vertical pulse per field: every 16.683 ms (NTSC) or 20 ms (PAL)**, a frame request therefore every 33.37 ms (40 ms), the field counter +1 and parity alternating at each pulse. A model that raises one pulse per 33.37 ms (frame rate) still satisfies the driver, but then a two-vertical request takes 66.7 ms and MSC/UST advance at half the true rate; that is a guest-speed accommodation, not the hardware behaviour. If the model keeps the pulse at the field rate the guest has to keep up with 60 interrupts a second plus the frame work; if it cannot, slow the whole video clock and say so, but keep the 2:1 ratio of pulses to requests. Interlaced against progressive: no progressive standard appears in the driver's constants, only the two above; for it the mode and the pulse count would change, U.

### 17.6 Are the black frames a separate cause?

The CSC control failure does not make the output black by itself: the node is programmed (ioctls OK), with input packing `rgba_8` instead of `bgr_8_p`, input range `rgb_full`, output `yuv422_8`, output range `yuv_ccir`. A wrong packing gives wrong colours or garbage, not zeros. The remaining causes, each with the check that separates it:

| Cause | Check | Grade |
|---|---|---|
| The source frames are black (a freshly created clip has no picture) | read the first DMA buffer's bytes at the descriptor before any conversion; non-zero means the data are real | U |
| The model reads the wrong memory (descriptor page list entries are 64-bit with the GIO address in the low word >> 14; `dataaddr` is an offset in the first page; page size and bus address space are not decoded) | same check: all-zero reads point at the address translation | U |
| The CSC table never arrives (17.4) | compare the model's CSC table store with the 1024-byte buffer at the `0x81000` descriptor | I |
| The setup word (`0x9fff0080184c` in the trace) selects a format the sink does not unpack | not decoded: the `setup` fields are U (section 14) | U |

I did not find any TMI or GAL read that gates pixel data on this path: TMI indirect 129 is read only while waiting for a transfer start (section 12), and nothing in `_srv_csc_load` or the packing handlers touches it.

## 18. Event poll, MSC/UST and the preroll stall

Inputs: the model traces (T1 `bgr24-and-stall/`, `csc-trace/`); `srv.a` (original-6.5 overlay build, 479044 bytes; the guest's 6.5.13 build was not available, U for differences), `mgv.so` of the same overlay, `videod` and `libvl` from the Smoke 5.0 guest disk, and the Smoke 5.0 binary, all by disassembly. Grades: E read in code, I reasoned, U unknown. **The exact test Smoke applies before it leaves preroll was not recovered** (18.3); what is established is below, with the checks that settle the rest.

### 18.1 The two ioctls

| Item | Behaviour | Grade |
|---|---|---|
| `0x6d67000b` | `srvTriggerWait` (`srv_misc.o`). **No structure, no result.** It counts itself in a waiter counter (board +8500), sets bit `0x2000000` in the board flag word (+140) and **sleeps** on `srv_extrigwait_sv` until woken, then returns 0. The only waker is `srv_cc1_interrupt` (the CC1 field interrupt, GIO line 6), and only on an interrupt where **GAL indirect 25 bit 0 reads 1** and that flag is set: it clears the flag and signals. A model that never sets GAL 25 bit 0 leaves the caller asleep for ever; one that sets it on every field wakes it every field. Smoke's roughly 15 returns per second (about 700 in 45 s) means the wake happens, at a quarter of the 59.94 Hz field rate. The `0x6d67` prefix is shared with the graphics driver, so if that descriptor is the graphics board's, this is not `srv` at all (U) | E (code), U (which fd) |
| `0x6d670013` | `srvSetPollSel`: copies in 16 bytes: a 64-bit **event select mask** (bit n selects event type n) and a 32-bit **line number** (0 to 263 for 525-line, 0 to 625 for 625-line; else EINVAL 22; stored plus 10 or plus 6). If the mask has bits 10 or 11 it programs the line compare through single-bit ids 55, 62 and 63 | E |
| `0x6d670014` | `srvGetPollSel`: copies in 24 bytes (the requested count at +12), then returns: +0 the select mask as it was; +8 the line number (stored value minus 10 or 6, only when mask bits 10 or 11 are set); +12 the **count returned** (the smaller of the request and the queue length); then **count 8-byte events** at +16. It removes them from the queue and clears one bit of the mask (the queue-overflow bit, 36). Nothing is computed from status or counters here; it only drains the queue | E |
| Event entry | `srv_events_handler(board, type, data)` appends `(type << 56) | (data & 0x00ffffffffffffff)` **only if mask bit `type` is set**; types above 36 go to `cmn_err`. The queue holds 1024 entries; the 1025th sets bit 36 of the mask (overflow) and is dropped. Each append clears wait bit `0x20` (+140) and calls `pollwakeup` | E |
| Who posts | VGI1 vertical (`srv_dma_do_mscust`): type **12 or 13** (channel 0 or 1) when status bit 32 is 0, **14 or 15** when it is 1, data = the channel's **MSC**, and **only when the MSC changed** since the last post. Errors (`srv_interrupt_check`, `srv_dma_drb_intrs`): type 32 or 33 with the MSC. CC1 field interrupt (`srv_cc1_interrupt`): type **10 or 11** (by the field-order bit) with data -1, if mask bits 10 or 11 are set; type 31 for the external trigger | E |
| Poller | the ioctl is issued by `mgv.so` `MGV_GetParams_Events` (for the parameter id 70), at the rate the guest's event timer runs (no rate is claimed here, because no trace of the rate was retained; section 18.4 has the retained request rates): events reach `videod` and Smoke in batches | E (caller), U (rate) |

### 18.2 MSC and UST, and what the driver needs per field

**VGI1 (requests).** `srv_dma_setup` sets MSC, UST and the next-MSC to "none" (`0x7fffffffffffffff`) and the channel flag `0x2000` ("first interrupt"). `srv_dma_do_mscust`, on the first vertical: MSC = 0 if status bit 32 is 0, else 1 (and the same into the next-MSC); clears the flag; runs `_srv_vgi1_init_rate`. After that, per vertical: the step is the change of the **status field counter** (bits 47:33, 15-bit wrap); a step of 2 or more is a missed field (trig abort, status `0x4000`, error recovery). The MSC then advances by the step in mode 1, by `step >> 1` in modes 2 and 3, and by `(step >> 1) + 1` in modes 0 and 4 unless the field-order flag is 1. UST of that field = interrupt timestamp minus (status bits 26:16) x line period (63,556 ns or 64,000 ns). `srvGetMSCandUST` (0x6d67001e) returns the stored MSC, UST and next-MSC; "none" (all ones) until the first vertical. E.

**CC1 (field interrupt).** `srv_cc1_interrupt` acknowledges (CC indirect 38 bit 0), wakes `srv_fieldwait_sv`, and when the board flag `0x10` is clear **writes 1 to CC indirect 39 and reads CC indirect 44 bit 0 and CC indirect 45** to get a 9-bit line counter (bit 8 from 44). It converts the current UST to a field-start UST: UST minus line counter x line period (plus a fixed offset), then **adds to the board's field count (+8504) the number of field periods since the previous interrupt**, from the UST delta divided by 16,683,350 ns (525-line) or 20,000,000 ns (625-line), rounded to nearest, plus 1. So this path **does use real elapsed time**: an interval that is not the field period makes the count jump (a 2x period counts 2 fields per interrupt). It then posts type 10 or 11. E.

What the driver needs from the model, per field:

| Where | Value |
|---|---|
| VGI1 status, each field | bit 0 set; bit 32 alternating; bits 47:33 +1 exactly; bits 26:16 = the line number of the event (any value below the lines per field; zero only shifts the UST by up to one field); bit 5 on the vertical that starts a request; the end-of-DMA as its own interrupt (16.2) |
| CC1 field interrupt (GIO line 6) | one per field at the real period, so the UST delta rounds to one field; CC indirect 39 writable, CC 44 and 45 returning a small line number (not stuck at a stale value); CC 38 clearable; GAL indirect 25 bit 0 set when an external-trigger wake is wanted (18.1) |
| Intervals | the field period for the standard (16.683 ms or 20 ms). A longer interval is read as missed fields by the CC1 path, so the faithful period and a slowed guest cannot both be hidden by stretching it |

In the QEMU model CC indirect 44 and 45 and GAL indirect 25 are plain stored cells that nothing sets, so the CC1 line counter reads 0 and the external-trigger wait sleeps until the guest writes the bit (a model approximation, listed in the cold-read stamp).

The line counter at end-of-DMA only is **not** a problem for the UST maths: it is a multiplier on the line period, so zero is accepted, but it would be wrong by up to a field. The stall in the evidence is not explained by it.

### 18.3 What Smoke waits for (traced as far as it goes)

| Fact | Value | Grade |
|---|---|---|
| Wait loop | `ImpactVideoOut::WaitNextFrame` (0x10f3d350): `select` on the VL event descriptor with a 50 ms timeout, then `vlPending` and `vlNextEvent`. **The frame tick is VL event 11, which is `VLTransferComplete` and not a vertical-retrace event (sections 20.3 and 20.5)**: it increments a counter (this + 20), and a count equal to a limit held in the video object (+28) returns -1. Any other event type aborts with "failed due to event: <name>". A timeout with no event returns 0 (not an error, "try again") | E |
| Frame hand-over | `PutNextFrame` (0x10f3d6a0) gets a free buffer from the buffer ring, copies the frame, `vlDMBufferPutValid`s it and decrements the same counter; no free buffer is an error | E |
| Sync loop | `SyncWithFrameReference` (0x10f3d980), always on (the constructor sets the flag at +28 to 1), waits the same way for VL events (reason 11 is `VLTransferComplete`, reason 9 is `VLSequenceLost`; 20.5), calling a callback held at +24 with the count and acting on the value it returns; reasons 3, 5 and 7 are handled. Whether reason 10 (`VLControlChanged`) aborts (this row's first reading) or does nothing (20.5) is U: re-read the event switch at the head of `SyncWithFrameReference`. The callback's identity, and so the exact value it compares, was not recovered; the Smoke 5.0 product binary is not in the reverse-engineering roots (section 23 cuts it from `Smoke50.sw`), so the route is to read the callback at the `+24` slot of the video object where `SyncWithFrameReference` calls it | E (loop), U (callback) |
| MSC/UST | the video-out code in the Smoke binary has **no** call to `vlGetUSTMSCPair` or `vlGetFrontierMSC`. Its pacing is event counting, not an MSC or UST target | E (no references found in the video and VTR code ranges) |

So the preroll does not test a field-counter value or an MSC target that the model could fail to reach. It consumes event 11 ticks and frees ring buffers. Since the events come to Smoke via `mgv.so` from 18.1 (types 10 and 11 by the CC1 path, 12 to 15 by VGI1), a stuck preroll with only vertical events seen is consistent with: ticks arriving but the ring never freeing a slot, or the frame callback never returning the value the sync loop waits for. Both need a runtime look: log the free-ring count and the callback's return value at each event.

### 18.4 Is a late request rate a cause?

A frame request needs two fields (16.2; which request modes are frame requests is open, see 22.1), so at 59.94 fields/s 29.97 requests/s are needed. A figure of 25 requests a second (about 2.4 fields each) was reported from a model run; no retained trace gives that number, so it is not evidence here (U). The retained traces show a smaller rate: 147 requests in 10 s (14.7 a second, two fields each) at twice the field period, and, at the default period, 28 field-counter jumps of 2 or more in one run (3 of them before the driver stopped queueing at request 213; row T1 in Sources). Taking a rate below 29.97 a second as given, the driver is late: each late request lets a field pass with no data, the field counter then steps by 2 (the missed-field path: abort and requeue, 16.3), and `mgv` queues black for the empty slot. A guest that falls behind by even a few percent therefore produces the stuck-in-black behaviour, independent of the counters. I (mechanism), U (that the queueing of black is `mgv`'s underrun fill). Checks that settle it: count `srv_dma_post_errors`-type events (types 32 and 33) in the poll results; log the field-counter step per request (2 or more is the late case); log the 0x14 returns (types and counts) to see whether the type 11 events keep arriving while no request is queued.

### 18.5 The CSC table DMA

| Question | Answer | Grade |
|---|---|---|
| Must the HQ4 video DMA complete? | The driver needs only that the busy bit (graphics `0x20000` bit 12) reads clear within 200 polls. It does not check that data moved. The table matters only to whatever reads the CSC | E |
| Sequence in `srv_hq4_vdma` | writes graphics `0x11028` = `0x02000000`; `0x60018` = the control word; `0x81018` = the word with `0xc` in its low nibbles; `0x81000` = the 64-bit descriptor (physical buffer address in the low 48 bits plus control bits above); `0x81010` = the kick word (low bits `0x11`); then `_srv_hq4_wait_dma` | E |
| Read-back afterwards | none: no read of the table, the CSC, a DMA status or a completion counter. After the wait the buffer is freed (`kvpfree` in `srv_hq4_unsetup_vdma`) and the ioctl returns 0 or the wait's -1 | E |
| Wait failure | after 200 polls of the 0x1000 bit: sets bit 1 of the word at `0x81010`, logs through `srv_add_log` and `cmn_err`, returns -1 and `_srv_csc_load` returns 5 | E |

Not required for the preroll: a model that clears busy at once passes. It matters only if the model applies the CSC to the pixels.

## 19. Video input: VGI1 capture, and video in a window

Inputs: `srv.a`, `mgv.so`, `impact.so` of the original-6.5 "Octane Impact Video" overlay (the 6.5.13 build was not available), Smoke 5.0 and `libvl` from the Smoke 5.0 guest disk, by disassembly. Flame 7.6 is identical to Smoke in the input functions (10.9); Flame 8.3.4 was not re-read. Grades: E read in code, I reasoned, U unknown. **No trace of a capturing board exists. The capture values below come from code and from the playback trace, plus one model-run setup trace of Smoke 5.0 Input Clip with live video (the evidence folder `galileo-capture-20261121` in the durable store: `guest/channel-setup-trace-capture-build.txt` and `input-clip-run1/channel-setup-trace-head.txt`), which is a model's behaviour and not a board's.**

### 19.1 What selects capture

| Fact | Value | Grade |
|---|---|---|
| Setup ioctl | `0x6d670029` (`srvVgi1Setup`, 72-byte copy-in) per channel, `0x6d67002a` to undo. `mgv.so` issues it from the function that builds the request (it also issues a second `0x29` for the paired channel, channel + 1, with setup-word bit 13 set, when the request needs two channels) | E |
| Direction | bit 0 of the first word of the request ("flags"). **Set for playback** (the trace shows intenab `0x2f1b`, which is the set-bit value below). Clear for capture is **not supported**: the Input Clip live-video trace above writes setup words `0x9fff0020148c` (channel 2 `0x9fff0020348c`), stride `0xb40` and intenab `0x2f1b`, the set-bit value, in a session whose input was live video; the playback word is `0x9fff0080184c`. The two setup words differ at bits 6 and 7 (23:16 = `0x20` against `0x80`), 10 and 11, and 21 and 23 | E (code and traced words), U (what bit 0 means for capture; whether that session captured on the board's side is not shown by the trace) |
| What bit 0 changes in `srv_dma_setup` | set: initial channel status/interrupt base `0x2f0b`, channel state `0x2000`. Clear: base **`0x211`**, state **`0x2020`**. The base is written to the channel status register (to clear it) and, ORed with `0x10`, to intenab. So capture enables interrupts for bit 0 (vertical), bit 4 (trigger) and bit 9 (error) only | E |
| Other `mgv` use of bit 0 | when set, `mgv` allocates a 44-byte per-channel completion block with a semaphore after the ioctl; a request with bit 0 clear has none | E |
| Flags bits 1 and 2 | set: channel state `|= 0x40` and `|= 0x10000`; meaning not decoded | E (effect), U (meaning) |

So on the bit-0-clear path (not shown to be capture, and taken by no trace) completion is **not** signalled by the descriptor-boundary (bit 1) or end-of-DMA (bit 3) interrupts; the interrupt comes from the vertical (bit 0) and the driver reads the status, which still carries the other bits (section 16.1). Whether the hardware latches bits 1 and 3 into status with their interrupts disabled is not shown by the code. U; a read-only capture of the status register on a real board during a capture (22.2) would settle it. A model that honours whichever interrupt-enable image the guest writes, and reports the same status bits as playback, serves both paths.

### 19.2 The request fields

The 72-byte request, as the driver reads it (offsets in the request; `h`/`w` mean 16-bit):

| Offset | Meaning | Source | Grade |
|---|---|---|---|
| +0 | flags (19.1) | `srv_dma_setup` | E |
| +4 | channel number (0 or 1; register block `(channel & 1) + 1`, so `0x1000` / `0x2000`) | `srvVgi1Setup` | E |
| +8 | **setup word**, 64-bit; written as is to the channel's setup register after the driver ORs in bits 43:32 = `0xfff` and bit 44 | `srv_dma_setup` | E |
| +24 | **capture mode**, 0 to 4: 0 = line count is the sum of both field line counts (+54 and +58); 1 and 2 = field 0 count only; 3 = field 1 count only; 4 = field 0 count with the "rate x2" flag (`0x20` in the channel record). The mode is also stored (+120) and drives the MSC step (18.2) | `srvVgi1Setup` | E (arithmetic), I (names) |
| +28 | **stride**, 16-bit, written to the stride register (`+0x40`) | `srv_dma_setup` | E |
| +32, +36 | field-rate fraction: the driver computes `1,000,000 x (+36) / (+32)`, doubles it when the record has `0x20`, and stores the quotient and remainder per million as a rate | `srvVgi1Setup` | E (arithmetic), U (units) |
| +48, +50 | **hparam**: first value is the horizontal start, second the width, both in pixels | `srv_dma_h_params` | E |
| +52, +54, +56, +58 | **vparam**: field 0 first line, field 0 line count, field 1 first line, field 1 line count | `srv_dma_v_params` | E |
| +60, +64 | two 32-bit values copied to the channel record (+40, +44) | `srvVgi1Setup` | E (copy), U (use) |

Register encodings:

| Register | Encoding | Grade |
|---|---|---|
| hparam (`+0x20`) | bits 10:0 = start converted to clocks; bits 26:16 = width converted to clocks (`srv_dma_pixels2clocks`). Trace: `0x05a00110` = start 272, width 1440 clocks for a 720-pixel line (2 clocks per pixel) | E (code), E (trace match) |
| vparam (`+0x30`) | four 9-bit fields at bits 8:0, 24:16, 40:32, 56:48 = field 0 first line, field 0 lines, field 1 first line, field 1 lines. Trace: `0x00f30011_00f30011` = first line 17, 243 lines, twice | E (code), E (trace match) |
| stride (`+0x40`) | the 16-bit value; `mgv` computes it as width x `mgvvgi1PixelDepth(format)` | E |
| setup (`+0x00`) | bits 4:0 are the pixel-format code that `srv_dma_pixeldepth` turns into bytes per pixel; bit 45 is its second argument; `mgv` also writes bits 23:16 (`0x80` when setup bit 6 is set, else `0x20`) and clears bit 13 for the first channel. Trace `0x9fff0080184c` decomposes into the driver's `0xfff` and bit 44, `mgv`'s `0x80` in 23:16, and `0x184c` in the low half. The setup-word bits `mgv` exposes as VL controls, including bit 47, are decoded in 20.4; the meaning of the other bits is not | E (which code writes which bits), U (meaning of the undecoded bits) |

The playback trace and this decode agree field for field, so the open fields of section 14 close for hparam, vparam and stride. They remain open for the setup word.

### 19.3 Descriptors and cache handling

`srv_dma_req` (one routine for both directions) turns each page of the client buffer into a descriptor entry: a 64-bit value whose low 20 bits are the page's GIO DMA address shifted right by the page shift (14 in the trace), upper bits cleared, and the **last** entry with `0xf` in bits 35:32. It writes the array to host memory and does a cache operation on it (flags `0x29003`) unless `srv_coherency_war` is clear. Nothing in the driver distinguishes a write list from a read list. How the board learns the direction is not established (20.4). E for the driver, U for the board.

After a buffer completes, `_srv_dmrb_info` (called from `_srv_process_drb`) invalidates the CPU data cache over the buffer's pages (`dki_dcache_inval`, once per 16 KB page, both page lists when the record has `0x20`) when `srv_invalidate_war` is set, then builds a completion record and enqueues it to the client's FIFO (`dms_fifo_enq`). The record carries a UST taken from `nanotime` divided by 1000, the MSC, the request's start address plus offset and the buffer length. `dmBufferGetUSTMSCpair` in Smoke reads that pair for each captured frame. E (code), I (that the pair Smoke reads is this record).

### 19.4 Timing, status and interrupts for capture

The vertical-event machinery is the same as playback (sections 16 and 18): one vertical pulse per field, field counter +1 per pulse, bit 5 on the pulse that starts a request, MSC step by mode. Differences the code shows: a request with flags bit 0 clear gets interrupt base `0x211` (19.1; not shown to be capture), the record flag `0x20` (mode 4) doubles the computed rate, and the buffer is completed only after the board has written it, so the end-of-DMA must precede the next vertical as in 16.2. The driver does **not** check data content or line count after a capture; a truncated buffer is accepted. E for the code paths, I for "same state machine": I found no direction test in `srv_interrupt_check_loop` or `srv_dma_drb_intrs`, so I treat it as direction-blind. The trigger path (`srvTriggerSetup`, `0x6d67002b`; `srv_dma_setup_trigger`) is shared; its register effects were not re-read.

### 19.5 What `mgv.so` programs, in order

1. Path set-up allocates the `node_dig_video_in_1` / `_2` (or `_dl`) video-input node and the `node_mem_vgi_drn_1` / `_2` / `_dl` memory drain (the playback nodes are `node_mem_vgi_src_*` and `node_dig_video_out_*`). E (node names and kinds: drains have kind 2, sources kind 1).
2. Video-in resource: `MGV_SetParams_Vin` (ioctl `0x0f`, section 10.3), plus CSC (`0x07`, `0x18`; with the packing swap of 17.1), timing and board parameters as for output. E.
3. The vgi1 set-up function builds the 72-byte request from the node's controls (`capturetype`, `capturerate`, window size and origin, format, packing) and issues `0x29`; it checks the channel is free (`srvVgi1Setup: Nested call` otherwise). E.
4. The transfer thread (`mgvvgi1ManageTransfer`, runs under `schedctl` with `schedctl` arguments (1, 0, 35), which I read as a fixed priority) takes each client buffer request and, per request, issues `0x6d67003f` (queue an event: types 3 or 4 at the start, 28 or 29 at the end, selected by a flag in the transfer record, not decoded), then `0x6d670028` (`srvVgi1DMA`, which copies in a 32-byte descriptor of the buffer, maps its pages and queues the request). E (calls), U (event meanings).
5. Completion returns through `_srvDrbCallback`, which `mgv.so` turns into `vlDMBufferPutValid` and a VL event. E.

### 19.6 What Smoke calls for Input Clip

| Step | Call | Grade |
|---|---|---|
| Menu | Input Clip drives `VtrInputClipDivo` (0x10b7e4b0), which uses `DivoVideoCaptureSubSystemCreate`, `Start` and `Wait` (0x10f2e890, 0x10f2eae0, 0x10f2eaf0) and the `OctaneVideo*` helpers | E |
| Input set-up | `VideoOctaneSetInput` (0x10f32bf0) converts the DL timing, format, precision, field dominance, packing and colour space to VL values, calls `VideoOctaneVideoInput(1)`, and issues `vlSetControl`/`vlGetControl` | E |
| Capture path | `OctaneVideoIn::OctaneVideoIn` (0x10f3a8c0): an `OctaneVideo` object with source node `VL_VIDEO`, drain node kind 3 (the memory drain), a colour-space node, then `vlSetupPaths(..., VL_SHARE, VL_SHARE)` and `vlSelectEvents` with mask `0xffffc7ff` (bits 11 to 13, the vertical-retrace events, off). The CSC controls use the input-side values (17.1). Ring buffer from `CreateAndRegisterRingBuffer` | E |
| Frame loop | `DivoVideoCaptureSubSystemWait` calls `vlNextEvent`, `vlDMBufferGetValid` and `dmBufferGetUSTMSCpair`, and `VideoSaveLastTransferTime(USTMSCpair)`; `ImpactVideoIn::WaitNextFrame` (0x10f3c5e0) treats VL event 11 as a frame tick and any other reason as an error (-1). Event 11 is `VLTransferComplete`, and the mask clears only the three vertical-retrace events, so there is no conflict (section 20.3). | E (calls), U (event delivery) |

### 19.7 Video in a window (question b)

| Question | Answer | Grade |
|---|---|---|
| Which path does a screen preview use? | Neither VGI1 to memory nor the texture loader. Smoke's live input is `VideoOctaneVideoInput` (0x10f33dc0): source `VL_VIDEO`, a **screen drain** (node kind 4 in that call), `CreateXWinForScreenDrn` with the X window id from `XGraphicsXWindowID`, `MapXWinForScreenDrn`, `BeginTransfer(0)` | E (calls), I (kind 4 = screen) |
| What `mgv.so` does for it | the drain nodes are `node_scrn_drn_a`, `_b`, `_c` (kind 2). `MGV_SetParams_Screen` issues ioctl `0x03` (`srvSetWin`), implemented in `srv_window.o` (`_srv_enab_win`, `srv_win_tb` for top and bottom, `srv_win_lr` for left and right, `srv_win_ops`, AB-block bits through `srv_singlebit`). The "Graphics Window A/B/C" strings name the windows. This is the board's hardware video overlay: no DMA, no TMI, no VGI1 channel, no host copy | E (call chain), I (hardware overlay meaning), U (register-level decode of `srvSetWin`) |
| Where the texture loader is used | `node_tex` and `node_tex_dl` (drains with TMI controls `tmi_type`, `tmi_round_mode`, `tmi_dominance_field`, `tmi_in_link`, `tmi_autoswap_mode`, `capturetype`, `capturerate`): `MGV_SetParams_Tex` issues `0x26` (`srvSetTMICtl`); `srvVidTextureXfer` calls `MgrasVidTextureXferStart` and `Done` in the graphics driver. That is the video-to-texture path for texture nodes; Smoke's preview does not use it | E |
| The `0x6d670016` request | in `srv` the number `0x16` is `srvKeyerRead` (10.3). If the gr4 notes place a texture loader on `0x6d670016`, that request is the graphics driver's, not `srv`'s; I could not read those notes from here | U |
| Flame | Flame 7.6's `VideoOctaneVideoInput` and `VideoOctaneSetInput` are identical to Smoke 5.0 (10.9), so the same screen-drain preview. Flame/Flint 8.3.4's `VideoOctaneSetInput` differs (extra filter and `VideoOctaneVideoOutput(1)` calls) but not in the VL calls named above | E (7.6), I (8.3.4) |

For a model: a live preview needs the window registers and the video-input path (DV-in, CC1 timing) but no VGI1 channel traffic. The capture to a clip needs a VGI1 write channel and per-field vertical interrupts. Both can be active at once (Smoke sets up the preview first, then the capture path).

## 20. The window registers, the setup-word bits and the VL event numbering

Same inputs as section 19 (original-6.5 overlay `srv.a` and `mgv.so`; `videod`, `libvl` and Smoke 5.0 from the guest disk). Grades: E read in code or data, I reasoned, U unknown. **The window path is decoded to the register, units and call level; the per-window control bits are decoded in section 21.**

### 20.1 The window request and where the registers live

| Fact | Value | Grade |
|---|---|---|
| Request | ioctl `0x6d670003` (`srvSetWin`), a 64-byte structure; `0x04` (`srvGetWin`) returns it. Both call `srv_win_ops(board, request, set)` | E |
| Producer | `MGV_SetParams_Screen` (parameter id 30 on the screen drain) issues the ioctl; `mgvSetWin` builds the structure after `mgvConstrainWindow`, which clamps the rectangle: horizontal 0 to **1279**, vertical 0 to **1023** (`srv_win_ops` also writes the limit 1023), keeping a 12-line and 44-pixel margin from the neighbouring windows | E |
| Fields | +0 window number 0, 1 or 2 (A, B, C); +4 mode 0 to 5; +12 left; +16 right; +20 top; +24 bottom; +28 an offset `mgvConstrainWindow` computes; +32 zoom and decimation word (low nibble zoom, next nibble decimation, both set is an error "Cannot set both zoom and decimation"); +36, +40, +48, +52, +56 values for window control bits; +60 **flags: which fields are valid** (0x1 mode, 0x2 and 0x40 offsets, 0x4 left, 0x8 right, 0x10 top, 0x20 bottom, 0x80 zoom/decimation, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000 control bits, 0x400 also triggers `_srv_enab_win`) | E (offsets and flags), I (names) |
| Blocks | **CC indirect registers** (`srv_ccind`: index at direct 1, data at direct 2 of the CC block, DCB window `+0x73000`) hold the edges; **AB indirect registers** (`srv_abint`) hold the fine X bits and the window control bits. `srv_window.o` touches no other block: its only external calls are `srv_ccind`, `srv_ccdir`, `srv_abint`, `srv_singlebit` and `cmn_err`. There is no VC3 or XMAP access | E |
| Errors | "Invalid window", "Invalid window mode", "video inputs to windows B and C incompatible", "Digital out <> in", "Invalid zoom factor", "Invalid decimation factor" | E |

### 20.2 The edge registers (units and origin)

The window table in `srv_window.o` (120 bytes per window, `.data`) names the registers. For windows A, B and C:

| Edge | Register (A / B / C) | Encoding | Grade |
|---|---|---|---|
| left | CC `0x08` / `0x10` / `0x18` | 8-bit **coarse** value | E |
| right | CC `0x09` / `0x11` / `0x19` | 8-bit coarse value | E |
| left, right fine | AB `0x04` / `0x14` / `0x24`: bits 2:0 left, bits 5:3 right | remainder 0 to 4 | E |
| top and bottom, high bits | CC `0x0a` / `0x12` / `0x1a`: bits 1:0 = top bits 9:8, bits 3:2 = bottom bits 9:8 | | E |
| top, low 8 bits | CC `0x0b` / `0x13` / `0x1b` | | E |
| bottom, low 8 bits | CC `0x0c` / `0x14` / `0x1c` | | E |
| vertical start offset | CC `0x0d`, `0x0e` / `0x15`, `0x16` / `0x1d`, `0x1e`, written from the +28 value on flag `0x40` | bit 8, then the low 8 bits (21.4) | E (writes), I (meaning) |

So the horizontal edge is `5 x coarse + fine` (`srv_win_lr` divides the request value by 5 and keeps the remainder in the AB register), a value that fits the 0 to 1279 range; top and bottom are 10-bit line numbers (0 to 1023). The units are **graphics-screen pixels and lines** of the 1280 x 1024 raster, because those are the limits `mgvConstrainWindow` enforces and `mgv` takes the rectangle from the X window geometry. The origin is therefore the screen's top-left (the limits start at 0); I did not find an explicit sign or flip. I for origin, E for the rest.

### 20.3 Compositing, key source and the X window

| Question | Answer | Grade |
|---|---|---|
| What composites the overlay | the CC and AB blocks on the video board: the window enable and mode bits are `srv_singlebit` ids `0x84` to `0x8b` (window A, AB registers 5 to 7), `0x93` to `0x9a` (B, AB 21 to 23) and `0xa2` to `0xa6` (C, AB 37 and 38), plus the decimation registers (AB 7 and `0x17`, ids `0x8c` and `0x9b`), the offset registers and the fine-edge registers (AB 0 to 4, 16 to 20 and 32 to 36; 20.2 and 21.5). The code does not touch the graphics board's XMAP or VC3 | E (which registers), U (what each bit means) |
| Key source | **window rectangle**: the edges above are the only geometry the path writes. `srvKeyerWrite` (ioctl `0x15`) is a separate effect: one CC register (index 50) and four enable bits (ids 90 to 93), refused with "Digital out <> in" on mismatched I/O; `srv_win_ops` calls neither it nor any chroma or alpha register | E |
| What the X window maps to | the screen-drain control's origin and size, which Smoke sets from the window's geometry (`CreateXWinForScreenDrn`, `MapXWinForScreenDrn`), after clamping to the raster; one drain node per window (`node_scrn_drn_a`, `_b`, `_c`) | E (path), I (that the X origin is the screen origin) |
| What a model needs | for each active window, the six values (left, right, top, bottom, mode, enable) from CC `0x08` to `0x0c` (A), `0x10` to `0x14` (B) and `0x18` to `0x1c` (C) and AB `0x04`, `0x14`, `0x24`, assembled as in 20.2, and the window-enable bit; then replace that screen rectangle of the graphics output with the video-input picture (scaled by the zoom or decimation fraction of 21.3; the enable bit is in 21.2). B and C cannot take different video inputs | E (registers, enable bit, fraction encoding), I (the hardware scale factor) |

### 20.4 The setup-word bits (section 19.2)

`mgv.so` exposes some bits as VL controls; their getters read the bit straight from the word (the 64-bit value at request +8), so the mapping is exact:

| Setup-word bit | VL control (id) | Values | Node group | Grade |
|---|---|---|---|---|
| 4:0 | pixel-format code from the packing | `mgvvgi1PixelDepth` and the table at `mgvPixelSize` turn it and bit 45 into bytes per pixel | both | E |
| 5 | `vgi_outputblank` (`0x4d47004b`) | 0 `yuva`, 1 `rgba` (blanking colour space) | playback | E |
| 6 | field dominance | `dominance_field` (`0x4d470024`): 0 `vgi_dom_f1`, 1 `vgi_dom_f2`; bit 6 also selects the `0x80` or `0x20` that `mgv` writes into bits 23:16 | both | I (bit to control link from the 23:16 test, not from a getter) |
| 14 | `vgi_inputround` (`0x4d470047`) | 0 off, 1 on | capture | E |
| 15 | `vgi_outputexpand` (`0x4d470048`) | 0 off, 1 on | playback | E |
| 46 | `vgi_roundtype` (`0x4d470049`) | 0 `simple`, 1 `dynamic` | capture | E |
| 47 | `vgi_dynroundmode` (`0x4d47004a`) | 0 `repeat`, 1 `free` | capture | E |
| 45 | second argument of the pixel-depth function | selects the packed-24-bit variant for some codes | both | I |
| 43:32, 44 | forced by `srv_dma_setup` (`0xfff`, 1) | | both | E |
| 23:16 | `mgv`: `0x80` when bit 6 is set, else `0x20` | | both | E |
| 11 | set by the format function in one packing case | | | E (set), U (meaning) |
| 48, 49 | set by the format function when a node size field is above 256 (bit 48) or above 512 (bit 49) | | | E (set), U (meaning) |

So in the playback trace word `0x9fff0080184c`, **bit 47 is `vgi_dynroundmode` = free**, a capture-side control that the playback word nevertheless carries (the word's default has it set; playback ignores it). I (that the playback word's value is default, not a choice). The remaining low bits `0x4c` (code 12, bit 6) and bit 11 follow the format and field dominance; bit 12 has no store that sets it in the 6.5.30 n32 `mgv.so` or in `srv.a` (searched every store that builds the word and every immediate with that bit), yet the observed word carries it (U; the likely supplier is a default in the node data outside both objects, for example the video library's node defaults or the guest's Smoke, which could not be read because the overlay objects are not held in the reverse-engineering roots; the route is a search of those defaults for a setup word with bit 12 set). Each control also exposes `vgi_errorrestart` (`0x4d47004c`) and `bufferquantum` (`0x4d47004d`) outside the word.

Searched in `srv.a` and the n32 `mgv.so` (6.5.30; the 32-bit-ABI `mgv.so`, a separate o32 build and not a copy of the n32 one, was not searched for these stores). Software reads only bits 4:0 (pixel code), 6 (sets the `0x80` channel flag) and 45 (packed-24 variant, read in `srvVgi1DMA` and in `srv_dma_h_params`); every other bit reaches the board unread. Software writes:

| Bits | Writer | Grade |
|---|---|---|
| 4:0, 45, 11, 10, 48, 49 | the format routine (`mgvvgi1PixelDepth` range): code from the packing, bit 45 as above, bits 10 and 11 in two packing cases, bit 48 when the node size field exceeds 256, bit 49 in one further size case | E (writes), U (meaning of 10, 11, 48, 49) |
| 5, 14, 15, 46, 47 | the output-blank, input-round, output-expand, round-type and free-round controls | E |
| 6 and 7 | exactly one is set, chosen by a two-valued control (bit 6 set clears 7; the other value sets 7 and clears 6); the trace has bit 6 set | E (writes), I (that it is field dominance) |
| 13 | cleared for the first channel of a request, set for the second channel of a paired set-up | E |
| 23:16 | `0xa0` in one mode, else a byte returned by a helper chosen by bit 6 (`0x80` in the trace) | E (flow), U (what the helper computes) |
| 43:32, 44 | `srv_dma_setup` (`0xfff`, 1) | E |
| none found | 8, 9, 12, 16 to 22 other than the byte above, 50 to 63 | E (absence in the two objects), U (meaning) |

**Direction and pixel depth.** The transfer direction reaches the driver only as bit 0 of the request flags (19.1), which picks the interrupt-enable base and the channel state. In `srv.a` and the 6.5.30 n32 `mgv.so` (the only objects searched) no code writes a dedicated direction bit into the setup word: the writers are the ones tabulated above (**established** for those two objects). So no direction bit is known, and which of the format bits 10 and 11, the field-dominance pair 6 and 7 or the byte in 23:16 it uses to tell a read from a write is **unknown** (route: the VGI1 documentation, or a capture of the setup word in each direction on a board). A model that reads a particular setup bit as the direction is choosing, not following this page. The stride is the width times the bytes per pixel that the format code gives (19.2); the playback trace has stride `0xb40` (2880) for a 720-pixel line (hparam `0x5a0` clocks at two clocks a pixel), so code 12 with bit 45 clear is 4 bytes a pixel (**established**: `mgvvgi1PixelDepth`, n32 0x42dda0, read in full, returns 4 bytes for format code 12 whatever its second argument is. Its table gives 2 for codes 0 and 2; 4 for codes 1, 3, 12, 14, 21 and 23; 8 for codes 13 and 15; for codes 4 and 6, 3 with the second argument non-zero and 4 with it zero; for codes 5 and 7, 4 with it non-zero and 8 with it zero; every other code below 24 and every code above reaches an error call. The 32-bit build has the same shape and the same 3, 4 and 8 results (its table was not compared entry by entry). `mgvPixelSize` is a separate table the depth routine does not read). What the board then stores per pixel is **unknown**.

The route that settles bits with no writer and no meaning is the VGI1 chip documentation or a capture of the board's reaction to each bit. Request flag bits 1 and 2 (19.1): `srv_dma_setup` turns them into channel state `0x40` and `0x10000`. Both state bits are read later: `0x10000` by `srv_dma_start_dma`, together with a request-block flag, in a branch before it translates the descriptor address through the GIO DMA map; `0x40` is tested, together with `0x800000`, in the request-completion handler `srv_dma_drb_intrs`. What the flags mean to the board is U; neither branch was decoded further.

### 20.5 VL event numbering: the tension is a numbering offset, not a mask polarity

| Fact | Value | Grade |
|---|---|---|
| Wire type and `reason` | the event's first byte is the wire type; `libvl` stores it unchanged as `VLEvent.reason` (`_vlEatData`, `andi 0x7f`). Wire types 0 and 1 are the reply and error codes, so events start at **2** | E |
| Name table | `vlEventToName(n)` indexes a 25-entry table whose first two entries are `null`: reason 2 = `VLStreamBusy`, 3 `VLStreamPreempted`, 4 `VLAdvanceMissed`, 5 `VLStreamAvailable`, 6 `VLSyncLost`, 7 `VLStreamStarted`, 8 `VLStreamStopped`, 9 `VLSequenceLost`, 10 `VLControlChanged`, **11 `VLTransferComplete`**, 12 `VLTransferFailed`, **13 `VLEvenVerticalRetrace`, 14 `VLOddVerticalRetrace`, 15 `VLFrameVerticalRetrace`**, 16 `VLDeviceEvent`, 17 `VLDefaultSource`, 18 `VLControlRangeChanged`, 19 `VLControlPreempted`, 20 `VLControlAvailable`, 21 `VLDefaultDrain`, 22 `VLStreamChanged`, 23 `VLTransferError`, 24 `VLInvalidControl` | E |
| Mask polarity | an **include** mask: `videod`'s `PathEventNotify` delivers an event only if `mask & (1 << (type - 2))` is non-zero (`vlCheckEvent` in `libvl` does the same test). Mask bit n selects reason n + 2 | E |
| Smoke's mask | `0xffffc7ff` clears bits 11, 12 and 13, i.e. reasons 13, 14 and 15, **the three vertical-retrace events**, and keeps `TransferComplete` | E |

So `ImpactVideoOut/In::WaitNextFrame` counts `VLTransferComplete` (reason 11): one per finished buffer transfer, not one per field. Consequences for the preroll stall: the frame tick comes from request completion in `mgv` (`vlDMBufferPutValid` and the transfer-complete event), which needs end-of-DMA from the model for every request; field-rate vertical events are filtered out by Smoke's own mask. `SyncWithFrameReference` also reacts to reason 9 (`VLSequenceLost`, counted as a lost frame and allowed), 7 (`VLStreamStarted`) and 10 (`VLControlChanged`) as no-ops, and to 3 (`VLStreamPreempted`) and 5 (`VLStreamAvailable`) by calling the video object's handlers. Everything else aborts with "failed due to event". `videod` special-cases wire type 11 in `PathEventNotify` (transfer complete): it consults the path's owner record before queueing, and drops legacy clients' `TransferComplete` and vertical-retrace events (the `0x3a00` filter in `WriteEventsToClient`). E.

## 21. The per-window control bits, zoom and decimation, and the offset registers

Same inputs as section 20 (`srv.a` `srv_window.o`, `mgv.so` `mgvsdValueChangedCallback` and the offset routine beside `mgvConstrainWindow`, original-6.5 overlay build). Grades: E read in code, I reasoned, U unknown. The table in `srv_window.o` has 120 bytes per window; the byte offsets below are offsets into that record, and `srv_singlebit` ids are the numbers of the bit table (srv-register-map section 2).

### 21.1 Which VL control sets which request field

The screen-drain node has nine controls (control table at the node's list, names read from the `mgv.so` data): `freeze` (VL id 0x12), `showgfx` (`0x4d470080`), `deinterlace` (`0x4d47003c`), `window` (8), `origin` (2), `size` (4), `zoom` (0x2c), `offset` (3) and `alpha_not_pixel` (`0x4d470025`). Their callback is `mgvsdValueChangedCallback`; it keeps the 64-byte request inside the drain's state (request = state + 36) and sets bits in the request's valid-field flags (+60):

| VL control | Request field | Flag | Applied by `srv_win_ops` as | Default | Grade |
|---|---|---|---|---|---|
| `showgfx` | +44 := 0 when the value is non-zero, 1 when it is 0 | 0x400 | writes the **enable bit** with the value of +44 (21.2) | the state starts with +60 = 7100 (0x1bbc, the decimal constant in `mgv.so`): bits 0x4, 0x8, 0x10, 0x20, 0x80, 0x100, 0x200, 0x800, 0x1000 set, so the four edges, zoom or decimation, both offsets, the offset-enable and freeze are written at first set-up; 0x400 (enable) is clear until `showgfx` changes; `showgfx` starts 0 (video shown) | E |
| `deinterlace` | +56 := value | 0x2000 | writes the **deinterlace bit** (21.2) | 0 | E |
| `freeze` | +52 := (value != 0) | 0x1000 | writes the **freeze bit** | 0 | E |
| `origin`, `size`, `window` | left, right, top, bottom (+12, +16, +20, +24), clamped to 1280 x 1024 | 0x4, 0x8, 0x10, 0x20 (0x28 or 0x14 together) | the edge registers of section 20.2 | from the board's input size | E |
| `zoom` | +32 := (N - 1) + ((D - 1) << 4) for the fraction N/D, after the fraction is reduced so that N or D is 1 | 0x80 | the zoom or decimation field (21.3) | 0 (1:1) | E |
| `offset` | +36 (x) and +40 (y), each clamped at -512 and -256, and +48 := 1 | 0x100, 0x200, 0x800 | the offset registers and the **offset-enable bit** (21.2) | 0 | E |
| `alpha_not_pixel` | none: the callback accepts the value and sets no flag | none | nothing; **no key-source bit is written by the window path** | | E |

After a `zoom` change the callback recomputes the rectangle (new size = source size x N / D, clamped to 1280 x 1024), zeroes the offsets and sets flags 0xb00 (offset registers and offset-enable); after any change that touches top, bottom, zoom or the y offset it runs the offset routine of 21.4 and sets 0x40. The request +8 (flag 0x2) has no producer in this callback (U); `srv_win_ops` writes it to a CC register (A: CC indirect 1, B and C: CC indirect 3). E for the write, U for the meaning.

### 21.2 The per-window bits (A / B / C)

All are AB-block single-bit ids written through `srv_singlebit` (AB address high byte at direct 4, low byte at direct 3, data at direct 1 or 2, section 2.2). A and B are laid out alike; C lacks some slots.

| Record offset | A / B / C id | Location | Name (from the code that writes it) | Set from | Grade |
|---|---|---|---|---|---|
| 60 | 0x84 / 0x93 / 0xa2 | AB 5 / 21 / 37, bit 0 | **window enable** | flag 0x400 through `_srv_enab_win` with the value of +44; `showgfx` = 0 gives 1 (enabled) | E |
| 64 | 0x85 / 0x94 / 0xa3 | bit 1 | **deinterlace** (frame as against field display of the window) | flag 0x2000 (`deinterlace`); also forced to 1 when the zoom word is 0, and, for B and C, when a zoom is set and the bit at record offset 92 is already 1 | E (writes), I (meaning from the control name) |
| 68 | 0x86 / 0x95 / 0xa4 | bit 2 | **offset enable** | written 1 with flags 0x100 and 0x200, and with the value of +48 for 0x800 | E (writes), I (name) |
| 72 | 0x87 / 0x96 / 0xa5 | bits 5:3 (3 bits) | **zoom factor field** | flag 0x80 (21.3) | E |
| 76 | 0x88 / 0x97 / - | bit 6 | part of the source mode (read when mode 5 is selected) | the mode in +4 (flag 0x1) | I |
| 80 | 0x89 / - / - | bit 7 (A only) | no writer in the window path; SET_CONFIG (`_srvconfig`, [register map](srv-register-map.md) section 4) writes it 1 and then 0 | | E (writes), U (meaning) |
| 84 | 0x8a / 0x98 / 0xa6 | AB 6 / 22 / 38, bit 0 | **freeze** (hold the window picture); the enable code toggles it as a latch around a field wait | flag 0x1000 (`freeze`) | E (writes), I (name) |
| 88 | 0x8b / 0x99 / - | bit 1 | source mode bit (written in every mode change) | +4 | I |
| 92 | - / 0x9a / - | AB 22 bit 2 (B only) | read by the zoom path; if set the deinterlace bit is forced on | | E (read), U (meaning) |

**The window enable bit is therefore AB register 5 bit 0 (window A), AB 21 bit 0 (B), AB 37 bit 0 (C).** `_srv_enab_win` writes it (request +44), and for B and C also runs the latch sequence: `_srv_enableB` / `_srv_enableBC` write CC indirect 2 = 0x19 then 0x99 and CC indirect 4 = 0x08 then 0x88 around a wait for the next field (`srv_field_wait`) while toggling the freeze latch (ids 152 and 166). So enabling B or C takes effect at a field boundary. E for the sequence, I for "latch".

Source and field-mode bits: the request's mode (+4, 0 to 7) is applied through literal ids, not the table: decimal ids 84 to 86 (CC indirect 54 bits 2:0, CC 54 bits 6:4 and CC 55 bits 2:0), 0x88, 0x8b/0x99 and 0xd2/0xd3 (GAL indirect 7 bits 0 and 4); `_srv_compat_inputs` reads ids 90 and 91 (CC indirect 57, bits 2:0 and 6:4) and rejects a B/C input pair it calls incompatible. These are the input-mux selects; I did not map each mode value to a source. U.

### 21.3 Zoom and decimation

The word at request +32 holds the nibbles of a VL fraction N/D: low nibble = N - 1 (zoom), next nibble = D - 1 (decimation). `mgv` reduces the fraction so that one side is 1, so a window is either enlarged by an integer or reduced by an integer.

| Word | Meaning | Written to | Grade |
|---|---|---|---|
| 0x00 | 1:1; deinterlace bit forced to 1; both fields cleared | zoom field := 0 (AB 5/21/37 bits 5:3), decimation register := 0 | E |
| 0x01 to 0x06 (low nibble) | zoom by N = nibble + 1, **2x to 7x** | zoom field := nibble; decimation register := 0 | E |
| 0x10 to 0x70 (next nibble) | decimation by D = nibble + 1, **1/2 to 1/8** | zoom field := 0; decimation register := nibble (AB 7 for A; 0x17 for B; the window table lists 0x17 for C as well, so a decimation on window C writes B's register: C's own would sit at 0x27, which `srv_abint` refuses because its index limit is 38; whether the hardware has a C decimation register is U: the shipped driver cannot reach index 0x27, so only the VGI1 chip documentation (not held) or a read of AB indirect register 0x27 on a board would settle it) | E (table, limit), U (hardware) |
| both nibbles non-zero | rejected with "Cannot set both zoom and decimation" (EINVAL); a nibble outside 1 to 6 (zoom) or 1 to 7 (decimation) gives "Invalid zoom factor" or "Invalid decimation factor" | | E |

The scale factors follow from `mgvsdValueChangedCallback`: the control getter returns (low nibble + 1) as the numerator and (next nibble + 1) as the denominator, and the zoom setter stores N - 1 and D - 1. Whether the hardware field value n means a factor of n + 1 is the driver's convention; the code never states the hardware factor, so the factor itself is I. **The edges do not change in `srv`**: left, right, top and bottom stay screen rectangle edges, and `mgv` has already scaled the rectangle (source size x N / D) before they are written.

### 21.4 CC registers 0x0d/0x0e, 0x15/0x16, 0x1d/0x1e

These hold the request's +28 value, a **9-bit vertical offset in video lines**: bit 8 goes to CC 0x0d (A), 0x15 (B) or 0x1d (C), and the low 8 bits to CC 0x0e, 0x16 or 0x1e. They are written when flag 0x40 is set (`srv_win_ops`, E). `mgv` computes the value in the routine beside `mgvConstrainWindow` (E, as a formula):

`offset = y_offset(+40) + K x (1 + 1/Z) - C x (R / F)`, truncated to an integer

with Z = N from the zoom word (the low nibble + 1; a value of 0 or less is refused with a message), C = (top + bottom) / 2 of the window in screen lines, F a single-precision value held in the input record (+208), and (K, R) = (131.25, 15.734) for the NTSC-family standards (record value 0 or 2) or (156.25, 15.625) for the PAL-family ones (1 or 3). R matches the line rate in kHz of each family. The result moves the picture start so that a zoomed window stays centred on the same source lines. I for the meaning (vertical start line of the displayed source, in lines), E for the formula and constants.

F is set when the controls change, from the one-byte refresh code the graphics driver reports (the byte at +42 of the board info in 8.2): code 50 gives 53.25, code 60 gives 63.9, code 72 gives 76.68, and any other code gives 63.9 (E, from the constants and branches in `mgv.so`; the record's +208 is the only place it is stored). Each value is the code times 1.065 (50, 60 and 72 give 53.25, 63.9 and 76.68), which is the line rate in kHz of a 1065-line frame at that refresh rate. So I read F as the graphics raster's line frequency and C x (R / F) as the window centre converted from graphics lines to video lines. K is a quarter of the video frame's line count (525 / 4 and 625 / 4). The origin of both line counts is their first line (screen line 0 is the top of the raster, since the clamps start at 0; the video count starts at the frame's first line, I) and no sign flip is applied. I for the meaning of F and the origins, E for the values.

So a model that positions the preview needs: the six edges (section 20), the enable bit, the zoom or decimation fraction (21.3), the signed x and y offsets (the AB pairs of 21.5) and this vertical start offset.

### 21.5 The offset registers (`origin` and `offset` controls)

The x offset (+36, flag 0x100) is written as a high part (`value >> 8`) and a low byte into the AB pair (high, low) = (0, 1) for A, (0x10, 0x11) for B and (0x20, 0x21) for C. The y offset (+40, flag 0x200) goes to (2, 3) for A, (0x12, 0x13) for B and (0x22, 0x23) for C. The code stores the arithmetic shift `value >> 8` in the first register of each pair and the low byte in the second, so the offset is split as high part then low byte for every window. The bit table agrees for the x pairs and for A's y pair in ids 126 to 129 (and 141 to 144, 156 to 159 for B and C): the high register carries a 2-bit field (mask 0x03) and the low register 8 bits, which makes the offset a 10-bit field. A second group of ids (167 and 169 to 171) overlaps the same registers with other masks (126/169, 127/167, 128/171, 129/170: AB 1 and AB 2 eight bits, AB 3 three bits in the second group against AB 1 and AB 3 eight bits and AB 0 and AB 2 two bits in the first); those do not match any window code path, so the "agrees" above holds for the first group only, and the second group is a table entry nothing in the window code uses (see the overlap list in [the register map](srv-register-map.md) section 2). Offsets are signed: x clamps at -512 and y at -256 (the `offset` setter), and the shift is arithmetic, so a negative offset gives a negative high part. That the 10 bits are two's complement is I (the -512 clamp is exactly the 10-bit signed minimum). E for the registers and the split, I for the sign encoding.

## 22. Capture cadence: end-of-DMA against the next start, requests in flight, and what Smoke counts as dropped

Inputs: `srv.a` (`srv_interrupt_check_loop`, `srv_dma_drb_intrs`, `srv_dma_next_dma`, `srv_dma_next_drb`, `srv_dma_start_dma`, `srv_dma_req`), the Smoke 5.0 binary (`DivoVideoCaptureSubSystemWait`, `VtrInputClipDivo`), original-6.5 overlay build, by disassembly. Grades: E read in code, I reasoned, U unknown. This corrects the state table of 16.2 where noted.

### 22.1 Can end-of-DMA and the next request's first vertical coincide?

No. The state machine, re-read instruction by instruction (counter C at channel +464 counts starts seen, flag F at +468 means "a request is in flight"; section 16.2 reads +472 and +476 in the 6.5.30 build and this section the original-6.5 build, which differ in size and were not compared; `s` is the status masked with `0x2b`):

| State | Event | Result | Grade |
|---|---|---|---|
| any | bit 1 | cleared from `s` when F = 0; with F = 1 and nothing else, an error | E |
| C = 0, F = 0 | vertical with bit 5 (`0x21`) | C = 1 | E |
| C = 0, F = 0 | end-of-DMA | error (EOD with no start) | E |
| C >= 1, F = 0 | end-of-DMA (even together with a vertical) | consumed first: C = C - 1; then the rest of `s` is processed again | E |
| C >= 1, F = 0 | vertical, no EOD | **F = 1**; and if bit 5 is set, also C = C + 1 (so `0x21` here gives C + 1 and F = 1; 16.2 said F only changed on a plain vertical) | E |
| F = 1 | **any vertical, with or without EOD** | **error** | E |
| F = 1 | end-of-DMA alone | F = 0, C = C - 1; remaining bits processed with F = 0 | E |
| F = 1 | anything else (bit 1 or bit 5 without EOD) | error | E |

So for a two-vertical (frame) request: `0x21` (C = 1), `0x01` (F = 1), then a **separate** end-of-DMA interrupt (F = 0, C = 0), and only then the next request's `0x21`. The next request's first vertical can fall on **the very next field** after the second vertical, as long as the end-of-DMA has been delivered, as its own interrupt and with its status read, before that vertical. If end-of-DMA and the vertical are pending together (one status read of `0x29`/`0x09`) the driver sees a vertical with F = 1 and aborts the request. Hence the cadence is **two fields per frame request**: verticals at fields n and n+1, end-of-DMA between field n+1's vertical and field n+2's vertical, next request's `0x21` at field n+2. A model that raises end-of-DMA at (or just after) the field n+2 boundary, or that waits one field after end-of-DMA before it will start the next request, produces three fields per request. Which modes are one-field is read from 19.2: modes 1 to 3 take one field's line count, mode 0 the sum of both. The QEMU manual page records, from the 6.5.13f kernel, an expected end count of 1 that doubles for modes 0 and 4, which this section has not re-read (`srv.a` is held, section 4), so whether a mode 4 request spans two fields is **unknown**; settled by reading the `+112` initialisation in `srv_dma_setup`. For a one-field request (capture modes 1 to 3) F never becomes 1: `0x21` then a separate end-of-DMA per field, and the next `0x21` on the following field. E for the rules, I for how much margin the guest interrupt latency needs: it is not measured. The delay between the second vertical and end-of-DMA that a guest tolerates is not a hardware figure. What would settle the real margin is a timestamped capture on an Octane with the option of the end-of-DMA interrupt against the field's vertical (or the VGI1 chip documentation); neither is held.

### 22.2 How many requests are in flight, and what the driver writes

| Fact | Value | Grade |
|---|---|---|
| Queue | each `srv_dma_req` appends a request block to the channel's list (`srv_dma_drb_to_reqqueue`); no limit short of the client's buffers | E |
| First request | `srv_dma_req` sets the current-request pointer (+160) when it was empty and sets channel flag `0x1`; the **next vertical interrupt** sees the flag, runs the rate set-up, calls `srv_dma_next_dma` and clears the flag | E |
| Programming a request | `srv_dma_next_dma` -> `srv_dma_next_drb` (advance the current pointer) -> `srv_dma_start_dma`, which writes **two 64-bit registers of the channel**: `dataaddr` (`+0x1210` or `+0x2210`; the offset into the first page, plus the per-buffer value at +0x6c or +0x68 of the driver's own request block (the DRB of section 2.5, which `srv_dma_req` builds from the ioctl request; it is not the 72-byte ioctl request of 19.2, which ends before those offsets)) and `descaddr` (`+0x1220` or `+0x2220`; the descriptor page's DMA address in bits 39:0, with bit 48 set when the request is not in count mode). It writes **no `trig`**; `trig` is touched only for triggered requests and on aborts | E |
| When the next request is programmed | in the handler for status **bit 1** (descriptor boundary: `srv_dma_next_dma` at the `status & 2` test, before the EOD test) and in the first-vertical flag path above. The **end-of-DMA handler does not call it**: it counts the end, completes the request and moves the list head (+152) to the next one | E |
| Depth | at most **two in flight**: the request running in hardware and the next one, whose `dataaddr`/`descaddr` are written when the board reports the running request's descriptor consumed (bit 1, normally together with the start vertical: `0x23`) and which the board then chains into at the next request boundary with no driver action | E (writes), I (chaining; the hardware side is not read) |
| Capture caveat | with request flag bit 0 clear (no trace has taken this path; the Input Clip trace in 19.1 has it set) `srv_dma_setup` enables only bits 0, 4 and 9 (`0x211`, section 19.1), so bit 1 and bit 3 raise no interrupt of their own. The handler still tests them in every status it reads. A model should therefore latch bit 1 into the status read at the start vertical and bit 3 into a separate end interrupt (or at least a separate status read before the next vertical); what the board really does is U. It would be settled by a read-only capture of the channel status register on a real board during a capture, with only the vertical interrupt enabled, which shows whether bits 1 and 3 appear; none is held | E (enable mask), U (hardware) |

### 22.2b VideoOctane capture wait and the tenth-iteration stop check

**Unknown: whether the VideoOctane capture path (Smoke 5.0 on the Octane with Galileo, not DIVO) calls the same wait routine, uses its own wait with the same 1.1-period timeout and first-miss abort, and which stop-check callback runs every tenth iteration at `0x10f2f580`.** Only the DIVO wait routine, `DivoVideoCaptureSubSystemWait` (section 22.3), has been read. The address `0x10f2f580` lies just after that routine's last timeout site (`0x10f2f57c`), which is why it looks like part of it; the callback there was not identified. It would be settled by disassembling the Smoke 5.0 product binary from the install disk around `0x10f2f580` and from the `VideoOctane` capture entry points to their wait. The Smoke 5.0 binary exists only inside installed guest disk images and no extracted copy was available (the extracted Smoke 4 builds have different addresses), so this stays U. Since read: `VtrInputClipDivo` calls this routine for every `VideoDevice` value but 3, and the stop check is callback 0x10b82e10 ([23.5](#235-the-capture-loop-and-what-it-blocks-on)); which value Galileo has is still U.

### 22.3 What Smoke counts as a dropped frame

The counter is the global `VideoDroppedFrame` (0x11dc1658). Its increments are in `DivoVideoCaptureSubSystemWait` (0x10f2eaf0):

| Where | Condition | Grade |
|---|---|---|
| 0x10f2ed04 to 0x10f2f57c | **No VL event within the wait.** Each frame wait calls `select` on the VL event descriptor with a timeout of **1,100,000 / frame rate microseconds** (`GetVideoFrameRate`; the constant is the float at 0x11ca07e4). That is 1.1 frame periods: **36.7 ms at 29.97 fps, 44 ms at 25 fps**. A timeout increments the counter only until the first `select` that returns 1; after that a timeout falls through to a blocking `vlNextEvent` ([23.5](#235-the-capture-loop-and-what-it-blocks-on)) | E |
| 0x10f2f3d0 to 0x10f2f400 | With a deck: the location is already past the trigger In point before the capture starts ("Failed to sync with frame reference", 23.3) | E |
| 0x10f2ed54 (reason 9, `VLSequenceLost`) | counter + 1 when the sequence flags are set (otherwise the queue is flushed) | E |
| 0x10f2ed8c (reason 6, `VLSyncLost`) | counter + 1 | E |
| 0x10f2eda8 (reason 12, `VLTransferFailed`) | counter + 1 after freeing the buffer | E |
| 0x10f2ef40 to 0x10f2f020 (reason 11, `VLTransferComplete`, and 8) | after the buffer's UST/MSC pair is saved, the position is compared with the VTR location and field parity; when it is out by more than a tolerance (global at 0x11dc0d84) and the tape is controllable, up to 1000 1-ms sleeps wait for it to catch up, and the counter is incremented if it does not. With no VTR (live input) this branch is not taken | E (code), I (live input) |

**The printed text:** the Smoke log line is `%d : Dropped frame %d,  resuming at TC %s` (string at 0x1181adc0), written by `Log` from `VtrInputClipDivo` (0x10b80260) when the capture wait returns early and the loop resumes; `VtrInputClipDivo` also zeroes the counter at the start of each take (0x10b7f4b8) and reads it at the end (0x10b7fffc). `dropped_frame = %d,count = %d` (0x11847ab8) is a debug line in other code. A catalogue message with the text "Frame dropped" was not found in the binary; it may be held in a message file. U for that wording.

**What this means for the model:** a field-counter step or an MSC gap does not by itself count, and neither does a late event once the first one has arrived ([23.5](#235-the-capture-loop-and-what-it-blocks-on)). Events that wake the `select` are the ones `mgv` posts: `VLTransferComplete` (one per finished request), and the others above; the vertical-retrace events are masked out by Smoke (20.5).

## 23. Timecode-timed capture with a deck: what Smoke waits for

From Smoke 5.0's `smoke_IRIX_6.5_ip30` (sha256 `ea2326969aae373f409be6bcc4a3625399f720524c18a0154815b806f6268160`, cut from `Smoke50.sw` in the Smoke 5.0 media) and its `message/default.vtr` (sha256 `382de1af878788418e0428452386e8a887ec09565de5ed7289f806f509a69902`), read by disassembly. The model-run deck log shows only what the software did against a modelled deck.

**Answer:** after `PLAY`, a capture with a controllable deck waits for the deck's **STANDBY status (Sony 9-pin status Data-1 bit 7) to stay set while it plays**. The board is not involved: no VITC, LTC, VL control, video-in sync or UST/MSC field takes part in this wait.

### 23.1 The waits between PLAY and the capture

`VtrInputClipDivo` (0x10b7e4b0) calls `VtrPlay` (0x10b7f7fc) and then four status waits before it starts the video capture. `VtrAwaitStatus(mask, value, grab, seconds)` is at 0x10b69ea0. `VtrAwaitStatusCmb2(target, value, hold, forbid, grab, seconds)` is at 0x10b6a750: each poll fails if any `forbid` bit is set, then fails unless every `hold` bit is set, then tests `target`.

| Call at | Wait | On failure | Rating |
|---|---|---|---|
| 0x10b7f824 | end-of-tape clear, 10 s | the take ends | E |
| 0x10b7f894 | **STANDBY set**, 10 s | **result ignored**; the 10 s are spent | E |
| 0x10b7f8c0 | PLAY set, while STANDBY stays set and end-of-tape stays clear, 60 s | STANDBY clear fails on the first poll with `VTR_STATUSCHECK1_FAILED` ("VTR : Status play. Standby lost."); the take is retried | E |
| 0x10b7f958 | servo lock set, while PLAY stays set, 5 s | `VTR_INPUT_LOCK_FAILED`, preroll is increased and the take retried | E |

Both wait functions return success at once when the current VTR record's word at +4 is 1 (0x10b69f98, 0x10b6a880). That this marks a source with no deck control, such as Live video, is I; it matches the deck-less capture completing.

Status bit names come from `VtrPrintStatus` (0x10b6f1e0). The Sony reply parser (inside `SonyInit`'s polling code, 0x10b8e0f0 to 0x10b8e200) builds the word from the reply to `STATUS SENSE`: Data-1 bits 0 to 5 become PLAY 0x4, REC 0x8, FF 0x10, REWIND 0x20, EJECT 0x40 and STOP 0x80, and **Data-1 bit 7 becomes STANDBY_ON 0x100** (`andi 0x80` then `sll 1`). E.

When the last allowed retry fails the take ends (0x10b7fa54); the model run showed "VTR : Edit aborted" then, and that link is I. The on-screen "VTR INPUT : Frame %d dropped. Retry %d." is `VTR_INPUT_RETRY`, printed at the start of every retried attempt (0x10b7f6c0 to 0x10b7f6d8) whatever caused it, so it is not evidence of a dropped video frame. E.

In the first model run the deck stand-in reported `PLAY` with servo lock and Data-1 bit 7 clear. Smoke sent `SHUTTLE FWD 00` and started the next attempt 11 to 13 s after each `PLAY`, about 6 to 7 s past a 01:14:00:00 In point reached after a 5 s preroll. A rerun that keeps the bit set in play got a take through (seventh of seven), so the STANDBY wait was the cause of the first run's failure (E for the model run).

### 23.2 What the model must supply

The deck, not Galileo: `STATUS SENSE` Data-1 bit 7 set in `PLAY`, with PLAY (Data-1 bit 0) and servo lock as now. E that Smoke requires it. That a real deck keeps STANDBY set in play is I, from this requirement; no deck manual or capture was read for it.

### 23.3 The In point itself

Once those waits pass, `DivoVideoCaptureSubSystemWait` (0x10f2eaf0) starts keeping buffers when a callback (0x10b825a0) returns 0 for: deck location from the latest `CURRENT TIME SENSE` reply, minus the trigger In timecode, minus `VtrGetPlayDelay`. A negative value waits. A positive value before the start logs "Failed to sync with frame reference" and counts a dropped frame (0x10f2f3d0 to 0x10f2f400). E. So one reply must fall on the exact In frame: if two successive replies straddle it, the take is retried (I). Model runs have captured on some takes and failed on most.

### 23.4 What paces CURRENT TIME SENSE

Same binary. Two senders exist, and only one is active at a time.

| Sender | When | Pace | Rating |
|---|---|---|---|
| Capture thread | `VtrInputClipDivo` stops the poll task with `VtrLocationProcess(1)` (0x10b7f07c) and restarts it at 0x10b80334 | In the capture loop, at most one request per `VLTransferComplete` event, some events taking `STATUS SENSE` instead ([23.6](#236-one-location-request-per-event-unless-the-timecode-jumps)): `MsecSleep(vtrPreGetLocationDelay)` then `VtrSendLocationRequest` (0x10f2eeac to 0x10f2eeb8), and `VtrGetLocationValue` reads the reply later in the same iteration (0x10f2f100). The delay is a zero-initialised variable unless the configuration sets it. In the status waits of 23.1 the loop alternates location and status requests | E; delay value U |
| Poll task (body 0x10b8d9b0) | otherwise | `MsecSleep(1000/fps)` = 33 ms (0x10b8db8c), `STATUS SENSE`, `MsecSleep(10)` (0x10b8ddd4), `CURRENT TIME SENSE`, then `MsecSleep(100)` more when the status has LOCAL, NO_CASSETTE, STOP or STILL (mask 0x483, 0x10b8e06c to 0x10b8e09c) | E |

While the task runs, the other callers' send does nothing and their receive returns the task's last timecode (driver table at 0x11a70848, entries +0xa8 = 0x10b8e820 and +0xac = 0x10b8e910). E.

So the location replies per second during a take are the capture loop's events per second, less the events it spends on `STATUS SENSE` ([23.6](#236-one-location-request-per-event-unless-the-timecode-jumps)). The idle poll's 26 ms and 156 ms gaps are the task's two sleeps with 10 ms scheduling ticks (I).

The task can also count timecode itself: in `PLAY` with servo lock, and when a flag set from `VideoTiming == 0` at port setup (0x10b8a924) is on, it advances the last timecode one frame every 33 ms for a second's worth of frames between polls (0x10b8dca0 to 0x10b8ddb0). E. The NTSC model run shows no one-second gap between `STATUS SENSE` and `CURRENT TIME SENSE` in play, so the flag was off there (I).

**Serial setup** (0x10b8aa40, after `open` with `O_RDWR`, no `O_NDELAY`): all stream modules are popped, 38400 baud 8 data bits odd parity, `VMIN` 0 and `VTIME` 1 (100 ms), ioctl 0x7a02 (`SIOC_RS422`) with 1, and ioctl 0x7a03 (`SIOC_ITIMER`, the driver's input hold time) with 0 unless the environment variable `DL_VTR_ITIMER_VALUE` is set. E. A command flushes input (`TCFLSH`), writes, and reads the reply before the next command (0x10b8ff20, 0x10b90150, 0x10b90720). With `VTIME` set, a read returns as soon as bytes arrive; the remaining bytes are read at once, and only a 100 ms silence or an error sleeps 100 ms and fails the command. The 1 ms and 3 ms sleeps in the other receive paths (0x10b904f0, 0x10b903a0) apply only when the port flag set at open is zero. E; that the flag means a STREAMS device, which an IRIX serial port is, is I (the same flag gates popping the stream modules).

### 23.5 The capture loop and what it blocks on

`DivoVideoCaptureSubSystemWait` (0x10f2eaf0) is one loop from 0x10f2ec28 to 0x10f2f68c. `VtrInputClipDivo` calls it at 0x10b7fc8c whenever `VideoDevice` is not 3. One pass handles one VL event: `select` on the VL event descriptor only, then one `vlNextEvent`. It never calls `vlPending`, never drains the queue and never discards a `VLTransferComplete`, so events that arrive during a slow pass wait in the VL queue and are handled one per pass. E.

| Blocking call, in loop order | At | Waits for, and timeout | Rating |
|---|---|---|---|
| `select`, VL descriptor only | 0x10f2ece8 | an event, 1,100,000 / frame rate microseconds (36.7 ms at 29.97). After any `select` has returned 1, a timeout is ignored. Before that it depends on a stack word the routine never writes | E; the word's first value U |
| `vlNextEvent` | 0x10f2ed1c | the next event, no timeout | E |
| `MsecSleep(vtrPreGetLocationDelay)` | 0x10f2eeac | with the delay at 0, `nanosleep` of zero then `sginap(0)` (`MsecSleep` is 0x114c2990) | E; that nothing sets the delay is U |
| send `CURRENT TIME SENSE`, or `STATUS SENSE` | 0x10f2eeb8, 0x10f2ee7c | a process-local semaphore (uncontended with the poll task stopped), input flush and `write` | E (calls), I (uncontended) |
| `dmBufferMapData` | 0x10f2eed4 | no timeout | E |
| picture draw and buffer swap (callback 0x10b83090) | 0x10f2f0c0 | `VideoMemoryDrawPicture` of the captured frame and `xgSwapbuffers`, every pass (with 12-bit video the swap is every other MSC). The draw is skipped when `DL_XTHD_NOSHOW` is set. Time spent in the graphics pipe has no timeout | E (calls), U (duration) |
| read the reply | 0x10f2f100 (location), 0x10f2f0e0 (status) | serial `read` with `VTIME` 1: 100 ms of silence, then a 100 ms sleep and failure (0x10b90720) | E |
| wait for the line-move task, after the In point only | 0x10f2efe4 and 0x10f2f238 | `MsecSleep(1)` up to 1000 times each, until the task "Input Divo Move Line" (0x10f2e5b0) clears the buffer pointer at 0x11ca0234; that task itself polls with `MsecSleep(1)` and waits for a free memory buffer | E; the real length of a 1 ms sleep on IRIX is I (up to a 10 ms tick) |

Every tenth pass also runs a stop check (callback 0x10b82e10, a pointer-press poll), which does not wait.

### 23.6 One location request per event unless the timecode jumps

Each pass for reason 11 (`VLTransferComplete`, and reason 8) adds 1.0 to a predicted timecode (0x10f2ee08 to 0x10f2ee24). After reading a location reply, if the capture position `d` (below) is under -3 or 3 and over, the loop compares the reply with the prediction (0x10f2f13c to 0x10f2f19c). If they differ by 0.001 frame or more, the prediction is reset to the reply and a flag is set, and **the next event sends `STATUS SENSE` in place of `CURRENT TIME SENSE`** (0x10f2ee70 to 0x10f2eea0, read back at 0x10f2f0c8 to 0x10f2f0ec). E.

So a location is asked for on every event only while the deck's timecode advances exactly one frame per event handled. A late pass, two events handled back to back or a lost event makes the reply differ, and costs the following event's location request. The limit is one request in two, about 15 a second at 30 events a second, when every reply differs. Nothing else in the loop skips a request: it does not wait for a reply across events, because each reply is read in the pass that sent its request. E.

**On real hardware**, with 30 completions a second, a 2.4 ms reply and a deck running from the same video reference, every reply should match and the rate should be about 30 a second. I: nothing was measured on hardware.

**In the model** the deck logs of 2026-12-23 (`evidence/discreet-deck-smoke50-20261223`, older runs than the ones that prompted this reading) follow the rule. Counted from 0.2 s to 6 s after each `PLAY`, over commands less than 200 ms apart, 991 of 1117 replies that had jumped were followed by `STATUS SENSE`, and 1224 of 1315 replies that had advanced by one frame per command were followed by `CURRENT TIME SENSE`. The window includes some status waits of 23.1, which alternate anyway. Why passes come late or bunched in the model is U; the draw and swap, the zero-length sleeps and event delivery are the candidates.

### 23.7 The In point is an exact frame match

`d` is the latest location reply minus the trigger In timecode, truncated to a frame, minus `VtrGetPlayDelay` (callback 0x10b825a0, called at 0x10f2f33c on each pass while fewer than 10 frames have been kept). Capture starts only on a pass where `d` is 0 (0x10f2f354 to 0x10f2f3a4); with field-mode video the low bit of the buffer's MSC must also match a value taken at entry. A positive `d` before the start logs "Failed to sync with frame reference" (0x10f2f3d0 to 0x10f2f400). The prediction of 23.6 is never used for this test, and no UST/MSC interpolation is done. E.

On a `STATUS SENSE` pass the location is the previous one. Those passes stop while `d` is between -3 and 2, so the approach to the In point gets one location request per event, and a single reply that jumps from -1 to +1 misses it. E.

### 23.8 What a par trace would settle

`par -s -SS -i -o <file> -p <smoke pid>` in the guest during a take. For the capture process, take the time between returns of the event read and split it into: `select`, the `ioctl` behind `vlNextEvent`, `nanosleep` and `sginap`, the serial `ioctl`, `write` and `read`, and the graphics calls of the draw and swap. Passes longer than 33 ms show which call makes the reply jump; `select` returning at once on consecutive passes shows a backlog. After the In point add the `nanosleep` calls waiting on the line-move task. A second run with `DL_XTHD_NOSHOW=1` in Smoke's environment tests the draw and swap without a trace.

## Not done

- Ghidra was not used; objdump and a small address-resolution script only. No whole-function decompile of the DMA or
  interrupt routines.
- The Indigo2 `mgv.a`, the `octane_ic` compression image, the `srv_i2c.o` and `srv_edh.o` routines were not read (`srv.a` is held, section 4, so the last two can be).
- The DL layer was read for device selection, node setup and the start-up call chain, not for its video-timing and transfer
  code; Flame 7.6 and Flint 8.3.4 were compared with Smoke 5.0 by disassembly of the video functions (section 10.9). Flame 7.0
  and Smoke 4.0.3 not read.
- `vl_mgv.h` was read and holds only the public VL controls, and `vl_impact.h` is not shipped, so the `0x6d67....` ioctl
  structures are not decoded.
- The widget location comes from three archived Octane listings (section 1); the board's own Bridge revision and widget part number are not printed by any of them.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [srv-register-map.md](srv-register-map.md#2-bit-table-every-entry) and [the VGI1 channel register map](#141-channel-register-map) |
| reset values | Unknown: no shipped software reads a configuration register before writing it (the early reads are the probe byte, the three revision bytes of `_srv_reset` and the two VGI1 identification registers), see [what is still unknown](#1011-what-is-still-unknown) and [FPGA and microcode loading](#26-fpga-and-microcode-loading) (no load path exists); would be settled by a read-only capture of the board's status words after power-on, taken before any driver writes, on an Octane with the option (not held) |
| bring-up sequence | [probe and attach order](#21-probe-and-attach-order), [attach-time writes in order](srv-register-map.md#3-attach-time-writes-in-order) and [register writes in order, per block](#104-register-writes-in-order-per-block) |
| interrupts | [interrupts](#24-interrupts) and [interrupt and completion](#143-interrupt-and-completion) |
| DMA and descriptor formats | [DMA](#25-dma), [descriptors and cache handling](#193-descriptors-and-cache-handling) and [the CSC table DMA](#185-the-csc-table-dma) |
| byte order | [the two register paths](#22-the-two-register-paths) (the byte-wide block access rule) |
| error behaviour | [what an error does: the abort and requeue](#163-what-an-error-does-the-abort-and-requeue) and [the event-sequence check](#162-the-event-sequence-check-this-is-what-decides-abort) |
| timing and ordering | [end-of-DMA against the next start](#221-can-end-of-dma-and-the-next-requests-first-vertical-coincide), [requests in flight](#222-how-many-requests-are-in-flight-and-what-the-driver-writes) and [the vertical pulse rate](#175-how-often-the-vgi1-vertical-pulse-comes-and-what-the-driver-does-with-it) |
| revision differences | [identity](#1-identity) and [the identification register](#111-the-identification-register) |
| software expectations | [the Discreet DL video layer](#9-the-discreet-dl-video-layer-established) and [the model contract](#8-present-enumerates-opens-the-model-contract) |
| pixel formats and arithmetic | [the request fields](#192-the-request-fields), [the setup-word bits](#204-the-setup-word-bits-section-192) and [CSC block table and coefficient load](srv-register-map.md#7-csc-block-table-and-coefficient-load-and-the-vgi1-timing-constants-readme-17) |
| algorithms | [zoom and decimation](#213-zoom-and-decimation) and [MSC and UST](#182-msc-and-ust-and-what-the-driver-needs-per-field) |
| errata and driver workarounds | [TMI indirect register 129](#12-tmi-indirect-register-129-who-polls-it-and-what-makes-the-loop-exit) and [the CSC `vlSetControl` failure](#166-vlsetcontrol-failed-csc) |
| board wiring | [identity](#1-identity), [why the graphics board matters](#23-why-the-graphics-board-matters) and [the graphics query behind "Unable to find IMPACT Graphics"](#13-the-graphics-query-behind-unable-to-find-impact-graphics-assuming-board-0) |

Checklist: complete

## Cold read

Last read at 1831d0057cd3 on 2026-12-24: 15 gaps fixed, 7 hardware-only, 15 model approximations listed below. Partial: whether the stride is loaded from request offset +20 or +28 (14.1, 19.2); whether a capture mode 4 request spans two fields (22.1); what channel status bit 2 does (14.3); whether the TMI default table is written 16 bits wide (register map step 11); the `SyncWithFrameReference` callback and whether VL event 10 aborts it (18.3, 20.5). Each needs `srv.a` or the Smoke 5.0 binary, which this read did not extract. The capture-loop text of sections 22 and 23 added after that commit was not read.

- Capture is taken from setup-word bit 10; this page finds no direction bit in the setup word (20.4).
- A channel runs while setup-word bits 3:2 are not both clear and interrupt-enable bit 0 is set; the page reads bits 4:0 as the pixel-format code.
- A frame is read from guest memory as 3-byte B G R pixels at a 4-byte-pixel stride; the page establishes 4 bytes a pixel for format code 12 and leaves what the board stores per pixel unknown.
- Playback frames go out as NTSC bottom-field-first BT.601 4:2:2, one per buffer, and the Bridge's byte swapping is not applied; the page leaves all of this unknown.
- Each request ends half a field after its start vertical and a capture request lasts one field; the page gives only the order of events and a doubled end count in two modes.
- Status bit 1 is added to every start vertical (0x23) and bit 4 when the trigger holds 1; the page says bit 1 is a descriptor boundary and bit 4 a trigger event.
- The status line counter reads the field 0 line count at end-of-DMA and 0 otherwise; the page does not know what the board puts there.
- The model sets status bit 8 when a playback transfer cannot be read and bit 9 on a capture error; the page says only that bits 13:8 are errors, meanings unknown.
- Field interrupts default to NTSC timing (16683333 ns) whatever format the guest selects; the PAL period the page records (20 ms) is not selected by the guest's format.
- GIO lines are wired to the same-numbered Bridge pins, the CC1 line as an edge pulse and the DMA line as a level; the page leaves routing and line type unknown.
- Apart from the identification and revision bytes, registers read zero after reset, and the VGI1 revision and chip ID read 0; the page's reset values are unknown.
- The EDH and I2C parts, keyer and colour tables are plain storage, GAL indirect 37 bit 7 and 17 bits 0, 4 and 6 read zero, and TMI indirect 129 bit 1 alternates between 1 and 0 on successive reads.
- The colour space converter's table load completes at once and its tables are not applied to the frame; the video-to-texture transfer starts nothing.
- Preview windows use model-chosen rules for offsets (x taken as AB 1 high and AB 0 low, 10 bits, and y as AB 3 high and AB 2 low, 9 bits, where 21.5 has AB 0 and 2 high and 10 bits for both), vertical start (stored, no effect), zoom scaling and freeze.
- GAL indirect 25 bit 0 and CC indirect 44 and 45 are stored cells the model never sets; the external-trigger wait sleeps until the guest writes the bit and the CC1 line counter reads 0.
