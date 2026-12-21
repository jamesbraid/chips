# Onyx2: two Hubs on one Crossbow, the UST control port, widget-map selection and the pipe

Onyx2 is Origin 2000 silicon (IP27 node boards, Hub, Crossbow, Router) with a graphics BaseIO and InfiniteReality pipes in
a deskside or rack chassis. No firmware or kernel word says "Onyx2"; the platform is recognised by slot code (below). Ratings:
**established** (printed in a cited manual, shown by a real-hardware capture), **software expectation** (read in a shipped
binary), **inferred**, **unknown**. Binaries are the PROM 6.156 payload (`ip27prom.img`, payload sha256 `c2c69bf3...`) and the
IRIX 6.5.30 `unix.IP27`.

## Two Hubs on one Crossbow (deskside)

Both node boards of a two-node deskside are host ports of the one Crossbow: `n2` at widget 9 and `n1` at widget A. The
firmware's Crossbow record in KLCONFIG names each port's Hub by node number, and IRIX builds its hardware graph from that
record.

**Observed.** A real two-node Onyx2 deskside on PROM 6.156 boots IRIX 6.5 (kernel `IP27 Version 01101245`) with no
`xbow_update`, `klhwg_add_xbow` or "no info label" warnings; its global master is `n2` (forum console posting, 2012-10-15,
nekonomicon forum thread 10/16727032). No capture of IRIX 6.5.30 on a two-node deskside is held. That 6.5.30 is equally
quiet on real hardware is **inferred** from the routine below, which warns only on a record naming one node at two Hub ports.

**PROM 6.156 (software expectation):**
- The renumbering routine at `0x1fc4a90c` rewrites each board's node number, then calls the Crossbow update at `0x1fc3a3a4`;
  that routine first fills every port of the node's Crossbow record with the node's own number.
- It compares the Hub's own Crossbow port (bits 3:0 of the Hub's widget control register, I/O offset `0x40_0020`) with the
  record's master Hub port at record offset `0xb8`.
- The master Hub's processor names every other port flagged as a Hub (port flag bit 1). The probe at `0x1fc42758` writes
  `widget << 8 | 0x1000` (the I/O-space select, bit 12) to big-window entry 0 at `0x40_0160`, then reads the doubleword at
  offset `0x0160_0000` of big window 0, addressed with the processor's own node number (read as the peer Hub's network status register,
  `0x60_0000` plus the widget-1 Hub offset `0x0100_0000`; **inferred**, matching the shape recorded in
  [Hub I/O interface](../../devices/hub/io-interface.md)), and takes bits 16:8 as the peer's node number. On a
  failed read it prints `xbow_update: Could not get slave nasid`; otherwise it stores the number in the port's entry.
- A processor on the other Hub probes the master port the same way and copies the master's record.

