# Hub I/O interface

The Hub's I/O interface is its port onto Crosstalk (XIO). It is the block at offsets `0x400000` and up
in the Hub register space: the widget face, the protection registers, the link control, the
interrupt destination and the big-window translation entries. The census of the shipped kernel
reaches most of these offsets. The register list and the reset-value status are in
[devices/hub/registers.md](registers.md). This page covers what the public Linux SN0 Hub I/O header
adds, and what stays open.

The fields below come from the public Linux SN0 Hub I/O header, the pinned Linux tree, as machine-readable
constants in [devices/hub/registers-extra.toml](registers-extra.toml). The header gives names, offsets and
masks. It gives no access types and no reset values, so every reset here is unknown.

## Added from the public header

- **Widget identification** at `0x400000` (inferred as a whole). Revision in bits 31:28 and part
  number in bits 27:12 (established). The header's comment gives the Hub's part number as `0xc101`.
  Manufacturer number is bits 11:1 (established, value not named here).
- **Local access protection** at `0x400100` and **protection override** at `0x400108`. Offsets and
  names only (inferred). The header gives no fields and no unlock value.
- **Big-window translation entries** at `0x400160`, eight bytes apart, seven of them (established
  layout, inferred access). Bits 4:0 are the slice, bits 11:8 the target widget, bit 12 the I/O space
  bit. The header numbers the entries 0 to 6 and notes that the hardware manuals number them 1 to 7.
  Its comment says the top entry (index 6) stands in for the first small window
  because of a processor-interface bug (inferred: a software expectation).
- **Widget status** at `0x400008`: the crazy bit is bit 32, the transmit retry timeout bit is bit 9
  (established), and the transmit retry counter is bits 22:16 (see the open question below).
- **Widget control** at `0x400020`: the Hub's own widget number is bits 3:0 (established). The
  direct-connect bit is bit 17.
- **Link control and status** at `0x400128`: link-up is bit 13 (established as a mask, and the
  header names it IS_UP). The status field is bits 13:12, and the header names the value 2 WORKING
  (inferred). Other fields: warm reset bit 8, link enable bit 10, eight-bit mode bit 11, maximum
  retry bits 25:16, maximum burst bits 41:32 and null timeout bits 5:0 (established from the header's
  structure).
- **Link log** at `0x400130`: check-bit error count in bits 31:16 and sequence-number error count in
  bits 15:0 (established).
- **Interrupt destination** at `0x400138`: sent bit 28, enable bit 24, destination node in bits 15:8
  and interrupt number in bits 5:0 (established from the header's masks).

## Incoming interrupt writes from a widget

A widget raises an interrupt by writing to a Hub register. This is how the Hub treats that write (checked for the graphics pipe
and the Bridge, which IRIX programs the same way).

- **The Hub routes the write by its address, not by the widget that sent it.** Software expectation (**established** as one,
  no Hub specification held): the IRIX 6.5.7 SN Crosstalk address header gives the convention the Hub's I/O interface
  applies to a widget's request. Bit 47 set marks a register access, bits 46:38 are the destination node, the small-window field
  1 names the Hub itself, bit 23 selects remote, and the low bits are the register offset. The 6.5.30 kernel builds every widget
  interrupt address as the target CPU's node number shifted left by 38 plus 0x0000_8000_0180_0090 (the interrupt-modify register
  at PI `0x90`; the doubleword occurs once in `IP27boot/kernel.o`, in `.lit8` at +0x2f0, loaded at text 0x22cac by the helper `hub_intr_alloc` calls, which stores the sum). The kernel can pick a CPU
  on any node while the widget's target stays the master Hub, so the Hub must forward by the node bits.
- **The crossbar picks the Hub by the packet's target id.** **Established** (published, Crossbow ASIC specification rev 12.0,
  section 4.3.6, Table 26): the request queue entry's destination field is the target id and selects the link. The entry has no
  address field and no passage routes by address; that part is the text's silence, not a statement.
