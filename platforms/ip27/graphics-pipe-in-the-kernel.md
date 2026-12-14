# IP27 kernel: what is specific to a graphics pipe, and what an Onyx2 changes

Question answered: for a driver writer who targets an InfiniteReality pipe on an Onyx2 and has read the Origin 2000 platform pages, which platform behaviour does the IRIX 6.5.30 IP27 kernel apply to a graphics pipe, and does it treat an Onyx2 differently from an Origin 2000. Ratings follow [AGENTS.md](../../AGENTS.md): **established** (the whole routine read in the shipped binary), **inferred**, **unknown**. Nothing was run and no hardware was read.

## Answer

The IP27 kernel has no Onyx2 test. The 28 members of the IP27 InfiniteReality driver archive (`IP27boot/kona.a`) import no routine that reads a product, brick or Hub revision: a scan of their undefined symbols finds only `get_module_id` and `get_node_crossbow` (both used to match a pipe record, below), `compact_to_nasid_node`, `master_node_get`, `hub_widget_flags_set`, the generic widget routines (`xtalk_piomap_*`, `xtalk_intr_*`, `xwidget_info_master_get`) and the board-registration and inventory hooks. Established (negative, for that archive; `nm -u` over every member).

What differs between an Origin 2000 and an Onyx2 is therefore hardware presence and what the node PROM wrote into the configuration list, not kernel branches:

| Fact | Rating | Where |
|---|---|---|
| The kernel finds pipes by walking each node's configuration list for boards of class 0x50 (graphics) and, in each, the first component of type 10 | established | `find_gfxpipe` (`IP27/unix` 0xc0000000003968d0, 740 bytes): `find_lboard_class(.., 80)` at 0xc000000000396a68 and 0xc000000000396ae8, `find_first_component(.., 10)` at 0xc000000000396afc |
| The walk starts at the pointer stored 208 bytes into the node's low-memory page at offset 0x2000, requires its first word to be 0x58464552, and visits up to 64 node numbers from the halfword table at offset 128 of that record, skipping -1 | established | same routine, 0xc0000000003968e4 to 0xc000000000396a38 |
| The pipes are kept in a list ordered by a key built from two fields of the board record (a halfword at +14 shifted left 8 or'd with a nibble at +10); the sort is the compare loop at 0xc000000000396a7c to 0xc000000000396ac4. That the key is module number and slot, and so fixes the pipe number the user sees, is inferred from the field positions | established (sort), inferred (meaning) | same routine |
| `find_gfxpipe` is called by `find_konapipe` and `gfx_earlyinit` | established | call sites in the linked kernel |
| A pipe exists for the kernel only if the PROM made a class-0x50 board for it; the PROM does so by part number (`0xc102` gives type 0x51, `kona`) | established for the kernel half; the PROM half is in kona `devices/xg/prom-classifier.md` | see [the Hub page](../../devices/hub/README.md) for the walk's helpers |
| Every node, with or without graphics, has all nine Hub request-buffer entries programmed at start-up (credit 1 or 3 and the fire-and-forget flag), by `hubio_init` calling `hub_set_piomode(node, 2)`. A pipe's own attach adds `hub_widget_flags_set` or `hub_setup_prb(node, widget, 3, 2)` | established | [Hub page, `hub_setup_prb`](../../devices/hub/README.md) |
| The pipe's register window is the widget window of the node that masters its crossbar: `0x9200000000000000 + (nasid << 32) + (widget << 24)` on IP27 (`<< 33` on IP35) | established | kona `platforms/ir/ip35-attach.md` |
| The pipe record is matched by widget number, then by equal module id and equal crossbar of the two nodes (`get_module_id`, `get_node_crossbow`), so two pipes at the same widget number under different modules stay separate | established | `kona_attach` (`IP27boot/kona_edtinit_hip2.o` 0xed4, calls at 0x1288 and 0x12cc) |
| The crossbar's identity word (offset 4 of `0x92000000e0000000 + (nasid << N)`) picks N = 3 or 4: a nonzero part number gives 4, a zero part number gives 3 below revision 3 and 4 from revision 3 | established (selection rule), unknown (what the two values address on a Crossbow) | `kona_reset_adaptor`, kona `platforms/ir/ip35-attach.md` |
| The graphics flow-control registers (`PI_GFX_PAGE`, `PI_GFX_CREDIT_CNTR`, `PI_GFX_BIAS`, one set per processor slice) and the Hub revision test around the hard-reset bit are in the driver's flow-control layer | recorded in the kona repository's kernel notes; not re-read here | kona `software/kernel/kernel.md`, flow-control layer |
| `kona_attach` with no matching record prints `unexpected graphics pipe: node 0x%x, widget 0x%x` and returns without attaching; the kernel has no deskside-or-rack test on this path, so a deskside pipe is accepted only at the widget the deskside table gave it (widget 8, board `io4`) | software expectation | see [Onyx2](onyx2-deskside-and-rack.md#the-pipe); format at `0xc000000000472e28`, call at `0xc000000000416fcc` |

## What is not decided by a shipped binary

- Whether an Onyx2 midplane or module wires its graphics links differently from an Origin 2000 midplane in a way the kernel absorbs: the kernel has no branch for it; the published Origin and Onyx2 theory-of-operations manual describes the midplane links and is the route. Unknown from software.
- Which node of a module masters a pipe's crossbar when the module has two nodes: the kernel asks `master_node_get` and `get_node_crossbow`; the rule inside those routines is not read here. Unknown.
- The Hub-version message ("The installed graphics hardware requires its master node to have a hub chip of version 2.3 or better") and the per-node pipe limit message ("Compact node id %d is limited to %d gfx pipe(s)") sit among the strings of the IMPACT-family driver, not this one (**inferred** from the neighbouring strings; the code that prints them was not traced). The InfiniteReality driver's own Hub-revision test is the one in the flow-control layer, recorded in the kona repository.

Routes tried: the undefined-symbol list of every IP27 InfiniteReality driver member; the callers of `hub_set_piomode`, `hub_widget_flags_set`, `hub_setup_prb`, `find_gfxpipe` and `xwidget_gfx_reset` in the linked kernel; the strings of the kernel for product and brick names (none for Onyx2 or Origin).