**IRIX 6.5.30 kernel (software expectation):**
- `klhwg_add_all_xbows` (`0xc000000000041e00`) passes every node's midplane board (type `0x41`) to `klhwg_add_xbow`
  (`0xc000000000041810`), which returns at once if the board carries flag bit 2 (the duplicate mark on the slave's copy).
- For each port flagged as a Hub, `klhwg_add_xbow` reads the port's node number, links that node's vertex to the Crossbow
  vertex under the name `xtalk`, and for a peer records the two nodes as each other's Crossbow peer. An edge that already
  exists fails with error 1, which prints the two `klhwg_add_xbow` warnings.
- A record naming node 0 at both widget 9 and widget A therefore links `n2` twice and `n1` never. That `n1`'s `xtalk` vertex
  then lacks the Crossbow label the widget-volunteer routines warn about is **inferred** (those routines were not read).

**The addressing contract** this rests on: a big-window address carries a node number in bits 39:32 and reaches the Hub
programmed with that number, like every other node-qualified address; a big window has no reader-local alias
(**established**: *Origin and Onyx2 Programmer's Reference Manual* 007-3410-001, printed page 29, IAlias is the only I/O region
whose accesses are not checked for a node number, and Figure 3-5, printed page 33, labels a big-window address's bits 39:32
"Destination Node"; Linux builds big-window addresses with `NODE_BWIN_BASE(nasid, bigwin)` and names IALIAS, the 8 MB of the
local Hub's registers, as the I/O space's only position-independent alias). The number compared is the one the Hub is
programmed with ([address decode](address-decode-nodeless-and-aliases.md)). While every Hub still holds the reset number 0,
each Hub's own windows answer number 0 for its processors, as every other node-qualified address does, so the firmware's
probe, which addresses the window with the processor's own number, reaches the local Hub's windows until numbering is done
(**inferred** from the two statements; no capture shows it).

The PROM also prints `Error in ust_change: Addressed slave not responding` twice on a two-node deskside when nothing answers
the UST control port (next section); that string is the PROM's I2C controller error text, not a Crossbow fault. The real
deskside capture does not print it.

## UST control on the module bus

The module's UST control sits on the module management I2C bus beside the voltage-margin control and the NVRAM
(**established**: *Origin2000 and Onyx2 Diagnostic Roadmap* 108-0164-002, Appendix B, Figure B-1, printed page B-1, PDF 55).

**PROM 6.156 (software expectation; routine entry read here, the rest datasheet-cited).** On a two-node deskside the
global master reads one byte from I2C address `0x20` on its own Hub's adapter and writes it back, between "Checking
partitioning information" and "Loading BASEIO prom", with no subaddress. The routine is `0x1fc4899c`, called from `0x1fc527b0`;
the read is `0x1fc39c14` and the write `0x1fc39bac`, both through the transfer at `0x1fc39954` under the PROM's I2C lock 15.
- Entry conditions (verified in the listing): the routine returns at once if the machine-type word at physical
  `0x10000090` (Hub-special window) is nonzero, so an Origin 200 never touches `0x20`; it returns unless the word at offset 8
  of its per-node structure (node offset `0x1b00000`) is 2; it returns unless a halfword at offset `0x22` of that structure
  equals what `0x1fc5ac1c` returns (the own-node-number read); and it returns unless the byte at offset `0x220` is 1. What
  those two fields mean is **unknown**.
- The word at offset 8 counts objects discovery found: two Hubs and no Router on a two-node deskside, four Hubs and two
  Routers on a four-node Origin 2000 (**inferred** from the two counts the PROM prints). A one-node machine, or one with a
  Router, never touches `0x20`.
- The read always comes first. Bit 6 is then set and bit 7 cleared when the byte at offset `0x2b` of the structure is 1 or 3;
  both bits are cleared when it is 2 or 4; any other value skips the write. For a value outside 1 to 4 a failed read prints
  the same error twice (the selector is tested only after the read).
- On either transfer failing the PROM prints `Error in ust_change: ` plus the I2C error text.

**Observed (with three stated conditions).** The real two-node deskside capture posted 2012-10-15, on the same PROM 6.156 with
global master `n2`, prints neither error line, so a device answers `0x20` there (**inferred**). Conditions: the capture
shows the absence of the error, not the bus transfer; the text is a forum user's re-paste of an attached PDF, not a raw serial
capture, so lines may be lost; and the same console prints `*** Warning: MSC debug (dbg) switches are non-zero`, so it booted
with a non-default controller configuration, and whether those switches or the two unknown structure fields stop the routine
before its read is **unknown**.

What the part is, what its pins drive and its power-on value are **unknown**. A one-byte port at `0x20` read and written with no
subaddress matches the PCF8574 family's interface (**inferred**: interface match only).

## How firmware and IRIX choose the widget map

There is no machine-type word for Onyx2. The PROM routine at `0x1fc419cc` and the kernel's `xbwidget_to_xtslot`
(`0xc00000000003ca18`) pick a widget-to-slot table from the hardware (software expectation). The kernel's
`hub_slot_to_crossbow` returns Crossbow 0 for every deskside node slot and alternates Crossbows for `n1` to `n4` otherwise
(software expectation).

## Telling an Onyx2 from an Origin 2000

Recognition is by slot code (software expectation). These routines test for slot class `0x5`, in the kernel and the PROM:
- `hub_slotbits_to_slot` (PROM `0x1fc461fc`) produces the class.
- `xbwidget_to_xtslot` (PROM `0x1fc419cc`) picks the deskside widget table.
- `get_slotclass` (PROM `0x1fc06d70`) names class `0x5` slots `n`.
- `hub_slot_to_widget` (PROM `0x1fc450f4`, table `0x1fcd1ea8`) maps `n1` to widget A and `n2` to widget 9.
- `hub_slot_to_crossbow` (PROM `0x1fc2702c`) always answers Crossbow 0.
- `slot_to_widget` (PROM `0x1fc06790`, table `0x1fcd1f88`) maps `io` slots; its deskside path skips the bounds check.
- PROM `0x1fc470a0` changes the partner-node probe for this class (see [PROM routing tables](../../software/firmware/ip27/prom-routing-tables.md)).

## The pipe

**Widget identity** (established as shipped values: Linux `arch/mips/include/asm/xtalk/xwidget.h` `WIDGET_KONA_PART_NUM 0xc102`
and `WIDGET_KONA_MFGR_NUM 0x2aa`; OpenBSD `sys/arch/sgi/xbow/xbowdevs` revision 1.6 at the retired SGI port's commit `2df91d80c1`, KONA `0xc102`, vendor `0x02aa`). The pipe
presents XIO manufacturer `0x2aa` and part `0xc102`.
- The PROM's graphics classifier at `0x1fc4291c` gives part `0xc102` board type `0x51` and the name `kona`; it gives MGRAS
  `0xc003` and Odyssey `0xc013` their own types and every other part `unknown_gfx` (software expectation).
- The kernel's `kona_init` (`0xc000000000415cd4`, registration at `0xc000000000415d58`) registers the `kona` driver for exactly
  one identity, part `0xc102` with manufacturer `0x2aa` (software expectation).

**What IRIX accepts as a pipe** (software expectation, IRIX 6.5.30 kernel):
- The kernel builds its graphics-pipe list from firmware-written KLCONFIG records. The list head is zero in the image. On
  first use `find_gfxpipe` (`0xc000000000406c6c`; build at `0xc000000000406ccc` to `0xc000000000406f34`) scans each node's
  KLCONFIG graphics-class (`0x50`) boards that carry a graphics component, keys each entry on module and `io` slot and inserts
  in ascending module, then slot, order.
- `kona_init` asks `find_konapipe` for each list index up to `GfxBoardLimit` (128 in the image). `find_konapipe` requires
  board type `0x51` and takes the widget number and node from the board's graphics component, as firmware wrote them.
- `kona_attach` matches the attaching widget against that table on widget number, then on the module and Crossbow of the
  entry's node (the check starts at `0xc000000000416c70`). With no match it prints
  `unexpected graphics pipe: node 0x%x, widget 0x%x` (format `0xc000000000472e28`, call `0xc000000000416fcc`) and returns
  without attaching.
- The kernel has no deskside-or-rack test in this path. The accepted (node, widget) pairs are the ones firmware wrote into
  KLCONFIG; on a deskside those come from the deskside table, so the pipe must be widget 8 for firmware to name its board `io4`
  and for the kernel to find it.
- `kona_attach` checks the widget's `+0x64` field (see the InfiniteReality kernel-attach notes in the kona repository).

**One-wire records.** The display-generator names come from a community-compiled list of SGI PCA numbers (not an SGI
publication; retained in the project's reference store as `sgi-pca-numbers.html`): `030-1055-001` is DG5-2, `030-1087-001` is
DG5-8, `030-1184-001` is the GVO board and `030-1242-001` is a "DG5-2 base for option (DPLEX,GVO,TVO) board?" (the list's own
question mark); it also names `030-1524-00x` as DG5-8, and no held capture shows that part, so which systems carry it is
**unknown**. The deskside capture's DG5-8 is `030-1087-001` (eight channels). The Onyx2 rack capture's board list names its
`030-1242-001` DG5-2 and its `030-1184-002` GVO; a seller's photographs (eBay item 277742651801) show a faceplate silkscreened
"DG5-2 / GVO" and a board marked "HILO - GVO" `030-1184-002` rev D. The Onyx2 technical report lists `030-1087-001` as the
deskside DG5-2; the community list and the deskside capture's eight channels supersede that label. IRIX lists the rack's
Ktown record at `/hw/module/1/slot/io3/kona`, the Xtown's XIO slot, beside the GE record; it lists only the GE record at the
deskside's `io4/kona`.

## Graphics module population (rack, public InfiniteReality3 inventory)

An IR3 rack inventory (posted 2007-12-03, nekonomicon forum thread 14/16285) reports a pipe at `io3` with GE16-4
`030-1398-001`, one RM `030-1402-001`, TM `030-1588-001`, DG `030-1242-001`, DG option `030-1184-002` and Ktown
`030-1067-001`. Its `gfxinfo` calls RM serial `KBR276` an RM10 while `configmon` calls the same serial and part RM9, so the
physical RM generation is **unknown**. The report declares two channels and formats 256 MB of texture memory but describes
only channel 0, whose video output has zero dimensions and frequency; it establishes neither an active second output nor the
raw native configuration replies. The pipe's right or left position is **unknown**.

The InfiniteReality4 addendum (007-4525-001, printed pages 2 to 4) states Onyx2 enclosure limits of four RMs in the first pipe
and two in the second and does not give a matching larger or second-pipe IR3 board set. Mixed IR2 and IR3 board or pipe
combinations are **unknown** from the examined publications and inventories. The IR3 upgrade errata (007-3784-001, page 1)
requires IRIX 6.5.7 or later for upgraded systems; it does not identify the public inventory's installed release or upgrade
history.

## The Technical Report's deskside Ktown label

The Onyx2 Reality / InfiniteReality / InfiniteReality2 Technical Report (August 1998) draws deskside figures (PDF pages 12 and
13) with a chain from the XIO slots through a block labelled KTOWN to the GE, and says on PDF page 74 that desksides use the XIO
protocol and racks the Crosstown protocol. Every other source says the deskside has no Ktown: the deskside guide lists four
graphics slots (GE, RM/TM, RM/TM, DG5) and says XIO slot 4 is used by the graphics board set (printed pages 7 to 9, 16, 28);
the *Hardware Quick-reference Booklet (Origin and Onyx2 Series)*, HMQ-380-C: its deskside diagrams (Figures 96 to 98, printed
pages 277 to 279, PDF pages 279 to 281) show GE14, RM7/TM7 or RM8 and DG5, with Ktown only on its rack diagrams (Figures 99, 101
and 105, printed pages 280, 282 and 286); a real deskside prints `KT: No NIC` in `gfxinfo` and has no Ktown record, a real
rack has one. The deskside statement is observed from an Onyx2 deskside IRIX `hinv`, board list and `gfxinfo -v` (forums.irixnet.org
thread `tid=4352`, post `pid=32192`, and the sgistuff.net collection page `collection/systems/2200.html`, which carries an inventory
and board list credited to Gerhard Lenerz and no posting date); the rack statement from the rack `hinv -v -m` and `gfxinfo -v`
posted 2007-12-03 (nekonomicon forum thread 14/16285, cited above). **Inferred:** the figures are a stylised signal chain; the KTOWN block stands where the deskside midplane joins XIO
slot 4 to the GE. Nothing in the widget or slot contract depends on it; the kernel sees the pipe either way.

## Unknown

| Unknown | Would be settled by |
|---|---|
| Whether `gfxinfo` and X pipe numbers follow the kernel's pipe-list order (the kernel fixes `find_konapipe`'s index order as module, then slot; whether user-visible pipe numbers use that index is open) | Disassembly of how `kona_attach` or the graphics layer assigns the board number, or a two-pipe rack `gfxinfo -v` |
| What the two per-node structure fields tested by the UST routine (offsets `0x22`, `0x220`) mean | Reading the writers of those fields in the PROM |
| Whether the MSC debug switches stop the UST routine before its read | A deskside console without the non-zero switches |