- **The data is the interrupt level**, with bit 8 raising and clear lowering in the Crossbow's own packets (same specification,
  section 3.1.1). The kernel's level numbers run to 127 (see `PI_INT_PEND_MOD` above).
- **Unknown:** whether the Hub applies its inbound widget access bit (`IIO_IIWA`) to an interrupt write, and what it does with a
  write whose node field is unreachable. Routes tried: the 6.5.7 headers, the kernel's Hub routines, the Crossbow and Bridge
  specifications; no Hub specification is held.

The graphics pipe's side is in the kona workspace's `devices/xg`.

## Widget numbers on a direct Hub-to-Bridge link

Origin 200 has no crossbar: the Bridge hangs directly off the Hub's Crosstalk port. Names: `WIDGETID_GET`, widget 0
identification read, `IIO_WCR` low four bits, direct connect, base widget number.

- **`WIDGETID_GET` reads no register.** In IRIX 6.5.7 it is address arithmetic: bits 31:24 of the pointer (`(addr >> 24) & 0xff`),
  the widget field of a little-window address (16 MB per widget). The widget number a device pointer carries is whatever was
  put in the pointer when it was built, so the value comes from the code that built it, not from a read. **Established**
  (IRIX source).
- **Where the number of the directly connected widget comes from.** The kernel reads the identification word of whatever
  answers little-window 0 (offset 4, 32-bit read, the part number in bits 27:12) because a direct-connect widget always
  answers at widget number 0 whatever its own number. If the part is a Bridge, the base widget number is the low four bits of
  the **Bridge's own widget control register** (offset 0x24, 32-bit read, `WIDGET_WIDGET_ID`) at widget 0. If the part is a
  Crossbow the base number is fixed at 0. Any other part panics. **Established** (IRIX source and the 6.5.30 Bridge reading).
- **No Hub register reports it.** The Hub's own widget control (`0x400020`, `IIO_WCR`) low four bits are the Hub's own widget
  number, that is the port it occupies (`hub_widget_id`), not the neighbour's. Bit 17 of the same register says the neighbour
  is a Bridge with no crossbar: the kernel then programs processor request buffer 0 (the entry for widget 0) for a Bridge,
  and otherwise for a crossbar (credit 3 for a direct connect, 1 for a crossbar). **Established** (IRIX source; kernel
  routine read on [the Hub page](README.md)). So the answer to "which Hub register reports the connected widget" is none:
  read the Bridge's widget control through widget 0.
- Link up is bit 13 of `0x400128` (`IIO_LLP_CSR_IS_UP`); the kernel checks it before reading the widget identification.
- **What the PROM's I/O discovery reads and chooses.** The PROM (CPU PROM and base I/O PROM share the routine) reads the identification word of widget 0 on
  the local Hub (offset 4, 32-bit load, with an exception handler: a fault prints "Exception while reading WIDGETID register" and discovery returns
  without finding any I/O). If the part number is a Bridge it does **not** read a number from anywhere: it picks widget number **8** (the source comment says
  any number but 0 would do, because 0 has trouble with error handling, and 8 must match what the console discovery uses), reads the identification word again
  at widget 8's window and runs the Bridge discovery there. The Bridge initialisation then **writes** that number into the Bridge's widget control register
  (the widget-id field, together with crossbar credit 3), which is where the kernel's later read of the low four bits finds it. A Crossbow instead goes to the
  crossbar discovery, and a Hub, graphics or other part number has its own arm. Established (6.5.7 source, own words); the 6.156 image was not re-read for this.
  So on a direct Hub-to-Bridge link the widget a device pointer carries is 8 by PROM choice, and nothing in the Hub reports it.

## IAlias (widget 1) and what answers it

