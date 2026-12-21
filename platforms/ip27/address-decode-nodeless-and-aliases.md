# IP27 Hub address decode: node-less addresses, the local aliases, nonexistent nodes and the reset fetch

Origin 200, Origin 2000 and Onyx2 node controller (Hub, SN0, IP27, IP29 board class). Names a reader may search for:
NASID, node field zero, "nameless" or node-less address, CALIAS (cached alias), UALIAS (uncached alias), LBOOT and RBOOT
(local and remote boot space), IALIAS (the Hub's own register alias), compatibility KSEG1 (ckseg1, 0xbfc00000), region
present, Hub-special space (HSpec), "space 1".

Questions answered here:

1. Does a memory space still decode an address whose node field is zero as the reading processor's own node? Which
   Hub-special and I/O ranges do, and which only with a node field? Does a real Hub compare the address node bits with its
   own programmed node number?
2. What does the Hub do with an access to a node that does not exist?
3. How big is the cached alias, and does it bound the other node-less windows?
4. Is an unqualified low-memory access from a second node's processor that lands in node 0's memory correct, and is
   there any reader-local expectation beyond the cached alias?
5. What makes the node controller answer the reset fetch at 0x1fc00000 with boot flash, and can a node-number or
   memory-configuration write change that? Can a ckseg1 reference reach a widget or the Hub registers?

Companion pages: [PROM node numbering](../../software/firmware/ip27/prom-node-numbering.md), [the Change-Node-ID step](../../software/firmware/ip27/prom-change-node-id.md),
[reset fetch and ckseg1 (PROM reading)](../decode-reset-and-kseg1.md), [region present and the memory configuration
word](../decode-mapped-uncached-and-region.md), [Hub register page](../../devices/hub/README.md).

Grades are the repository's: **established**, **observed**, **software expectation**, **inferred**, **approximation**, **unknown**. A fact the Hub manual or the IRIX 6.5.7 source
states is established as that source's statement; "software expectation" marks a fact about the chip that only software
behaviour shows.

## Sources

| Source | Used for |
|---|---|
| Origin Family Memory Map, 007-3410-001, printed pages 10 to 13 (address spaces, Calias), 14 to 21 (HSpec: backdoor spaces, LBoot, RBoot, FPROM, Ualias), 23 to 29 (I/O space, little window, IAlias and Hub halves) | the window layout and which windows are local |
| IRIX 6.5.7 source: the SN0 address header (`UALIAS_*`, `LBOOT_*`, `IALIAS_*`, `NODE_RBOOT_BASE`, `K1BASE` comment), `memory_iscalias`, `mlreset`/init (`PI_REGION_PRESENT`, `PI_CALIAS_SIZE_8K`), `net_node_set` and the PROM `memory_init` comment | how software relies on the decode |
| IRIX 6.5.30 IP27 kernel and PROM 6.156, as read on the companion pages | binary confirmation (see the companion pages' tables) |

The manual numbers nodes from 1 (its "Node 1" is the node whose node field is 0). This page uses the node field, NASID.

## The five bases and the compatibility segments

Processor-side bases of one node's slice (**established**: IRIX 6.5.7 SN0 address header, which also carries the
rule that each space is a 4 GB slice per node in M mode):

| Space | 64-bit base | Uncached attribute |
|---|---|---|
| Cac (cached memory) | `0xa800_0000_0000_0000` | (cached) |
| HSpec (Hub special) | `0x9000_0000_0000_0000` | 0 |
| I/O | `0x9200_0000_0000_0000` | 1 |
| MSpec (fetch-and-op, special memory operations) | `0x9400_0000_0000_0000` | 2 |
| Uncac (plain uncached memory) | `0x9600_0000_0000_0000` | 3 |

The four uncached bases differ only in address bits 58:57, which the processor sends to the Hub as the attribute. The
four-way numbering is the IRIX header's list of uncached attributes (**established**). The public Linux Origin
address header confirms the mechanism and the value 3 for uncached memory, and the PROM manual's address-entry
shortcuts for the power-on diagnostic monitor spell out the same five top bytes (108-0170-001; page not recorded
here, **software expectation** for the manual's shortcuts).

The compatibility segments are `0xffff_ffff_8000_0000` (cached) and `0xffff_ffff_a000_0000` (uncached), 512 MB each,
covering node-local physical `0x0000_0000` to `0x1fff_ffff`. Both the kernel and the PROM reach the firmware
parameter block (physical `0x1000` of the node, the ARCS system parameter block) through the compatibility cached
segment, which needs no attribute chosen by software. Which attribute the processor then drives for a compatibility
reference is open between the two readings on [the reset and ckseg1 page](../decode-reset-and-kseg1.md) (R10000 rule
giving attribute 3, versus the boot vector sitting in LBoot, attribute 0); both PROM accesses at physical
`0x1fc0_0000` through attribute 0 and attribute 3 reach the flash, which is why nothing below depends on it.

## The windows, and which of them mean "my own node"

All offsets are within one node's 4 GB slice of each space, in M mode (4 GB per node, node field in address bits 39:32;
N mode halves the slice and moves the field to 39:31). The space is chosen by the 2-bit uncached attribute: Cac is the cached
space, and attribute 0 is HSpec, 1 is I/O, 2 is MSpec (fetch-and-op), 3 is Uncac (plain uncached memory) (manual p11, table
2-1; the IRIX header's `K1BASE` comment says "attr 3, uncac" for the 0x9600... base).

| Window | Space and offsets | Size | What a node-less address (node field 0) means | Grade |
|---|---|---|---|---|
| Calias | Cac, offset 0 up to the Calias size | 0 to 64 MB, set by the 4-bit `PI_CALIAS_SIZE` code: 0 none, then 4 KB doubling per step (1 = 4 KB, 2 = 8 KB, ... 15 = 64 MB) | the reader's own node's memory; "only accessible by the local processor at physical address 0 up to the Calias size" | established (manual p12, p13; the IRIX kernel decodes the code as `0x1000 << (code - 1)`) |
| Ualias | HSpec, offset 0 | 256 MB, fixed | the reader's own node's low memory, uncached. For the second processor of a node the lowest two 64 KB pages are exchanged (offset bit 16 flipped), so each processor has its own cache-error vector page | established (manual p21, figure 2-8; IRIX `UALIAS_*`) |
| LBoot | HSpec, 256 MB to 512 MB | 256 MB | the node's own boot flash (and the devices behind it); the R10000 boot vector lives here | established (manual p19; IRIX `LBOOT_BASE`) |
| (reserved) | HSpec, 512 MB to 768 MB | 256 MB | not used | established (manual figure 2-1) |
| RBoot | HSpec, 768 MB to 1 GB, in every node's slice | 256 MB | not node-less: it is each node's alias of its own LBoot, meant for a remote processor, so it is addressed with the target's node field | established (manual p19; IRIX `NODE_RBOOT_BASE(n)`) |
| Backdoor ECC, backdoor directory and protection | HSpec, 2 GB to 3 GB and 3 GB to 4 GB in every node's slice | 1 GB each | each belongs to the node named by the node field: the kernel builds these addresses from the target page's own node bits, including for the local node | established for the layout (manual p14, p16 to p18), inferred for "no self-decode" (below) |
| IAlias | I/O, widget 1, first 8 MB (offsets 0x1000000 to 0x17fffff) | 8 MB | the Hub's own register file (processor, memory/directory, I/O and network interface blocks, 2 MB each). "Accesses to the lower 8 MB region are not checked for a NASID", and a processor cannot address a remote IAlias | established (manual p29; IRIX `LOCAL_HUB_ADDR`) |
| Hub half of widget 1 | I/O, widget 1, second 8 MB (0x1800000 to 0x1ffffff) | 8 MB | NASID checked: a match maps to the IAlias block, so a remote node can use it | established (manual p29) |
| Everything else in Cac, Uncac, MSpec and I/O | | | node field 0 names the system's first node, not the reader; "memory accesses map from node to node in 4 GB increments" (manual p13) | established (manual) |

Two further facts about the Hub-special layout (offsets from a node's HSpec base):

- **Back doors, per-bank stride.** The 1 GB back door onto the memory ECC bytes (`0x8000_0000`) and the 1 GB back door
  onto the directory entries and page protection entries (`0xc000_0000`) each compress a node's memory address space
  four to one: a bank's 512 MB stride in ordinary memory becomes 128 MB in the window. **Software expectation**, taken
  from the public Linux address header for this platform (the address header defines upper-address masks for both back
  doors, `BDDIR_UPPER_MASK` and `BDECC_UPPER_MASK`, one pair for M mode and one for N mode); the datasheet recorded the
  ratio from there and I did not re-derive it from the masks, so treat the exact ratio as unverified here. The protection register `MD_HSPEC_PROTECT` (`0x20_0010`) covers the back doors and the two boot windows.
- **Remote Hub-special accessor bias.** OpenBSD's remote Hub-special macro adds `0x2000_0000` to the target node's
  HSpec base, and its local boot base is `0x1000_0000`: the bias converts the local boot window into the remote
  one at `0x3000_0000` (RBoot), not a distinct window. It does not show a "named node's uncached memory" window at
  `0x2000_0000`; that range is reserved in the manual's map (see the next conflict note).

So the node-less aliases are exactly four: Calias (cached, size-bounded), Ualias and LBoot (HSpec, fixed 256 MB each) and
IAlias (8 MB of widget 1). No Hub specification states any other node-less decode.

### Answers to the self-decode questions

- **Space 1** in the question's sense (flash, the backdoor error and directory registers, the per-slice halves, the segment
  mappings) is not one thing in the Hub's map. The flash is LBoot (local, node-less), and the backdoor registers are the
  top two gigabytes of HSpec, which are per node. The manual gives no node-less rule for the backdoor spaces, and the IRIX
  helpers that build their addresses take the node field from the page's own address and so always name the node
  (established for the helpers). That a node-less backdoor access from a second node would reach node 0 and not the
  reader follows from the same compare that governs memory (below); it is **inferred**, no code does it.
- **In I/O space the hardware self-decodes only the Hub window**: IAlias is the only half marked as not NASID checked.
  Whether any other widget window with a zero node field is treated as local is not stated (**unknown**; the test is a
  read of another widget's identity register by a processor whose own node number is not zero, with a zero node field).
  The big windows are mounted above the little window and are not part of IAlias.
- **A zero node field in a corrected memory space** (Cac, Uncac, MSpec) means node 0, except for offsets under the Calias size
  in Cac. IRIX relies on exactly this: when it copies the system parameter block into every node it writes through the Uncac
  space, because (its source says) a cached store to node 0's low memory from another node would be captured by the
  copier's own Calias. Software expectation, established as the kernel's behaviour.

## Short answers to the node-field-zero questions

- **Which Hub-special offsets are reader-local.** Offsets 0 to 512 MB of Hub-special space: Ualias (0 to 256 MB) and LBoot
  (256 to 512 MB). The next 256 MB is reserved, RBoot (768 MB to 1 GB) is each node's own remote-reachable boot alias, and
  the top 2 GB (backdoor ECC, directory and protection) is per node. It is not "the whole Hub-special space below a
  boundary": the boundary is 512 MB, and the registers are not in Hub-special space at all (they are in widget 1 of I/O space,
  where only the IAlias half is reader-local). **Established** (manual figure 2-1 and p19 to p21).
- **Does memory space still decode node field 0 as the reader?** Not in Cac, Uncac or MSpec: node field 0 there is node 0
  for every reader, except Cac offsets under the Calias size. A second node's processor that wants its own low memory
  without knowing its node number uses **Ualias**, which is Hub-special space (attribute 0), not a memory space. This
  matters for the PROM: its code, data and stack during the node-number change are reached through a TLB entry of attribute 0
  that maps physical 0x01a00000, so they land in Ualias and are per node by construction ([Change-Node-ID](../../software/firmware/ip27/prom-change-node-id.md)).
  Its node-less Uncac and Cac pointers (system-controller and UART structures, the cached RAM mapping) are valid on every
  node only while every Hub's node number is still 0, and are re-based when the number changes.
  **Established** (manual, PROM source).
- **Backdoor spaces with a zero node field from a second node** address node 0's (inferred, above).

### Worked address check: the Origin 200 console base

**Observed** on a real Origin 200: an instrumented IRIX kernel that dumped the firmware's configuration graph while
walking it printed the console descriptor's serial-port base as `0x9200_0000_0862_0178` (published boot-log
capture, described generically). It decomposes into four constants that each come from a separate source:

| Term | Value | Source |
|---|---|---|
| I/O space base (attribute 1) | `0x9200_0000_0000_0000` | IRIX address header (**established**) |
| Widget 8 small window, 8 x 16 MB | `0x0800_0000` | small-window rule, Bridge firmware-chosen widget 8 (see [Hub I/O interface](../../devices/hub/io-interface.md#widget-numbers-on-a-direct-hub-to-bridge-link)) |
| Bridge device window of the third device (device 2) | `0x60_0000` | Bridge map: devices 0 and 1 at `0x20_0000` and `0x40_0000`, 2 MB each; devices 2 to 7 at `0x60_0000` upward, 1 MB each ([Bridge](../../devices/bridge/routing-and-diagnostics.md#processor-access-to-bridge-widget-faces)) |
| IOC3 serial block `0x2_0000` plus port A `0x178` | `0x2_0178` | [IOC3](../../devices/ioc3/README.md) |

The sum is exactly `0x9200_0000_0862_0178`. The same capture lists the machine's bus as two disk controllers
followed by the IOC3, which makes the IOC3 the third device and selects the `0x60_0000` term (observed). The check
distinguishes the console base from two nearby real regions of one widget: the Bridge's PCI configuration space at
widget offset `0x2_0000` and slot 0's device window at `0x20_0000`; an address of the form widget + `0x2_0178` lands in
configuration space (it decodes and answers) and is not a serial port. A base of only `0x178` is `0x2_0000` short of
the serial block and misses the device window; a generation check that reads only the low twelve bits cannot tell.
Rating: the constants are established individually; the match is observed.

## Does the Hub compare address node bits with its own programmed node number?

Yes for the Hub's own register window, and software behaves as if yes for memory.

- **Registers**: the manual says accesses to the upper (Hub) half of widget 1 "are checked for a match with the correct
  NASID" and map to the IAlias block on a match; IAlias exists "when the NASID is not known, such as at boot time or during
  diagnostics" (p29). **Established.**
- **Memory**: the PROM runs on every node, before node numbers are written, with node-field-0 forms for its working memory
  (cached RAM mapping called "node 0 cached RAM"), and re-bases to node-qualified forms only after writing the number
  ([Change-Node-ID](../../software/firmware/ip27/prom-change-node-id.md)). That works only if each Hub treats its own unprogrammed number as the node 0
  of those addresses, so at reset both hubs of a two-node machine treat node 0 as local. The kernel agrees: it always sets
  node 0's region-present bit because a Calias access is seen by the Hub as a node 0 address. The directory entries are all
  marked owned by node 0 until the number changes, so the PROM re-initialises them afterwards when its new number is not 0. **Inferred** (software expectation) that the compare is address node bits
  against the programmed node number; no Hub specification states it.
- **Hub-register or memory-configuration access naming node 0 from a CPU whose own Hub is still unprogrammed**: decodes as
  local to that Hub (same evidence). **Inferred.** The reset value of the node-number field is itself unknown (no read
  precedes the PROM's first use); the PROM's "node 0 cached RAM" mapping works on every node only if it is 0.

- **M mode is read from a hardware bit, not assumed.** OpenBSD derives M or N mode from bit 18 of the network status
  word (`0x600000`), computes its node shift from it, and prints the mode in its boot banner; two real Origin 200
  captures taken years apart both print M mode (**observed**). A Hub whose network status register decodes but was
  never reset reads zero for bit 18, which is M mode for this value; a model that left the register at some other
  value would send a guest off with the wrong node shift and look otherwise healthy (inferred).
- **The PROM's own accesses show the alias carries node field 0 by definition, before and after the node number
  changes** (**software expectation**, IRIX 6.5.7 PROM): the own-number read at `0x1fc5_ac1c`, the `NI_STATUS_REV_ID`
  store in the Change-Node-ID sequence (`0x1fc4_d320`) and the `NI_SCRATCH_REG1` accesses all use
  `0x9200_0000_01xx_xxxx` with the node field zero, both while the number is still 0 and after it has been written. So
  an IAlias access must be served as the node's own register file without comparing the node field to the
  programmed number, while a small or big window naming another node (or this node through the non-alias window) is
  compared. Linux defines `IALIAS_BASE` as node 0 widget 1 (`HUB_REGISTER_WIDGET`, 8 MB), builds its local register
  accessors from it on nodes of any number, and the Programmer's Reference (007-3410-001, printed page 29) makes IAlias
  the one I/O region not checked for a node number. If a second node's alias stores went to node 0's Hub the
  likely symptom is a hang at the global barrier (**inferred**; not observed).
- **Two Hubs holding one node number are not detected by anything read** (**inferred**): the decode is a compare at
  each Hub against its own programmed number and no register or sequence read gives a Hub a view of another Hub's
  number. An access whose field matches two Hubs goes where the programmed routes lead and that Hub claims it. The
  normal path never reaches this because the assignment is barrier-synchronised (each node's local master writes its
  own number with the routing tables already programmed, bracketed by inter-node barriers, so all nodes switch
  together; **software expectation**, [Change-Node-ID](../../software/firmware/ip27/prom-change-node-id.md)). A decode that rejects a duplicated
  number would strand a node that renumbers late: its route to the reset number 0 vanishes while neighbours still hold
  it.
- **Routing of a non-local access is table-driven and two-stage** (**software expectation**: the PROM programs
  `NI_LOCAL_TABLE(target)` for each target before any node switches number; [routing tables](../../software/firmware/ip27/prom-routing-tables.md)). The
  issuing Hub looks the target node up in its routing table and sends the request out over the CrayLink; the
  receiving Hub claims it against its own programmed number. An unrouted target has nowhere to go.

## An access whose node number matches no hub

The manual says a missing node leaves a gap in the address map and "any attempted access to the missing address space
returns an address error" (p13). Who reports it, as far as the software shows:

- The reporting party is the issuing node's processor interface, using the region-present register (PI offset 0x18, one bit
  per region). A cached request to a region whose bit is clear is answered with an error reply and the processor takes a
  bus error; the IRIX cached bus-error handler prints "Region 0x%x, region not populated" and treats it as fatal. IRIX's
  error-injection code provokes it by setting a wide mask in the register and then reading a register of node 20. Established as the software's behaviour; chip behaviour **inferred**. See
  [region present](../decode-mapped-uncached-and-region.md) for the register, and the
  [error reporting](../../devices/hub/README.md#error-reporting-for-a-refused-or-timed-out-uncached-write-and-read) section for
  the error latches.
- When the region bit is set but no Hub answers (a node absent from the network), the request times out in the issuing
  node's request buffer; the failure appears as the read or write timeout error in the PI error status. **Unknown** whether
  the router or the issuing Hub raises it, and the timeout length.
- Silent discard is not what software expects: the kernel handles every one of these as an error.

## Cached alias and the other windows

- The Calias size code is a 4-bit field, 0 to 64 MB, in the table above (**established**, manual p12). The PROM writes code 1
  (4 KB) at its reset entry and the kernel writes code 2 (8 KB) to every node during boot (IRIX `PI_CALIAS_SIZE_8K`). The
  first 8 KB hold the exception handlers and frames and the ARCS system parameter block (offset 0x1000); the kernel
  write-protects pages 0 and 1 of each node against the other regions.
- The size bounds **only the cached alias**. Ualias, LBoot and IAlias are fixed-size windows in other spaces and are
  not shortened by the code (the manual gives them fixed sizes and says nothing of the Calias code for them).
  Uncached nameless windows therefore stay local whatever the code says; Uncac and MSpec are not aliased at all, so
  node field 0 there is node 0. **Established** for the sizes, **inferred** for "the code has no effect on them".
- With a nonzero Calias size the PROM author recorded that accessing another node's low memory made the machine hang, and the
  IRIX bus-error handler classes a calias-range cached access with a nonzero node field as a user error. So the range test
  may apply to the offset whatever the node field is. The Hub manual describes only the node-field-0 case; the other case is
  **unknown** at chip level.

### Low memory from a second node's processor

- A cached or Uncac access to a node-0-qualified address whose offset is at or above the Calias size reaches **node 0's**
  memory from any processor. That is the documented behaviour (manual p13), and IRIX needs it: the kernel keeps node 0 in the region mask for this reason. So a model that routes a second node's
  unqualified low access (beyond the alias) to node 0 is behaving correctly. A model that sends it to the reader's own node is
  **over-routing**.
- A cached access at an offset under the Calias size (4 KB at PROM time, 8 KB under IRIX) goes to the reader's own node.
  IRIX depends on this for the exception vectors and the system parameter block, and for nothing else cached.
- The reader-local uncached forms IRIX depends on are Ualias, through the compatibility KSEG1 stores that install the
  exception handlers and the cache-error vector (next section) and LBoot (the PROM launch slots).
- There is no cached reader-local expectation beyond the Calias size; the reader-local behaviour beyond it is carried only
  by the attribute (HSpec) and not by a node field of zero. **Established** (manual p12 to p13, p21; IRIX source above).

## Origin 200: which widget numbers reach the Bridge

**Inferred** (topology plus firmware behaviour; not observed on hardware). The plain Origin 200 has no Crossbow
between the Hub and its base Bridge: the Origin200 and Origin200 GIGAchannel Owner's Guide (007-3708-002, figures
1-4 and 1-5, printed pages 6-7) draws the Hub linked directly to the base Bridge, and figure 1-5 keeps that path while
a separate link reaches the GIGAchannel cabinet's Crossbow and second Bridge (**established** for physical
connectivity only; the figures do not give a widget number). Reading that topology, the Hub's direct link carries every
outbound small-window address to the one Bridge whatever the widget-number field says, except widget 1, which the Hub
decodes locally as its own register window. So the Bridge's whole 16 MB face (registers, translation entries, PCI
configuration apertures, programmed-I/O device windows, Bridge spec rev 4.0 tables 43 and 44, printed pages 55 and 56)
would answer through widgets 0 and 2 to 15. Widget 8 stays the number firmware gives the Bridge and inventories, widget
0 is the discovery address, and a reference through widget 2 does not show a second device. A bus error on a load at
widget 2 offset `0x40_0208` (the I/O bus-error workaround address, see [Hub I/O interface](../../devices/hub/io-interface.md#a-load-to-an-absent-widget))
fits this reading (the Bridge's device window 1 has no device behind it) as well as the reading that widget 2 is
absent; the two are not distinguished by anything read. Unknown: whether the Hub itself filters on the widget number
on a direct link; would be settled by a read of a Bridge register through widget 2 on a real Origin 200.

## The reset fetch and the compatibility segment

The Hub manual and the kernel's own use point to attribute 0 for ckseg1, not attribute 3, as the rule that makes 0x1fc00000 answer with flash.

- The R10000 boot vector is in LBoot (manual p19), which is HSpec, attribute 0. So the fetch at 0xffffffffbfc00000
  (physical 0x1fc00000) reaches LBoot at offset 0x0fc00000 of the 256 MB at 0x10000000, and the processor must send
  attribute 0 for the compatibility segments (**inferred** from that statement; the processor manual does not print it).
  IRIX confirms by use: its PROM-entry macros are compatibility KSEG1 addresses, its PROM TLB entry maps
  0x1fc00000 with attribute 0 (HSpec, uncached), and the PROM source notes that the PROM is linked at its mapped address but
  physically sits at the 0xffffffffbfc00000 form.
- It is a fixed address-range decode, not a register or a node-number rule. LBoot is node-relative to the local Hub, so a
  node-number write does not move it. Memory is in other spaces (Cac, Uncac), distinguished by attribute and not by offset, so
  a memory-configuration write that puts a large bank "over" 0x1fc00000 cannot change what answers an HSpec fetch.
  **Established** for the layout; **inferred** for "attribute decides", because that is how the manual separates the spaces.
- The flash wraps. "The Hub does not decode the LBoot or RBoot space for address errors, so the FPROM can be accessed in any
  window that is mod 0 of the FPROM size" (manual p19), and the FPROM is 1 MB, so offset 0x0fc00000 reads the same bytes
  as offset 0. This settles the old question whether the top of the window is remapped or wraps (**established** for the
  Hub, manual; the Bedrock boot space is a separate question, [IP35 boot flash](../../software/firmware/ip35/boot-flash.md)).
- **Compatibility KSEG1 reaches only HSpec offsets below 512 MB**, that is Ualias (0 to 256 MB) and LBoot (256 to
  512 MB). A ckseg1 data reference cannot reach a widget (I/O space is attribute 1) or the Hub register file (widget 1).
  The 0x08200000 test the PROM page proposed would land in Ualias, local low memory. IRIX uses ckseg1 for: the exception
  and cache-error handler stores (the second processor's handler pages come from the per-CPU flip; the cache-error vector is
  "located in Ualias space", manual p21, so a ckseg1 store at 0xa0000100 is a store to Ualias), and the PROM
  launch call at 0xbfc00038. **Established** (manual plus source), no other use found in the shipped binaries
  ([PROM reading](../decode-reset-and-kseg1.md), table of uses).

## Open

| Unknown | Route |
|---|---|
| Whether a node-field-nonzero cached access under the Calias size is rejected by the Hub | read of a remote node's first page from a Hub whose Calias size is nonzero |
| What an unmatched-node access does when the region bit is set, and the timeout length | timed access to an absent node on a machine with a hole in its numbering |
| Whether other widget windows self-decode a zero node field | read another widget's identity register with a zero node field from a node with a nonzero number |
| Reset value of the node-number field | a read before any PROM store |
| The same rules on Bedrock (Origin 300/3000) | the Bedrock local-block reading; not covered by the sources above (the manual is for the Hub) |
| Which uncached attribute the processor drives for a compatibility-segment reference (0 from the boot vector sitting in LBoot, 3 from the R10000 rule on VA bits 58:57) |
