# Hub I/O interface

The Hub's I/O interface is its port onto Crosstalk (XIO). It is the block at offsets `0x400000` and up
in the Hub register space: the widget face, the protection registers, the link control, the
interrupt destination and the big-window translation entries. The census of the shipped kernel
reaches most of these offsets. The register list and the reset-value status are in
[devices/hub/registers.md](registers.md). This page covers what the public Linux SN0 Hub I/O header
adds, and what stays open.

The fields below come from the public Linux SN0 Hub I/O header, the pinned Linux tree, as machine-readable
constants in [devices/hub/registers-extra.toml](registers-extra.toml). The header gives names, offsets and
masks. It gives no access types and no reset values. Resets that appear in `registers.toml` come from the IRIX register table (software expectation, see
[Hub reset expectations](README.md#reset-expectations)); the hardware reset of every register is unknown.

## Added from the public header

- **Widget identification** at `0x400000` (inferred as a whole). Revision in bits 31:28 and part
  number in bits 27:12 (established). The header's comment gives the Hub's part number as `0xc101`.
  Manufacturer number is bits 11:1 (established, value not named here).
- **Local access protection** at `0x400100` and **protection override** at `0x400108`. Offsets and
  names only (inferred). The header gives no fields and no unlock value.
- **Big-window translation entries** at `0x400160`, eight bytes apart, seven of them (established
  layout, inferred access). Bits 4:0 are the slice (the Hub page, reading the kernel's use, takes them as Crosstalk address bits 33:29), bits 11:8 the target widget, bit 12 the I/O space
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
  What settles it: a Hub specification, or on a two-node system a widget interrupt aimed at the far node, read as a write to the far node's pending-interrupt register (with the inbound-access bit set and clear), and one aimed at a node number no router table reaches.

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
  Crossbow the base number is fixed at 0. Any other part panics. **Software expectation** (IRIX source and the 6.5.30 Bridge reading).
- **No Hub register reports it.** The Hub's own widget control (`0x400020`, `IIO_WCR`) low four bits are the Hub's own widget
  number, that is the port it occupies (`hub_widget_id`), not the neighbour's. Bit 17 of the same register says the neighbour
  is a Bridge with no crossbar: the kernel then programs processor request buffer 0 (the entry for widget 0) for a Bridge,
  and otherwise for a crossbar (credit 3 for a direct connect, 1 for a crossbar). **Software expectation** (IRIX source; kernel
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

## Firmware, driver and manual evidence for the I/O interface (software expectation unless stated)

Read from PROM 6.156, IRIX 6.5.30 and public Linux and OpenBSD code, plus the published Crossbow (rev 12.0) and Bridge (rev 4.0)
specifications. No value here is an observed Hub register read; the register file's reset values for this unit come from a
vendor table with no measurement.

**Widget identification.** The reset `0x1c101048` implies manufacturer `0x24` from the IRIX table. The Hub part number `0xc101`
comes from two Linux headers, the I/O header comment and OpenBSD's crosstalk table, which lists the Hub under manufacturer `0x36`
(grouped with Bridge and Heart; XBridge and PIC are under `0x24`). Neither is a measurement, so the manufacturer field is
inferred. Bit 0 reads one by the common widget-ID convention (the Bridge and Crossbow specifications state the lowest bit is always
set; Linux calls it reserved).

**Widget control (`0x40_0020`).** IRIX's `hub_widget_id` (`0xc00000000001d64c`) reads the low four bits once per node and programs
that value into every Bridge it masters as the interrupt and DMA target widget, while the node PROM's Bridge setup uses a
slot-to-widget table that gives `0xa` on an Origin 200, and Linux v7.2-rc7's `xtalk_probe_node` (unchanged since v5.10) hard-codes master widget `0xa` for a direct
Bridge. The field is therefore read as the Hub's Crossbow widget number (`0xa`; inferred); the reset reading of 1 is inferred from the
address map (Linux reaches Hub registers through widget 1). The reset in the register file (`0x4001`: widget 1, credit 2) does not
reconcile with `0xa`, and the 8 that the PROM gives the Bridge ([widget numbers on a direct link](#widget-numbers-on-a-direct-hub-to-bridge-link)) is the Bridge's own
number, not this field's. No held code writes the field (the census shows two reads), so what sets it to `0xa` on an Origin 200 is unknown. Would be settled by
reading `0x400020` on a Hub straight after reset and again after the PROM, or by the Hub specification.

**Protection and access windows.** Local access protection (`0x40_0100`): the PROM writes all ones. The override (`0x40_0108`) is
unlocked by `0x5347_4972_756c_6573`, the same string that unlocks the processor, network and memory protection. Outbound widget
access (`0x40_0110`) is 16 bits (bit 0 widget 0, 15:8 widgets 8 to 15, 7:1 reserved); the PROM writes `0xff01`; IRIX zeroes it only
while programming PIO request buffers and then restores it. Inbound (`0x40_0118`): the PROM writes `0xff01` twice and IRIX only
reads. The inbound device error mask (`0x40_0120`) is 64 bits, one per device of widgets 8 to 15 at bit `8 * (widget - 8) + device`;
IRIX clears bits to shut a device off and sets them to re-enable; no firmware writes it. The resets of 0 for the outbound and
inbound registers come from the IRIX table only and are unknown.

**Link control (`0x40_0128`).** Bit 13 is link-up (Linux `IIO_LLP_CSR_IS_UP`, `0x2000`); IRIX's error-interrupt arming and link-up
query test bit 13 alone, and a clear bit goes down a path that clears link-enable bit 10 and returns without arming. Bit 12 and the
four values of bits 13:12 are unknown. Bit 10 (link enable) is writable (IRIX does a load-modify-store). Bit 8 is a warm-reset
trigger that behaves as a one-shot (reads zero; inferred): the PROM sets bit 8 in its reset vector (`0x1fc0230c`) and then sets link
enable by read-modify-write (`0x1fc453a8`), which a bit that read back set would turn into a second warm reset; on the direct-Bridge
path the PROM writes bit 8 set twice, 10 ms apart, never clear (`0x1fc44cdc`); IRIX 6.5.30 sets it in `do_powerfail_wars`
(`0xc00000000003eb4c`). The Crossbow specification ("Reset of Device", pp. 132 to 133) says a warm-reset pattern resets the Crossbow
core, sends warm resets on every link and makes the link layer ignore further resets for 1024 cycles; the Bridge specification section
7.5 (p. 89) drives core reset from the LLP link reset; the Crossbow separates a received warm reset (p. 103) from a send-warm-reset pulse
used "instead of LinkReset line" (p. 126). That Hub bit 8 sends the warm-reset pattern once per write is inferred. Unknown: the link
state encoding, and whether an inbound Crossbow per-link reset clears the Hub-side transmit buffer and protocol state and restarts width
negotiation, and what non-LLP Hub state it retains; would be settled by a Hub-side LLP specification or a captured link reset.
Link log (`0x40_0130`): on IRIX 6.5.30 a periodic hub error-statistics capture (about once a second, measured on a hung 6.5.30 boot)
reads the log, writes 0 to clear it and a companion routine evaluates the accumulated error rate (whether it acts is not established).
Fields: max burst 41:32, max retry 25:16, 8-bit mode bit 11, null timeout 5:0.

**Interrupt destination (`0x40_0138`).** 29 bits: sent 28, enable 24, node 16:8 (nine bits), level 6:0 (seven bits); 27:25, 23:17 and 7
reserved. IRIX's `hubii_eint_init` composes `level & 0x7f`, `(node & 0x1ff) << 8` and enable bit 24, which supports the nine-bit node
that the Open list below calls unknown (software expectation: the kernel composition, not a hardware limit). Bedrock widens the number
to eight bits and the node to eleven while keeping enable 24 and sent 28. Linux defines the Hub interrupt domain at 128 entries and maps
second-bank bit n to n + 64; the Hub's own error interrupt conventionally sits in the second bank.

**Widget status (`0x40_0008`).** 33 bits: bit 32 crazy; 23:16 transmit retry count (eight bits per the structure, the IRIX macro masks seven at
22:16; the structure sums to 63 bits with one undefined bit above the outstanding-request count, which puts it at 3:0); bit 9 retry max
(cleared by writing ones); 6 tail timeout; 5 credit timeout; 3:0 outstanding requests (inferred). The register file places the
outstanding-request field at 4:1 with a note that the structure may instead place it at 3:0; both are inferred and the structure sum
favours 3:0. The PROM writes zero to it once at each power-on (observed).

**Big-window translation (`0x40_0160 + 8n`, n = 0 to 6).** 13 bits: bit 12 clear = memory space, set = I/O space (Linux and IRIX say
"I/O space", OpenBSD "device space"); 11:8 target widget; 4:0 crosstalk address bits 33:29. SGI's manuals number the windows 1 to 7. A
processor's big-window address carries the destination node in bits 39:32 and the Hub whose programmed node number matches answers; only
the IAlias window is unchecked (Programmer's Reference 007-3410-001 p. 29 and Figure 3-5 p. 33; established for the manual). Software
entry six is the widget-zero redirect: widget 0, offset 0, memory space (bit 12 clear), confirmed from IRIX 6.5.30 live code (comment:
memory mode, widget zero, offset zero) and Linux (compiled out); OpenBSD's large-window routine programs memory space while its author
comments that he does not understand why, and it reads through entry six expecting it already set up. The only I/O-space write in the
corpus is an IRIX error-injection file programming window 0, widget 10 on a peer node; the firmware helper writes map-to-I/O for window 0
with a variable widget when probing the peer Hub, a different purpose. OpenBSD's allocator treats an entry with a zero widget field as free
(so a reset of 0 is expected), reads each entry back after writing and skips the redirect entry by index. A disabled window holds invalid
widget number 3; IRIX 6.5.30 `hub_piomap_free` writes `0x300` (widget 3, memory space, offset 0). Linux v2.6.30's disable macro has its
arguments crossed (window and space bit swapped) so it effectively writes entry 0 with the invalid widget; shipped IRIX 6.5.30 does not
call it. Unknown: what the two spaces mean on real crosstalk (whether a widget answers its registers in both halves); would be settled by
reading the same widget register through each space with a programmed window on a real Hub.

**Incoming address classes.** A memory request carries the system address in bits 39:0, with the node at 39:32 in M mode (39:31 in N
mode); bits 46:40 are an alias space the Hub ignores (established for M mode from 007-3410-001 p. 36 Figure 4-1, p. 37 Figure 4-2; the
Hub ignores bits 37:32 of an I/O-view address, p. 39 Figure 4-4; software zeroes bit 46 in the I/O view, p. 38 Figure 4-3 footnote; not
established for N mode). The page rates bit 47 and the node field bits 46:38 of an incoming I/O address from the IRIX address header; the
manual figures do not establish that node field, so treat it as software expectation. Linux's macros put the small-window widget in bits
27:24 and the big-window index in 30:28 (31:29 in N mode); Hub registers are reached through small window one at offset `0x800000` for the
explicit-node form (bit 23 selects remote); register bits 22:21 select the unit (`0x200000` memory, `0x400000` I/O, `0x600000` network;
inferred). The generic 32-bit widget-ID access at slot offset +4 does not establish the conversion to I/O interface offset `0x400000`:
unknown. The firmware's peer-Hub identity probe programs big-window entry 0 with the peer widget, zero slice offset and I/O-space selection,
then does a 64-bit read at the CPU big-window base + `0x01000000` + network offset `0x600000`, giving bit 47 set and low address
`0x01600000` (node field zero, big window zero, small window one, local); stock PROM 6.156 reads network offset `0x600000` at nine sites
(census) (inferred).

**Enable mask and error clear.** Bit 12 of `0x40_01e8` clears a precise-error latch (write-only; inferred), not only bits 8, 4 and 0 (the
"shut down due to error" names). IRIX reads them: `hubii_eint_handler` (`0xc000000000034ff4`) tests bits 0 then 4, `hub_xp_error_handler`
(`...27778`) masks `0x11`, and `bte_error_handler` (`...3abb4`) sets bits 8 and 0 (`ori 0x101`) and stores back (`...3abcc`) after reading
`0x40_01f8`; Linux names bits 0, 4 and 8 as state. Unknown: the effect of storing a one; would be settled by provoking an engine error,
reading `0x40_01e8`, storing back and rereading. The error clear register (`0x40_01f8`) clears the matching latch including the
unrecoverable-state bit in widget status; real firmware writes it three times per boot (observed count; write-one-to-clear inferred).

**Timeouts and request buffers.** Crosstalk timeout (`0x40_03b8`) is bits 7:0 (Linux Hub init writes `0xff`) and prescale (`0x40_03c0`)
bits 23:0 (Linux writes `0x800`); Linux's comment sets the coherent-request timeout at 5 ms so it fires before the processor interface's
own 10 ms timeout. After the engine error path writes pending, flush and buffer number to `0x40_03b0`, IRIX's following spin-wait reads a
different Hub offset (`0x1_0000`) because it uses the pending-bit constant as an address (an IRIX bug; the IFDR workaround is compiled into
every SN0 kernel and runs unconditionally, not gated on Hub revision). The coherent request buffers are fifteen slots (0 to `0xe`) of four
registers each (A to D); real firmware writes 0 to all eight of two sets early on every boot (observed) and reads slots 7 to 14's C
register four times each as a diagnostic sweep (observed); C holds per-transaction metadata (read count, priority, byte enables, response
flags) and each buffer's first register carries a credit count at bits 7:0 (inferred).

**Ownership and message path (established, Theory of Operations 007-3439-002 Figure 3-2, printed pp. 78 to 79).** When two Hubs share one
Crossbow, remote access relays through the owning Hub. Each Hub interface has input and output FIFOs split into request and reply queues; an
empty FIFO may be bypassed; separate request and reply capacity is part of the deadlock boundary. Local and remote I/O flow through the
processor and I/O interface queues. The II register `0x40_0208` bus-errors when read; the old workaround address is physical `0xffff_ff00`,
outside the 8 MB Hub register window; PROM 6.11 reads it in a fault guard and Linux defines both addresses; OpenBSD 7.9 defines neither.

**Deallocation and queue-depth registers: what a read must show (software expectation, IRIX 6.5.30 and PROM).**
These are polled, so the read value matters more than the write.

- `0x40_0388` (PIO table entry deallocation): software writes the widget number with the pending flag, bit 4; the Hub clears the
  flag when the entry is free. A kernel debug assert and a PROM spin-wait both read it expecting bit 4 clear.
- `0x40_0390` (CRB entry deallocation): the error path writes the pending flag (bit 4) with the CRB number and loops until bit 4
  reads clear, so a register stuck set hangs the error path.
- `0x40_0398` (I/O FIFO depth): a workaround for a CRB timeout defect reads the maximum-reply-pointer field and wants it at
  most `0x28`; a larger value prints an "upgrade your PROM" message and the code rewrites the field. The check is compiled into every
  SN0 kernel and runs on every boot regardless of Hub revision.
- `0x40_03a8` (CRB management): read for the valid-CRB bitmap, and read-modify-written at boot to program count fields. A zero
  bitmap makes the merge-clean routine iterate nothing.
- `0x40_03b0` (CRB control): the block-transfer error path writes pending, flush and CRB number. Its following spin-wait reads Hub
  offset `0x1_0000`, not this register (the pending-bit constant used as an address; IRIX defect).
- `0x40_03a0` (arbitration parameters): no IRIX path reads or writes it.
- `0x40_0150` and `0x40_0158` scratch registers: Linux names four sub-fields in bits 35:0, so only bits in `0x0000000f00f11fff` exist
  (inferred that the missing bits read zero; the header does not say).

Across the boot and error paths, IRIX tests Hub status, error, pending and depth registers for a bit to clear (idle, complete,
drained) or for a valid bit, and never spins waiting for a Hub bit to become set (software expectation, from a survey of the Hub
driver and error path). The processor-interface error block at `0x40_0400` to `0x40_04b8` follows the same pattern: a clear valid
bit means no error recorded.

The Hub's crosstalk link state (`0x40_0128` bit 13) and the Network interface's link-up bit (see [Hub network interface](../hub_ni/README.md))
are two separate links in two units: the first goes to the Bridge, the second to the peer Hub through CrayLink. A single-module machine has
the Bridge link connected and no CrayLink peer; a two-module Origin 200 has one. Reset values of both state fields are unknown.

OpenBSD's large-window routine writes no entry six; it reads it expecting the firmware to have set it. Its author's comment says he does not
understand why memory space rather than I/O space works, and he kept memory space (software expectation).

**Firmware writes seen on every boot.** The stock PROM writes zero to `0x40_0008` once per boot and writes
`0x40_01f8` three times (observed on the Origin 200 PROM). Neither write has a documented effect with no error latched.

Unknown (not on the register file): the resets of all I/O interface registers; whether a narrower read at the bus-error register fails;
wstat bit placement; the manufacturer code; the width of the undefined retry field; the source of the widget-control reset; the short
widget-ID mapping; the N-mode alias. Would be settled by an I/O interface register dump from a freshly reset Hub and a Hub specification.

## Graphics node and widget map (`IIO_IGFX_0`, `IIO_IGFX_1`)

Two registers at `0x40_0140` and `0x40_0148` route a graphics widget's write responses, as credits, to a processor slot's
graphics credit counter (see the processor interface's graphics flow-control section).

- Layout (established, SN0): widget number 3:0, node number 12:4 (nine bits), processor slot 16, valid 20. Source: the
  `IIO_IGFX_INIT` macro and field constants in the public Linux SN0 `hubio.h` (lines 116 to 134 at the 2.5.40 history tag,
  commit `7570df54ef8c`), which the v7.2-rc7 header repeats unchanged.
- IRIX dependence (established, binary reading): the IRIX 6.5.30 flow-control attach, `gfx_flow_attach_me` in the `IP27boot`
  graphics object `gfxs.a(gfx_flow.o)` (SHA-256 `70f668a5a117d389f093a524a8a349c061698c7caa3b7d106946e14e09f21af0`, object
  offsets `0x794` to `0x7e0`), writes the valid bit, the attaching processor's slot, its node and the pipe's widget number into
  the entry the flow owns on the pipe's master node. Detach writes zero (`0x86c`). In doubleword credit mode IRIX uses only
  the first entry.
- The succeeding chip (established for it, inferred for SN0): the public Linux 2.5.40 SN1 header describes the pair as matching write responses
  from a graphics widget to the processor that started the operation and converting them to that processor's graphics
  credits (`hubio.h` lines 1290 to 1296). SN1 moves the node to bits 12:5, adds a processor-interface bit at 4 and drops
  the valid bit (`hubio_next.h` lines 93 to 109).
- Unknown: what the Hub does with a response from a widget no valid entry names.
- The pair routes returned credits, not interrupts (inferred). The SN1 header and the IRIX attach routine describe only the write-response and
  credit path, and no source held ties the pair to interrupt delivery; a reading that the pair directs graphics interrupts has no source behind it.

## Open

- **Entry 0 and entry 6 overlap the census.** The census has `hub_piomap_alloc` at `0x400160`
  under an inferred name, and a write-only register `mlreset` at `0x400190`. The header's entry 6 is
  also at `0x400190`. One reading is wrong for that offset. A Hub specification, or a read of the
  offset with its writer identified, would settle it.
- **Transmit retry counter width.** The header's mask gives seven bits (22:16), and its bit-field
  structure for the same register gives eight bits (23:16). The width stays open until a Hub
  specification settles it.
- **Interrupt destination node width.** Settled above in favour of nine bits for the node and seven
  for the number; the header's eight-bit and six-bit masks have no executing user. What a Hub
  specification would add is the reset value.
- **Link status values other than WORKING.** The header names no other value of bits 13:12, and the
  meaning of the warm reset bit at the far end of the link is not in this source.
- **Reset values** of every Hub I/O register: the register file carries the IRIX table's values (software expectation); no hardware read
  or Hub specification states them. A read of each register on a Hub before firmware writes it would settle them.