Widget 1 of the little window is the Hub itself, in two 8 MB halves: IAlias (offsets 0x0 to 0x7fffff of the widget, physical
0x1000000) and the NASID-checked Hub half (0x800000 to 0xffffff). Each half holds the four Hub blocks at 2 MB steps:
processor interface +0, memory and directory +0x200000, I/O +0x400000, network +0x600000. A load of widget 1 offset
0x600000 is therefore the network interface's status register (`NI_STATUS_REV_ID`) of the **reader's own Hub**, never a
widget behind the link, and never Bridge identity logic (the Bridge's identity word is at offset 4 of the widget it
occupies). The node number is bits 16:8 of that word. IRIX reaches the Hub's own registers through exactly this alias
(`LOCAL_HUB_ADDR`, widget 1 plus the offset). **Established** (manual 007-3410-001 printed pages 27 to 29; IRIX source). A
widget-number dispatch that treats widget 1 as an ordinary external widget is wrong for that reason. A model that sends it to
the Bridge returns the Bridge's identity word where the node number belongs.

## A load to an absent widget

IRIX relies on a read from an unanswered widget address producing a read timeout and a bus error: its Hub error-status
workaround forces an error into the processor-interface status registers by reading a "fictitious register" at widget 2
offset 0x400208 (physical 0x2400208) with `badaddr`, which returns nonzero when the load faults. Widget 2 does not exist on
an Origin 200. The read leaves a read-buffer timeout in the PI error status for the issuing processor and the CPU takes a bus
error; the bus-error handler treats a fault at exactly that address as expected. So a load to an absent widget is a bus
error after the request-buffer timeout, not a readable value. **Established** for that address and the Origin 200
topology (IRIX source and kernel handler); other absent widgets behind a crossbar are **inferred** to behave alike (the
crossbar's own answer is not read). Related: [error reporting for a refused or timed-out write and read](README.md#error-reporting-for-a-refused-or-timed-out-uncached-write-and-read).

## Incoming DMA: how a widget's memory address reaches node memory

- **Format.** A request from a widget with bit 47 clear is a memory access; bits 46:40 are unused; bits 39:0 are a node-memory
  address exactly as a processor would form it, so "the node number sits in bits 39:32 in M mode (39:31 in N mode)" and the offset
  within the node is the low 32 bits (31 in N mode). The header calls it "a 0-extended SN0 address" requiring no conversion.
  With bit 47 set it is a register access (the interrupt writes above). **Established** (IRIX 6.5.7 Crosstalk address header).
- **Where the translation is.** None in the Hub. The kernel's Hub DMA-translation routine returns the physical address it is
  given, node number included (`nasid << 32` on IP27). Any mapping is done by the widget: the Bridge's direct-map window and
  its mapped translation entries ([Bridge](../bridge/README.md), "What comes in"). The Hub's side of mapped versus direct
  DMA is therefore one fixed transform (identity); there is no per-buffer table in the Hub. **Established**.
- **Node selection and limits.** The node is selected by the address's node field, through the network like any memory
  request; a node field naming a missing node is an address error (manual p13). Windowing is by the I/O interface's
  inbound access mask (`0x400118`, one bit per widget) and by the memory protection registers (`0x400100` local access
  protection, and the per-region page protection in the directory), not by a base and limit pair. What an out-of-range
  (beyond the node's installed memory) inbound address does is **unknown**: no code issues one, and the II error
  interrupt path (level in `0x400138`) is the only reporting route the kernel programs.
- Whether a particular emulator models an incoming DMA path is outside this page.

## Open

- **Entry 0 and entry 6 overlap the census.** The census has `hub_piomap_alloc` at `0x400160`
  under an inferred name, and a write-only register `mlreset` at `0x400190`. The header's entry 6 is
  also at `0x400190`. One reading is wrong for that offset. A Hub specification, or a read of the
  offset with its writer identified, would settle it.
- **Transmit retry counter width.** The header's mask gives seven bits (22:16), and its bit-field
  structure for the same register gives eight bits (23:16). The width stays open until a Hub
  specification settles it.
- **Interrupt destination node width.** The reviewed header has only masks for this register: eight
  bits for the node and six for the number. A wider reading is not in this tree and is not
  confirmed here.
- **Link status values other than WORKING.** The header names no other value of bits 13:12, and the
  meaning of the warm reset bit at the far end of the link is not in this source.
- **Reset values** of every Hub I/O register: unknown. No public source in this repository states
  them. A read of each register on a Hub before firmware writes it would settle them.
