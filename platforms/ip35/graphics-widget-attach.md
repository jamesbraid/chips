# IP35 graphics widgets: which crossbar port, the register base, the interrupt, and the InfiniteReality4 port on an Onyx 350

Question. For a driver writer who reads only these pages: on a Tezro and a Fuel, how does the VPro (Odyssey) widget reach the Bedrock and what does IRIX compute when it attaches it; on an Onyx 350, which crossbar port, credit and interrupt setting does an InfiniteReality4 pipe get? This page adds to [tezro-widgets.md](tezro-widgets.md), [prom-host-xio-port.md](prom-host-xio-port.md), [prom-kona-widget-discovery.md](prom-kona-widget-discovery.md), [xio-graphics-dma.md](xio-graphics-dma.md) and [the crossbar family page](../../devices/xbow/family.md), and repeats none of them.

Method. `objdump` of the IRIX 6.5.30 IP35 objects `kernel.o` (the window-base builder at 0x21f34 (called from `hub_provider_startup` at 0x22bd4; the symbol at 0x21f18 is a 28-byte stub that calls `early_brl1_port_init`), `hub_piomap_alloc` 0x22094, `hub_piotrans_addr` 0x22500, the shared interrupt allocator at 0x22800, `intr_heuristic` 0x1fc84, the level reservation routine at 0x1eea8, `hub_setup_prb` 0x22d5c, `io_brick_map_widget` 0xd780 and its table), `xbow.o` (`xbow_attach` 0x58, `xbow_widget_present` 0x818), `xtalk.o` (the interrupt accessors at 0x4ec to 0x500), `odyssey.a(odsy_init.o)` (`odsy_attach` 0x71c, `odsyInitIntr` 0x990, `odsyInitInterrupts` 0x3100) and `kona.a(kona_edtinit_hip2.o)` (`kona_attach` 0xed4, `kona_reset_adaptor` 0x13bc); the 6.210 IP35 PROM (payload SHA-256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, address = 0x1fc00000 + offset); one published Fuel `hinv -vm` (a 2000s IRIX console post held in the Library). A literal in a relocatable object is addressed through the global pointer; the object's `.lit8` section starts at `gp - 0x7ff0` (its option record gives the global-pointer value 0x7ff0), and every literal below was resolved that way and cross-checked against a value the existing pages already hold (the node alias of the I/O interface block at `0x9200000001c00000`). The window base in section 2 is not a literal: it is built in code. Nothing was run. Grades are the six of the QEMU manual-page rules: **established**, **observed**, **software expectation**, **inferred**, **approximation**, **unknown**. "Established" here means read in full in a shipped binary; what the hardware does with a value is at best a software expectation.

## Answer in four lines

