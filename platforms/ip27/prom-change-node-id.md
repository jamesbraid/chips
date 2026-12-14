# IP27 PROM Change-Node-ID: what is re-based, what protects the window, and what still uses low addresses

Origin 200 / Origin 2000 (Hub, IP27 board) boot PROM, the step that prints "Changing node ID to N". Other names: node
number change, NASID assignment, `NI_STATUS_REV_ID` node field write, re-base, UALIAS switch.

Questions answered:

1. Does the PROM treat its low, node-less working set (stack, the wired TLB entries that map the PROM copy, global
   data) as a contract that holds only until the number is assigned, and re-base it afterwards, and in what order
   relative to the register write?
2. What protects the window between the node-number write and the end of the re-base: ordering, register-only code, a
   cache-residency assumption, or something else?
3. After the change, does any PROM code still use an unqualified low data address outside the re-based set?

Order of the writes, addresses in PROM 6.156 and the other processors' activity: [PROM node numbering](prom-node-numbering.md).
What a node-less address means to the Hub: [address decode](address-decode-nodeless-and-aliases.md). The source behind this page
is the IRIX 6.5.7 boot-PROM source for the same step (an earlier build than 6.156, so address-level agreement with 6.156 is
shown only where the node-numbering page matches it); statements are established for that source and inferred for 6.156.

## The mappings that make the window safe (established)

Out of reset a node answers as node 0: the 6.5.7 PROM relies on the node-id field of the network-interface status register (`NSRI_NODEID` in `NI_STATUS_REV_ID`) reading 0 on every node, so a bare low address means the running node before assignment (software expectation). The PROM also writes 0 itself on every pass, so the silicon power-on value is still unknown, see [node numbering](prom-node-numbering.md).

The PROM runs from mapped addresses 0xc00000001fc00000 up (one 2 MB range, two 1 MB entries). Four TLB entries, selected
by the current address-space number, give that one range four meanings:

| Number | Maps to | Attribute / space | Used |
|---|---|---|---|
| 1 | physical 0x1fc00000, the boot flash | uncached, attribute 0 (Hub-special, the boot space) | from reset until the copy to RAM |
| 2 | physical 0x01a00000 | uncached, attribute 0 (Hub-special, the **Ualias** window, node field 0) | the node-number change |
| 3 | 0x01a00000 | cached, node-less (Calias range) | "node 0 cached RAM", the working phase |
| 4 | node number shifted left 32, plus 0x01a00000 | cached | after the change, "node N cached RAM" |

The key point the earlier readings could only infer: entry 2 maps into **Ualias**, in Hub-special space, not into node
0's memory space. Ualias (the lowest 256 MB of Hub-special space) always means the reader's own node's low memory, uncached,
and a node-field of zero there is not a node 0 reference ([address decode](address-decode-nodeless-and-aliases.md)). So
code, data and stack reached through entry 2 follow the node number change for free: before the write they hit the node's
memory through the node-less alias, and after the write they hit the same bytes through the same alias.

## Order (established for the source)

1. Every processor moves its code, data and stack onto entry 2, the uncached alias (the console shows the move to
   Ualias), then flushes and invalidates its secondary, data and instruction caches. After this no line of the working
   range is cached under the old node number. Running from the alias matters because the stack sits in the PROM's own data
   area and moves with the program counter when the mapping changes.
2. The global master turns on coarse region mode when the configuration needs it.
3. Each local master prints its message and passes a global barrier and then a local one. It then delays about 10 ms
   (4240 counts of an uncached delay loop), writes the node number and delays another 4240 counts. Over the same span the
   local slave spins 8480 counts in a loop that touches only registers, never the Hub or memory.
4. The write (`net_node_set`) touches only the node field of the node-status register. It reads the doubleword, stores it
   back twice with the old number and once more with the new one, with a `sync` and a 20-count delay after each store. The
   number therefore changes only on the third store; the first two are practice passes over the same path.
5. A local barrier follows. If the new number is nonzero, the local master rewrites two base pointers in node-qualified
   form, the **system-controller (ELSC)** structure and the **IOC3 UART**, and re-initialises the directory memory of
   the first bank, whose entries still name node 0 as owner and so no longer match. After the next barrier every
   processor recomputes the configuration-record pointer from the new number (`PCFG(get_nasid())`), and the local slave
   rebases its own ELSC and UART pointers.
6. A global barrier, issued before any remote memory access, and a local barrier; then entry 4 takes the place of entry 3
   and the processor runs cached through an address that now carries the node number.

In short, the low working set without a node number is valid only until the number is assigned. Only the pieces that hold
absolute, node-less pointers outside the mapped range are re-based by hand: the system-controller structure, the UART
base, the configuration-record pointer and the cached mapping. Everything else moves with the mapping.

## What protects the window (established, the source's own comment)

The hazard is a transaction still in flight at the moment the node number changes: its acknowledgement comes back for the
old number, never arrives, and the Hub stalls. According to the note, accesses through the network interface and through
the Ualias, Lboot and Ialias spaces are immune, while the processor and memory interfaces are exposed. Three measures
cover it, listed by weight:

- **Which spaces are used**: after the move the processor touches only Ualias (code, data and stack), the boot flash and
  the register file. None of them is matched against the node number, so none can leave an acknowledgement addressed to
  the old number outstanding.
- **Nothing cached**: the caches are flushed and invalidated beforehand, so no fill or write-back to the node's memory
  under the old number can be pending. (The cached variant of the same routine instead preloads the cache and relies on
  the two practice stores; the shipped sequence takes the Ualias route.)
- **Barriers and delays**: a global barrier before the write, a fixed delay on both processors with the slave confined to
  registers, and a second delay afterwards, with only the local master writing. The barrier keeps the nodes in step so
  that no inter-node messages are moving while the numbers change. Nodes are not ordered against one another once past
  the barrier ([node numbering](prom-node-numbering.md)), so one processor can be in its first delay while another writes;
  that is harmless because neither is using memory space.

Explicit ordering and register-only code are part of the answer (the slave loop and the barriers), but the deciding factor
is the choice of space: it keeps the memory and processor-interface acknowledgement problem from arising at all.

## Further readings from the 6.5.30 image and the address-form split

- **Three stores, not one.** The node-id write is issued as three barrier-separated stores. The first two carry the old value and the third the new one, as trial passes that settle the path before the real change; each store is fenced by a sync and a short delay. The firmware marks the region time-critical (no console output), holds the slaves in a tight loop and keeps the nodes closely synchronized, to keep inter-node message traffic out of the window while identities flip. The three-store count is read from the 6.5.7 source; confirming it against the 6.5.30 image is unknown work.
- **The wired entry carries the uncached attribute, not an alias address.** The 6.5.30 image realizes the uncached re-point by cache attribute: the wired entry keeps plain-physical page frames at the PROM RAM base and sets the uncached attribute. Measured on 6.5.30: `EntryLo0` = `0x00068016` and `EntryLo1` = `0x0006c016` decode to 1 MB-page frame bases `0x01a00000` and `0x01b00000`, cache attribute `0b010` (uncached), dirty and valid set. A TLB frame field cannot hold an xkphys alias address, so in a TLB context the uncached alias means the uncached-attribute variant over the bare physical frames. The 6.5.7 source expresses the same routing as the named Ualias window. The wired-entry rewrite is the block at `0xbfc52ac8` to `0xbfc52b18` in the running image.
- **The rewrite runs unmapped.** The wired-entry rewrite that finishes the re-base runs while executing unmapped from the physical boot-flash image, so no instruction is fetched through the entry being edited. There is no hardware transition timer.
- **Which uncached forms stay reader-local after renumbering.** The bare-physical-uncached form is reader-local only while the node is still node 0. After the id is assigned, an unmapped `TO_UNCAC` address (the `0x96` window) is node 0's, not the reader's: it equals `TO_NODE_UNCAC(0)` by identity in the public headers. The xkphys Ualias window and the cached Calias within its small hardware bound stay reader-local. For a TLB-mapped bare low frame carrying the uncached attribute, which carrier it selects follows the entry's cache attribute in the emulator's model; whether real SN0 silicon routes a mapped uncached reference by that attribute is unknown (the public sources do not pin it and it lives in a non-public chapter), and a running kernel's dependence on it would settle it. The PROM's own wired restores carry the reader-local attribute, so the code fetches after the id write route to the reader's own node.
- **Low data after the change.** On the bring-up path read, low-memory data after the id write is reached either through the re-based wired mapping (code, stacks and the config header) or through an explicitly node-qualified pointer, and the config header is re-fetched in qualified form. This is not an exhaustive proof over every helper the later boot calls. The 6.5.7 reading also says the wired 2 MB entry covers the code, the configuration header and both PROM stacks, and that the header is re-fetched as `TO_NODE(nasid, IP27PROM_PCFG)` (software expectation). Unknown: whether the header lies inside the `0x01a00000` to `0x01bfffff` wired range, since the configuration record is placed in `0x01800000` to `0x01c00000` below; would be settled by the physical address of `IP27PROM_PCFG` in the 6.5.7 headers.

## After the change: what still uses a node-less low address

In the source, outside the entry-2 mapped range:

- the system-controller structure (two copies, one per processor, uncached at physical 0x01bdf800 and 0x01bdfc00 as node-less
  uncached addresses) and the IOC3 UART base are rebuilt with the node number (`TO_NODE`) on the local master and on the
  local slave. Both are skipped when the new number is 0, because then the old and new forms are the same address.
  The 6.156 binary keeps the same pointers in floating-point registers ([node numbering](prom-node-numbering.md)).
- The configuration record, the error dump, the console structure copy, the network UART and the per-board
  identity-chip areas are always addressed by composing the node number with a fixed offset at the point of use
  (`TO_NODE(get_nasid(), ...)`), so they are correct after the change without a re-base step. They all sit in the PROM RAM
  window (physical 0x01800000 to 0x01c00000).
- I found no other low unqualified data pointer in the main path after the change. This is a source reading of the
  main routine and its helpers, not a trace of the 6.156 binary: **inferred** for 6.156. A node with a nonzero number that
  still held a node-less cached pointer would be addressing node 0's memory, so the check that settles it is a memory
  trace of a nonzero node after the change.