1. **Which chip, which port.** VPro is a crossbar widget, never behind a PCI bridge: IRIX attaches it by its own widget part (`0xc013`), at the crossbar port whose number is the widget number: **12 on a Tezro, 13 on a Fuel** (observed). The crossbar is the one at widget 0: on the Tezro it is inferred to be the PIC's crossbar face (part `0xd100`), on the Fuel the crossbar section of the Xbridge (part `0xd000`, inferred). No separate crossbar chip is read anywhere.
2. **Register base.** `0x9200000000000000 + (nasid << 33) + (widget << 24)`, a 16 MiB window; the Odyssey driver maps the first `0x401000` bytes of it. Established.
3. **Interrupt.** The target is the Bedrock's widget id (10 on a Tezro or Fuel); the packet is a write to the chosen processor's `PI_INT_PEND_MOD` carrying a kernel-chosen level (0 to 127). The address is `0x0000800001800090 + (nasid << 39)` for processor slice A and 0x200000 above that for slice B; the level is the first free one in the first block of 64 on the chosen CPU's interface (10 or above, because levels 0 to 9 are reserved), so it is not a constant. The five objects serve the crossbar error, flags, DMA, retrace and software-sync sources in that order ([section 3](#3-the-interrupt-target-and-vector-the-kernel-gives-a-graphics-widget)). Established as code, software expectation as hardware meaning.
4. **InfiniteReality4 on an Onyx 350.** Port 10 (observed once, supported by the PROM's host-link rule), credit 3 or 4 by the rule in section 5, the Bedrock's widget id (11 inferred) as the interrupt target, three interrupt vectors pinned to one CPU. Details in section 5.

## 1. Which crossbar port a graphics widget uses

| Fact | Grade | Where |
|---|---|---|
| The kernel's crossbar attach walks ports 8 to 15 of widget 0; for each port whose link-status word (`+0x114 + 0x40 * (port & 7)`) has bit 31 and whose presence test passes (`+0x13c + ...` bit 5, waived for port 15 on part `0xd100` with manufacturer 0) it marks the port usable and sets the link-control word at `+0x10c + ...` to `(old & 0xfffffe2f) \| 0x3002b`. The port number is what the rest of the kernel calls the widget number | established | `xbow_attach` 0x58 to 0x294, `xbow_widget_present` 0x818 |
| The PROM's per-link walk reads the identity of link *n* at the window `n << 24` and dispatches on the part: `0xc013` goes to the Odyssey attach (`0x1fc4ab14`), `0xc102` to the XG handler (`0x1fc4adf4`). Neither path touches a bridge head | established | `0x1fc4b17c` to `0x1fc4b2f4` (`dsll a2,s1,0x18` at `0x1fc4b19c`) |
| The Odyssey kernel driver registers against widget part `0xc013` and gets its window, interrupt objects and widget id from the generic widget routines; it contains no widget number | established | `odsy_attach` 0x71c, `xwidget_driver_register` use |
| Tezro: V12 at crossbar widget 12, the two PICs at 11 and 15, the optional digital-video board at 13 | observed (13 of 13 published records for 12; two for 13) | [tezro-widgets.md](tezro-widgets.md) |
| Fuel: the Odyssey board (printed `ASTODYB`, assembly `030-1725-001`, a V10) at `/hw/module/001c01/Ibrick/xtalk/13`; the two Xbridge heads (board `IP34`) at `xtalk/14` and `xtalk/15`; the hub is not listed. PROM 6.170 | observed (one `hinv -vm`) | "SGI Fuel R14000 - IRIX", Tingo's notes by Torfinn Ingolfsen, 2021-07-13, http://tingo.homedns.org/oldcomp/sgi_fuel_14k/irix/ (board line at hinv lines 141 to 142; V10 also at lines 98, 127 and 168) |
| The Fuel brick class prints as `Ibrick`; the kernel's slot table for its brick letter (`A`) names only widgets 14 and 15 (slots 2 and 1), as for the I-brick and the Origin 300 (`4`). The graphics widget has no slot entry in any row | established (table), inferred (that this is why it is not a numbered slot) | `io_brick_map_widget` 0xd780 and its 16-row table in `.data` |
| Which chip holds the crossbar on a Tezro. The PROM prints one crossbar ("XBOW Rev 3, on CBrick") and the PIC bridge revisions are also 3; the kernel and the PROM waive the link-15 presence check only for part `0xd100` (the bridge on link 15 is the chip's own face); nothing is read that is a third chip. A classic crossbar (part `0`, revision 3) is not excluded by any read, because the PROM prints only the revision | inferred (PIC's crossbar face); unknown between `0`, `0xd000` and `0xd100` as before | [tezro-widgets.md](tezro-widgets.md), [the crossbar family page](../../devices/xbow/family.md) |
| Which chip holds the crossbar on a Fuel: widget 0 prints "XBOW Rev 2" beside "BRIDGE Rev 2", the part is `0xd000` by OpenBSD's own match, and the Xbridge is the node's only I/O chip | inferred | [the crossbar family page](../../devices/xbow/family.md) |

So the answer to "PIC crossbar or separate crossbar, which port" is: the crossbar that the PROM prints at widget 0 (inside the PIC on a Tezro, inside the Xbridge on a Fuel, both inferred); port 12 on the Tezro, port 13 on the Fuel, **link number = widget number**. Which crossbar link letter of the IX-brick figure (C and D, links 12 and 13) a Tezro slot is wired to stays an inference from [tezro-widgets.md](tezro-widgets.md).

### The Tezro rack riser against widget 12

The rackmount guide draws VPro on the back of the PCI riser (007-4643-003 p. 32), and the Onyx 350 and Origin 350 guides put a graphics slot on the back of the same riser (007-4632-001 p. 59; 007-4566-001 p. 120). The tower guide puts the VPro in an XIO slot of the interface board. These do not conflict, because the riser carries the PIC and a separate XIO connector for the graphics board:

- the Onyx 350 guide calls the riser slot "not the InfiniteReality connection" and separate from the four PCI-X slots, and a V12 in that slot is listed at `IXbrick/xtalk/12` (observed, one capture, [onyx350-fitment.md](../ip53/onyx350-fitment.md)); a V12 is a `0xc013` crossbar widget with no PCI function (established above);
- the Onyx 350 module and the Tezro rack enclosure share the node board and a PIC riser (the rack guide's Figure 2-4 draws one PIC), so the riser's graphics connector is the XIO port 12 on both (**inferred**);
- the kernel's slot table has one row for the rack workstation letter if it is `Q` (only widget 15, slot 1) and one for the tower (`9`: widget 11 slot 3, widget 15 slot 1). That the rack has no widget-11 PIC is consistent with the rack guide's one PIC; which letter the rack reports is **unknown** (the five letters `7`, `8`, `9`, `0`, `Q` map to chimera types 1 to 5; assigning the fifth to the rack workstation is by the order of the IRIX run-time names, inferred).

No published `hinv` of a Tezro rackmount shows its VPro, so widget 12 for the rack is **inferred**, not observed. A second enclosure has its own node and crossbar; its graphics widget number is **unknown**.

## 2. The widget register base the attach computes

The window-base builder (0x21f34, called from `hub_provider_startup` at 0x22bd4) writes one record per widget (0 to 15) of a node in a 48-byte table: the record holds the widget number, a kernel address and a flag. For widget *w* other than 0 the kernel address is

`0x9200000000000000 + (nasid << 33) + (w << 24)`   (established. The base is the constant -55 << 57, built in code by `dsll32 ...,0x19`, not a `.lit8` load. `dsll32 ...,0x1` gives the 33. `hub_piomap_alloc` reads the stored record at +24 and does not compute the base; its `lui 0x100` is the 16 MiB size limit)

For widget 0 the record holds `(nasid << 33) + 0x92000000e0000000` instead (the PROM reads widget 0 through `+0x9200000000000000` itself; what the `0xe0000000` alias is, is **unknown**). A request that fits in 16 MiB is served from this record (`hub_piomap_addr` returns the record's address plus the offset); a larger one takes one of six big windows, programmed through the I/O interface's translation entries at `0x9200000001c00000 + (nasid << 33) + 0x160 + 8 * i` (established) and placed at `0x9200000020000000 + (nasid << 33) + (i << 29)`. The caller's `0x8` flag ORs `7 << 59` into the result (an uncached-accelerated alias of the same window; the flag's name is not given by any shipped text, **inferred**).

The Odyssey driver calls `xtalk_piomap_alloc` for 0x401000 bytes at widget offset 0 and `xtalk_piomap_addr` for the same range, so its board base is exactly the formula above. The InfiniteReality4 driver asks for the whole 16 MiB (`lui 0x100`). The nasid is the Bedrock's, not the widget's: a widget has no node number of its own.

For the PROM the same widget window is `0x9200000000000000 + (nasid << 33) + (w << 24)` (the Tezro capture's "Found PIC at 0x920000000b000000" is widget 11 of node 0). Established.

## 3. The interrupt target and vector the kernel gives a graphics widget

`xtalk_intr_alloc` is the Bedrock allocator `hub_intr_alloc`; every Odyssey, InfiniteReality4 and digital-video driver reads the result with three accessors: target (byte at +4 of the interrupt object), vector (byte at +5), address (doubleword at +8). Established (`xtalk.o` 0x4ec to 0x500, allocator at 0x22800).

| Field | Value | Grade |
|---|---|---|
| Target (what the widget calls the interrupt's destination widget) | the widget id of the master Bedrock of the widget's crossbar, from the widget record (`xwidget_info_masterid_get`): the same number the PROM reads from `II_WCR[3:0]`, 10 on a Tezro or a Fuel (observed), 11 on an Onyx 350 graphics blade (observed, one capture) | established (routine), observed (value) |
| CPU | `intr_heuristic`: an explicit target in the driver's device descriptor first; else a processor on the node that owns the widget (the master node of its crossbar), the first one with a free level; else a processor on the nearest other node by distance; else the boot master | established (the order), the preference for the local node is the routine's first fall-through |
| Vector (`xtalk_intr_vector_get`) | a level 0 to 127 on that CPU: bits 5:0 select a bit of one of the two interrupt-pending registers, bit 6 the register. The level is the first free one at allocation time (a scan from 0 over 64 entries per register), so the number depends on what already reserved levels; a default descriptor selects the first register. The second register is used when the descriptor's low flag bit is set (the crossbar's own error interrupt sets it in `xbow_attach`); whether the graphics descriptors carry it was not read | established (the scan), software expectation (the register meaning, which agrees with the `PI_INT_PEND_MOD` bit fields in [the Bedrock processor-interface header](../../generated/c/bedrock_pi.h): bit 8 value, bit 6 register, bits 5:0 bit) |
| Address (`xtalk_intr_addr_get`) | `0x0000800001800090 + (nasid << 39)`, plus `0x200000` when the chosen CPU is slice B; here *nasid* is that of the **CPU's** node. It is the node-addressed alias of `PI_INT_PEND_MOD` (`+0x90`) with bit 47 set and the node at bit 39, where the processor's own alias puts the node at bit 33. Why the two differ, and how the I/O interface decodes a bit-47 request, is **unknown** | established (the arithmetic: `dsll32 ...,0x7`, literal `0x0000800001800000`), unknown (hardware decode) |

What the drivers write into the widget (software expectation, same layout on Odyssey and the XG widget used by InfiniteReality4 and the DM3):

| Driver | Widget word | Value |
|---|---|---|
| Odyssey | `+0x3c` | low 32 bits of the address of interrupt object 0 |
| Odyssey | `+0x34` | `(vector 0 << 24) \| 0x00e00000 \| ((target & 0xf) << 16) \| address bits 47:32` |
| Odyssey | `+0x1054` | vectors 4, 3, 2, 1 in bits 31:24, 23:16, 15:8, 7:0 |
| Odyssey | `+0x104c` | low 32 bits of the address of interrupt object 1 |
| InfiniteReality4 | `+0x3c`, `+0x34` | low 32 bits of the address; `((target & 0xf) << 16) \| address bits 47:32` (no vector in this word) |
| InfiniteReality4 | `+0x5c` | `0x20000 \| (vector 0 << 18 & 0x3fc0000) \| (vector 1 << 9 & 0x1fe00) \| (vector 2 & 0xff)` |
| InfiniteReality4 and DM3 | `+0x24` bits 25:22 | `target & 0xf` |

The Odyssey driver allocates **five** interrupt objects from one descriptor and does not pin them, so they can land on different CPUs (it programs two destination addresses, objects 0 and 1); the InfiniteReality4 driver allocates three and pins objects 2 and 3 to the CPU of object 0 (`xtalk_intr_cpu_get` then `device_desc_intr_target_set`). A model must therefore accept a destination address per widget pair rather than a constant, and must deliver the write to whatever address the widget holds. Which object serves which source is read in `odsy_init.o` (`odsyInitIntr`, `odsyInitInterrupts`, both builds): the five allocations are made in a row and the five connects follow in the same order, with the handlers `odsyXtErrorInterrupt`, `odsyFlagInterrupt`, `odsyDmaInterrupt`, `odsyRetraceHandler` and `odsySsyncInterrupt` (the pointers sit in the object's small read-only data and its relocations name them in that order). Established. So:

| Object | Source and handler | Vector goes to | Address goes to |
|---|---|---|---|
| 0 | crossbar error, `odsyXtErrorInterrupt` | widget `+0x34` bits 31:24 | `+0x3c` (low word), `+0x34` bits 15:0 (bits 47:32) |
| 1 | flags, `odsyFlagInterrupt` | `+0x1054` bits 7:0 | `+0x104c` (low word), `+0x1044` bits 15:0 |
| 2 | DMA, `odsyDmaInterrupt` | `+0x1054` bits 15:8 | object 1's address |
| 3 | retrace, `odsyRetraceHandler` | `+0x1054` bits 23:16 | object 1's address |
| 4 | software sync, `odsySsyncInterrupt` | `+0x1054` bits 31:24 | object 1's address |

That the board itself sends byte 0 for a flags event, byte 1 for DMA and so on is a software expectation: the driver would not work on a board that did otherwise (the odsy repository's `devices/board/widget-placement.md`). The driver stores no address for objects 2 to 4, so their packets go to object 1's address; a host that chooses the levels itself should put objects 1 to 4 on one processor.

### How the Bedrock level for each object is chosen

Read in `kernel.o` of the 6.5.30 IP35 kernel (offsets in that object): `hub_intr_alloc` 0x22a08 and `hub_intr_alloc_nothd` 0x22a24, both calls into the routine at 0x22800; `intr_heuristic` 0x1fc84, `intr_target_from_desc` 0x1fae4, the helper at 0x1fbdc, the node-to-processor chooser at 0x1f86c; `do_intr_reserve_level` 0x1eea8 (`intr_reserve_level` 0x1f0dc and `intr_unreserve_level` 0x1f104 call it); `intr_connect_level` 0x1f188 (its thread-enable call at 0x2179c not read); `intr_reserve_hardwired` 0x20d84 with its table `hardwired_intr` (`.data` 0x1e98); `device_desc_dup` in `io.a(devsupport.o)` at 0x74. Every step is **established** as code; what the hardware does with the resulting values is a software expectation.

1. **Descriptor.** `device_desc_dup` makes a zeroed 32-byte descriptor with target and software level set to -1, copies the widget vertex's stored default descriptor if it has one, and otherwise sets the software level from the driver's thread priority; it clears flag bit 1. No path read gives the VPro widget a stored descriptor, so its flags are 0 and its target -1 unless the system administrator set a target.
2. **Request class.** The routine at 0x22800 turns the descriptor's flags into a class for the reservation: flag bit 0 set gives 4 (the second block, used by the crossbar's own error interrupt), flag bit 2 set or the `_nothd` entry gives 0, anything else gives 8. Class bit 2 (4) selects the second block of 64 levels (64 to 127); class bit 3 (8) sets a "runs on an interrupt thread" flag, 0x100, in the level's flag word. The VPro descriptor has no flag, so class 8: **block 0, levels 0 to 63.**
3. **Level.** The requested level is the kernel word `allocate_my_bit`, `.sdata` +0xf4 of `kernel.o`, whose value is -1 ("any"). With -1, `do_intr_reserve_level` scans the 64 entries of the block from index 0 and takes the first whose in-use bit is clear (the entries are 48 bytes apart and the bit is bit 0 of the word at entry +0x122c under the block's pointer in the processor's private data); with every entry used it returns -1 and `intr_heuristic` logs a "Cannot target interrupts" warning. The level is 64 x block + index, and it is the vector byte the driver gets from `xtalk_intr_vector_get`.
4. **Levels already taken.** `intr_reserve_hardwired` reserves, once per node interface (a two-entry done flag indexed by bit 1 of the byte at +1320 of the processor's private data, the bit that also picks interface B in the destination address, so the two processors of an interface are treated as sharing one block; **inferred** from that flag), the 25 entries of `hardwired_intr`, whose names are strings in the kernel:

   | Block | Levels | Names |
   |---|---|---|
   | 0 | 0 Reserved; 1 Gfx A; 2 Gfx B; 3 Migration; 4 Bedrock/L1; 5 Crosscall A; 6 Crosscall B; 7 CPU Action A; 8 CPU Action B; 9 MSC Message | reserved by the table |
   | 1 | 102 IO Error; 103 and 104 Remote NI Error; 105 and 106 LLP Pfail WAR; 118 Local XBar Error; 119 Local Block Error; 120 and 121 CPU A and B Nack count == NACK_CMP; 122 Clock Error; 123 and 124 Correctable Error A and B; 125 MD Correct. Error; 126 NI Error; 127 MSC Panic | reserved by the table |

   So the first free level of block 0 on a fresh interface is **10**, and of block 1 is 64. The five VPro objects are allocated back to back, so with no other block-0 allocation on that interface between them they take 10, 11, 12, 13 and 14 for objects 0 to 4. That is a **software expectation** only: every earlier allocation on the same interface (the I/O bridge's interrupts, the crossbar error interrupt, the hub's own) moves the numbers, and the attach order of those drivers was not traced.
5. **Processor.** `intr_heuristic` tries, in order: an explicit target in the descriptor (`device_desc_intr_target_get`, -1 unless set); then a processor of the widget's master node chosen by the routine at 0x1f86c; then, if that fails, processors of the nearest other nodes by distance; then the master processor. The master node comes from `master_node_get` on the widget. A widget with a `pci` edge below it can prefer one slice (A or B); the VPro widget has none, so it has no slice preference. The node chooser walks the node's four slices, skips disabled processors and any whose private-data flag 0x80 (at +0x48) is set, and takes the one with the smallest sum of two per-processor counters (words at +10960 and +18680 of the node's data, 4 bytes apart per slice; the counters are not named), starting from a limit of 1000 and keeping the first of equal values. Whether one allocation changes the counters the next one reads, so that the five objects could spread, was not traced.
6. **Connect.** `hub_intr_connect` (0x22ab8) calls `intr_connect_level`, which records the handler and argument, stores the level (block in bit 6, index in bits 5:0, bit 8 clear) to the processor interface's pending-modify register (`PI_INT_PEND_MOD`, +0x90, +0x200090 for interface B) to clear a stale pending bit, reads `PI_INT_PEND0` (+0x98) back, and ORs bit *index* into the processor's mask register: `PI_INT_MASK0_A` (+0xa8) for block 0 or `PI_INT_MASK1_A` (+0xb0) for block 1, +0x10 for the second processor of the interface, +0x200000 for interface B. Established as code; the register names are those of [the Bedrock processor-interface header](../../generated/c/bedrock_pi.h) and the match of the offsets is a software expectation.

What the board's interrupt packet carries on the wire (the vector byte in data bits 7:0 and whether the board adds the set bit, bit 8 of the `PI_INT_PEND_MOD` layout) is not given by any shipped software: **unknown**. The routed sources' handlers store nothing that clears a pending bit at the Bedrock, and the C-level kernel routines read here do not either; the clear path was not found (see the table below).

## 4. Fuel against Tezro for the VPro

Both attach by the same driver object and the same generic routines. The differences a model sees are the crossbar part at widget 0 (`0xd000` on the Fuel, `0xd100` inferred on the Tezro; both accepted by every path read), the widget number (13 against 12), and the hub widget id (10 on both, observed). The only shipped asymmetry is that on a chimera-type host (Tezro) the driver takes the board's identity text from the node EEPROM instead of the board's one-wire port ([v12-nic.md](../../questions/v12-nic.md)); the Fuel is not a chimera type, so it reads the board. Inferred from the type test, not traced on a Fuel.

## 5. InfiniteReality4 on an Onyx 350

| Item | Value | Grade |
|---|---|---|
| Widget and link | **10**. In a module whose Bedrock reports widget id 11 the PROM flags link 11 as the host link (`0x1fc4d65c`, `0x1fc4dcd8`: the "other port" is 10 when the hub id is 11, so it is the one the walker probes) and the pipe answers part `0xc102` there. The published Onyx 350 IR4 `hinv` lists `KTOWN2` and `GE16-4` at `IXbrick/xtalk/10` | observed (one system) plus established code; widget 10 on any other Onyx 350 stays inferred, because the hub id of a stock module was read only once |
| Which crossbar | the module's PIC crossbar (part `0xd100` inferred) | inferred |
| Physical port | the Crosstown2 XIO connector on the module; of the two crossbar ports that face "hosts" (10 and 11) the Bedrock takes one and the connector the other. On a Tezro the same pair is the Bedrock (10) and the second PIC (11) | inferred |
| Credit | 3 or 4. The kernel's `kona_reset_adaptor` writes `(credit << 12) & 0xf000`, and the credit is 3 when bits 27:12 of the per-nasid table word are zero and its top nibble is below 3, else 4. The PROM's per-part table has `0xc102` credit 4 at control bits 15:12. That the word is the crossbar part and revision is inferred | established (both writes and the test), inferred (that the word is the crossbar part and revision), software expectation (field meaning) |
| Hub-side request buffer | when the Ktown port is active the driver calls `hub_setup_prb(nasid, widget, 3, 2)`: the low byte of the I/O interface's `pio_request_buffer_w0` family entry for that widget (`0x9200000001c00198 + (nasid << 33) + 8 * index`, index = widget for widgets below 8, widget - 7 for 8 to 15) gets 3, and bit 42 is set when the mode is not 1 | established (call, address and arithmetic; the masks are in the notes after this table), unknown (what the flag and the overflow field do on a Bedrock) |
| Interrupts | three vectors from one descriptor, objects 2 and 3 pinned to object 0's CPU; target 11 (inferred); words as in section 3 | established (code), inferred (target value) |
| Window | the driver maps the full 16 MiB of widget 10 | established |

Notes on the request-buffer row. `hub_setup_prb` (`kernel.o` 0x22d5c) was read in full. It clears bits 21:8 and 37:24 (two 14-bit counters),
clears bits 47:43 and sets them to 1, clears bit 42 and sets it when the mode argument, after the `force_fire_and_forget` adjustment (1 becomes 2 unless `ignore_conveyor_override`), is not 1, replaces the low byte with the credit
argument, and keeps bits 41:40 and 63:48 (masks `0xffff07ffffffffff` and `0xfffffbc000c000ff`). The kernel's PIO-mode routine (0x22df0) calls it
with credit 1 for widget 0 (3 when the direct-connect bit is set) and credit 3 for widgets 8 to 15, and the caller's mode for every widget. Its start-up caller `hubio_init` passes mode 1 (0x22034) and `io_xswitch_widget_init` passes mode 2 (0xbfcc, 0xc0c4). Established for the arithmetic and the calls.

The entry address is `0x9200000001c00000 + (nasid << 33) + 0x198 + 8 * index`. The constant is a `.lit8` pool literal at gp-32720 in this object (the IP27 objects hold the same value, with a node shift of 32), not a relocation or a value set at run time; it is the node-addressed Hub alias plus the I/O block offset
`0x400000`. The local-alias form of the same entry is `0x9200000001400198 + 8 * index`. Established (literal read from the object). Bit 42 is named `F` in the Origin 350 PROM's register table (6.210, whose bits 7:0 are named `C` and reset to 0xf) and
`fire_and_forget` in the public SN0 and SN1 Hub headers; the kernel variable names agree. So bit 42 is the fire-and-forget flag (established as a name in several sources) and mode 1 is the conveyor mode (inferred from `ignore_conveyor_override`). The IP27 kernel initialises `force_fire_and_forget` to 1, so there every programmed entry ends with bit 42 set; the held IP35 objects leave the two variables undefined
(link-time configuration), so their IP35 defaults are unknown. With `hubio_init`'s mode 1, bit 42 at start-up depends on `force_fire_and_forget`; a call with mode 2 (this attach, `io_xswitch_widget_init`) sets it whatever the variables hold. What the Bedrock does differently with the flag, and with the overflow field, is unknown. The full account, the reset value and the credit field are in
[the Hub page](../../devices/hub/README.md) (`hub_setup_prb`).

## 6. N-brick pipe widget on an Onyx 3000

The kernel's slot table has 16 rows (letters `I 4 A 7 8 Q 9 0 V E P # = % X Y`), none for `N`. The PROM knows the letter (its brick-letter routine returns 78 for the N-brick) and its N-brick branch at `0x1fc4d9c0` only prints "%s Nbrick. master is 0x%x" and sets bits 0 and 2 on the link named by the hub widget id; it enables no other link. The shipped graphics-topology script treats a pipe on an N-brick like one on an I-brick or X-brick: a hardware-graph path `<C-brick>/Nbrick/xtalk/<port>`. No shipped software and no published capture gives the port. **Unknown** (settled by an `hinv -vm` of an Onyx 3000 with an N-brick). By analogy with the I-brick and X-brick pipes at widget 11 on the one capture, 11 is the natural guess, and that guess is **inferred** at best.

## What stays unknown

| Item | Route |
|---|---|
| The silicon holding the Tezro and Fuel crossbar (PIC or Xbridge face against a separate chip); the part at widget 0 | a verbose PROM capture printing widget 0's identification word (`+4`) |
| Whether a Tezro rack's VPro is at widget 12, and which letter its L1 reports | an `hinv -vm` of a rack Tezro with VPro; an L1 brick-type reply |
| The hardware decode of the bit-47 interrupt address and the `0xe0000000` alias for widget 0 | a published I/O-interface specification; a PROM that programs it |
| Whether the five objects always land on one processor, and what clears a routed source's pending bit at the Bedrock | the two per-processor counters the node chooser sums; then the kernel's interrupt dispatch code (`intr` 0x2033c leads to it) |
| The wire format of the board's interrupt packet (set bit, vector width) | a published I/O-interface or widget interrupt description; a capture at the host chip |
| The Onyx 350 hub widget id other than the one capture, so widget 10 for every module | a verbose PROM trace (`debug 0x10d`) |
| The N-brick pipe widget | an `hinv -vm` of an Onyx 3000 with an N-brick |
