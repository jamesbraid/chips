# Bedrock I/O interface (II)

The I/O interface is the Bedrock's crosstalk port: the unit a crossbar or XBridge talks to, and the unit that
processor programmed I/O to widgets leaves through. It also holds the two block transfer engines (BTEs). Its
register layouts, with a grade on each field, are in [devices/bedrock_ii/registers.toml](registers.toml); the
generated reference is [devices/bedrock_ii/registers.md](registers.md). The chip-level context is in
[crosstalk-host-ends.md](../crosstalk/host-ends.md), and the internal crossbar is in [bedrock-crossbar.md](../bedrock_xb/README.md).

No Bedrock specification is held. The sources are the SN1 register headers in the public Linux 2.5.40 tree, the
public Linux ia64 consumers, OpenBSD's SGI crossbar code, the out-of-tree Linux MIPS IP35 port, and two SGI
manuals (the Origin 3000 System Architecture, 108-0240-002, for the unit's role, and the Origin 300 field
diagnostics, 108-0264-004, for its vocabulary). IRIX 6.5.30 kernel behaviour and the stock IP35 PROM 6.210 come
from disassembly, which is a software expectation and not a hardware read. The register offsets were checked against the
Linux 2.5.40 header (`include/asm-ia64/sn/sn1/hubio.h` in the `references/code/linux-2.5.40` pin); the disassembly statements
below were not re-read since they were written and are unverified. The widget part numbers `0xc104` and `0xc105`, the window
base `0x1c00000` and the request-buffer field meanings are not recorded, because their only basis was a note of another
project, not a binary read here. Route for those: read the IP35 kernel's I/O error scan and widget probe in full.
Every fact below is graded in the defs file or here.

Reset fetch, the compatibility segment (ckseg1) and the Bedrock node number, as the PROMs and IRIX use them: [platforms/decode-reset-and-kseg1.md](../../platforms/decode-reset-and-kseg1.md).

Also searched as: IIO scratch, `IIO_SCRATCH_REG0`, `IIO_ISCR0`, `0x400150`, Origin 350, Origin 3000, Tezro.

## Scratch registers 0 and 1 (`+0x400150`, `+0x400158`)

Questions asked: does `IIO_SCRATCH_REG0` have a read side effect, and what do bits 4 and 5 mean in the node-local reset handshake?

- **No read side effect is documented or used.** The shipped IRIX 6.5.30 header calls both registers plain scratch storage with "all bits
  available" (the mask is all ones) and defines no alias, clear-on-read or test-and-set form for them. The aliases (write-if-zero,
  read-set-if-zero) belong to the local block's scratch registers ([local block](../bedrock_lb/README.md)). The PROM does 64-bit loads and read-modify-writes of scratch 0
  with no side effect assumed. Established for the header and PROM use; whether silicon adds a side effect is unknown.
- **Reset.** The PROM's register table gives reset 0 for both ([registers.toml](registers.toml)), so a reset (or power-up) leaves no presence bits.
- **What the PROM stores in scratch 0** (all established from the PROM 6.210 stores, address `0x1400150` locally or `0x9200000001400150`):
  bit `0x10 << slice` for each processor slice that has published itself (bits 4 and 5: slices 0 and 1, the two slots of interface 0; bits 6 and 7:
  slices 2 and 3 of interface 1); bit 1 is ORed in by the main routine when a saved PROM setting that disables the I/O interface exists. A processor is the lead only if no
  lower slice's bit is set ([lead test](../../platforms/ip35/prom-lead-test-and-shared-uart.md)); the publication, the lock and the waits are in [multiprocessor start](../../platforms/ip35/prom-multiprocessor-start.md).
- **Scratch 1** (`+0x158`) carries the cross-interface rendezvous flags: bit 0 for the first interface's processors, bit 1 for the second's ([presence poll](../../platforms/ip35/ip35-prom-mp-presence-poll.md)). **Bits 4 and 5 of `+0x158` have no meaning in PROM 6.210**: its only two sites that build this address (`0x1fc69024` and `0x1fc690f0`) test, set and clear bits 0 and 1 and nothing else, and no other code in the image loads or stores `+0x158` (searched for the address built from its halves and as a literal). The bits the question describes are bits 4 and 5 of scratch 0 (`+0x150`), the presence bits of slices 0 and 1. Established for the PROM; whether the kernel uses scratch 1 was not checked, so what bits 4 and 5 mean there is unknown (a read of `+0x158` after IRIX boots would show them).
- **What a local reset must do.** Nothing is known to be required of these registers by hardware: the PROM clears local-block scratch 0 and 1 itself on its cold path and
  treats a set presence bit as "that slice is alive" at the moment it reads. Whether a hardware reset clears the II registers is a software expectation from the PROM table only.

## Block transfer engines

Each engine has six registers (length and status, source, destination, control, notification address and
interrupt address). Lengths are in 128-byte cache lines, and the 40-bit addresses have their low seven bits zero.

- The header describes the protocol. A legitimate write to length-status sets busy, clears error and loads the
  length. The hardware decrements the length as each line completes and clears busy at the end. Software writes
  busy with the length first, then source, destination, notification address and control. Writing the control
  register starts the transfer. Reading it ends any transfer in progress, and stopping one engine can disturb the
  other. These are inferred from the header's comments; the header does not give a timing.
- Whether busy is ever visible after a start, and how fast an engine moves data, are unknown. No source gives
  either.
- The notification address receives one completion write, which carries the final length-status value. The
  header's text calls this a write-invalidate.
- The public Itanium consumer sets its notification line to all ones, programs the transfer and then waits for
  the line's busy bit to clear. It also copies length-status into the line itself after a delay. Its comment
  says this works around notification failures seen on real SN0 and SN1 hardware. That report is the only
  hardware evidence for it, and it is not reproduced here, so the failure's cause and its effect on the Bedrock
  are unknown.
- The public Itanium tree's copy routine has no caller at the reviewed tag. The engines are set up and never used
  there.
- The stock IP35 PROM's hub check (disassembly) fills four 512 KiB buffers, starts engine 0 and then engine 1 with
  two back-to-back stores, and polls processor interface 0's pending register for engine 0's level alone. It then
  compares both copies. It passes when engine 1's copy lands before the second compare reads it. That engine 1
  finishes shortly after engine 0 is an inference from the two stores issuing together. No source gives the
  engines' throughput, so the check's timing margin is unknown.
- The completion interrupt goes where the engine's interrupt-address register says. The PROM check programs that
  register; no public consumer does.
- The header's poison bit has no effect described in any public source. Its behaviour is unknown.

What would settle the engine questions: a throughput measurement and a read of busy after a start on an
Origin 300, and a failure case from the vendor's diagnostics (none held).

## Processor PIO and widget access

- Local access protection resets with every region permitted (the header states this, without a number); the PROM register table gives `0x0fffffffffffffff`, sixty set bits (software expectation; whether bits 63:60 read set on silicon is unknown). A processor PIO is performed only when the
  requester's region bit is set; otherwise the access gets an error response. A widget PIO also needs its outbound
  widget bit.
- The protection override register takes a 64-bit ASCII key, which sets the writer's own region bit. The header
  union gives only nine bits for the same field. Nothing public writes it, so the field's width is unknown. A write
  through the local alias does nothing.
- The stock PROM sets the outbound and inbound widget masks to enable widget 0 and widgets 8 to F (disassembly). It
  does not write the inbound device error mask, as far as the disassembly reaches. The disassembly does not decode a
  compressed PROM segment, so a store there is not ruled out.
- IRIX never writes local access protection or the inbound mask. It saves the outbound mask, writes zero, programs
  the PIO request buffers and restores the saved value (disassembly). Unregistering a PCI device clears its device
  bit; registering one sets it.
- Inbound requests from a widget pass only when the widget's inbound bit and the requesting device's bit are both
  set. The header defines a device as an individual DMA master hosted by a widget. A request that carries no device
  number has no source for that bit. The header says its device fields assume a transaction number of 0 to 7, the Bridge-centric
  case. The inbound device error mask (`+0x400120`, the `II_IIDEM` table entry) is eight bytes, one per widget 8 to F with widget 8 in the low byte (established, header layout).
  IRIX 6.5.30's `hub_widgetdev_enable` (kernel `0x38c8c`) sets bit `(widget - 8) * 8 + device` of that word, taking the device number from its
  caller, which is the PCI device number as the PCI layer passes it (the callers were traced: no object of the 6.5.30 IP35 boot set other than the Crosstalk layer's wrapper and the kernel's provider table names the routine, so the PCI layer's call, if any, goes through a function pointer and the caller is not found; software expectation). The Bridge
  puts that same device number in the low three bits of a write's transaction number (0x10 plus device for PCI writes, 0x18 plus device for interrupt
  writes, next item), so the II most likely selects the bit with transaction number bits 2:0 for those requests (inferred). What the II
  does with a read request, whose transaction number is a response buffer number, or with a non-Bridge widget is unknown; a Bedrock specification or a
  device-to-bit capture on an Origin 300 would settle it.
- The Bridge specification (revision 4.0, page 88) sets read transaction numbers to the read response buffer number
  (0 to 15), PCI writes to 0x10 plus the device number and interrupt writes to 0x18 plus the device number. The
  II's use of those numbers is not described in any public source.
- Destination credits (widget control bits 15:13): during crossbar bring-up the stock IP35 PROM 6.210 writes 4 when the
  crossbar is integrated (part `0xd000` or `0xd100`) or is a Crossbow of revision code 3 or later, else 3 (PROM
  disassembly, software expectation). See the credit rules in
  [Crosstalk host ends, credits](../crosstalk/host-ends.md#46-credits) and the per-link credit in
  [Crosstalk packets, packet buffers](../crosstalk/packets.md#6-credits-and-flow-control).
- Widget control bit 17 (direct connect): PROM 6.210 stores nothing to widget control. A direct-address search for `+0x400020`
  in its three forms finds three reads and no store (see [the host port page](../../platforms/ip35/prom-host-xio-port.md)), and a
  constant-tracking scan of the whole decoded image found none; an address built at run time from a node number is not covered by either
  search. The register's table reset is `0x4011`, bit 17 clear. IRIX 6.5.30 only reads
  the bit, to choose credit 3 (set, Bridge assumed) or 1 (clear, Crossbow assumed) for widget 0 ([graphics attach](../../platforms/ip35/graphics-widget-attach.md)).
  Software expectation; no read shows the bit set.
- A PIO to the node's own crossbar port: the PROM's port scan (`0x1fc4bdec` calling `0x1fc4f3ec`) accepts a port by flags in the
  crossbar's per-port register words (`+0x114` and `+0x13c` from the crossbar base, plus 64 bytes per port) and has no case for the hub's own
  port number, which the PROM reads from widget control bits 3:0. Those words say which links are alive, not what a processor store addressed to the
  hub's own widget number does, so the question stays unknown (software expectation for the scan, unknown for the hardware).
- What a refused inbound request produces (an error response, a discard, or an interrupt) is unknown.
- Inbound device error mask (`+0x400120`): the header says its bits are set by writing one. IRIX clears a device by writing back the old
  value with that device's bit cleared. Under write-one-to-set that write clears nothing. Which behaviour the hardware has is unknown. A read of the mask after the same write on an
  Origin 300 would settle it.
- The misc error mask (`0x4001e8`) is write-one-to-set in the header. The companion header calls bits 0, 4 and 8
  shut-down flags, and the IRIX error handler reads them that way. The register description and the later chip's
  recovery write both say a source is re-enabled by setting its bit, so the bits read as enables. The PROM register
  table lists 0x111 (widget 0 and both engines enabled; software expectation); that the bits mean "enabled" is inferred
  from the recovery write. A read after PROM hand-off on an Origin 300 would settle the value.

## Link control and the PROM's link test

- Bit 13 of link control and status is link up. Both public Linux ports skip the node's crosstalk when it is clear.
  Bits 12 and 13 are the two-bit status field, and the meaning of its other values is unknown.
- The stock PROM reads the register first and tests bit 13 before it touches widget 0 (disassembly). With bit 13
  clear it skips every widget 0 access. With bit 13 set it reads widget 0's identification and, for a crossbar or
  bridge part, writes 0xff to widget 0's registers at offsets 0x84 to 0xbc. On either path it writes the register back
  with bit 8 set.
- Bit 14 (remote power) is named in the header with no text. Its meaning is inferred from the name only.
- With the I/O brick off or held, bit 13 is inferred to read zero. The public architecture guide says a link whose
  send logic stopped at its retry limit stays stopped until it is reset, so a link that was up before the brick was
  switched off may read down until a reset. The value with a cable to a powered-off brick, and with no cable at all,
  is unknown. Settling both needs a boot print of the link status from a C-brick with the cable absent, and another
  with it joined to a powered-off brick, or the status-field text in the II specification.

## Interrupts

- The II's own error interrupt uses the destination register. Its PI select picks one of two hard-coded addresses
  on the named node: `0x1800090` for PI0 and `0x1a00090` for PI1 (header). Forwarded-interrupt pending bits 32 and 33
  record the forwarded ones, and error clear bits 30 and 31 clear them.
- The header defines no decode from a widget-side address to a hub unit, so whether an inbound widget write to
  either address reaches the interrupt-pending register is unknown.

## Widget status layouts differ between the II and the crosstalk widget layout

The generic crosstalk widget status puts its pending count in bits 4:0 and a receive count in 31:24. The II's
status puts pending in bits 3:0 and has no receive count. The generic control register has its credits in 15:12,
and the II's in 15:13. Which layout a crosstalk read of widget 1, offset 0x8 or 0x20, returns is unknown. No
consumer reads either through crosstalk. A read of those two offsets from a second node's crosstalk window on a multi-node
system, or the II specification, would settle it.

## DMA routing

The node number for a request with crosstalk bit 47 clear is in bits 39:33 on the SN1 chip. No public header
decodes it. The only public crosstalk memory-address text is the SN0 form with the node in bits 39:32, which is
stale for the Bedrock, so the routing stays unknown until a second node exists to test it.

## Reset values

Ratings: the header states only that every region of local access protection is permitted at reset, with no number. Every
value below is the PROM's register table, a printed PROM line from a real machine, or an inference; none is a hardware read of a
register that firmware provably never wrote.

| Register | Value | Rating and source |
|---|---|---|
| local access protection | `0x0fffffffffffffff` | software expectation (PROM 6.210 register table); the header says only that every region is permitted |
| scratch 0 and 1 | 0 | software expectation (the PROM's register table) |
| widget identification | part `0xc110`, manufacturer `0x24`, revision as the local block | inferred (but an Origin 350 OpenBSD boot prints revision 3 from this word, while the local block's field reads 1 or 2, so the two revisions need not match: [bedrock_lb](../bedrock_lb/README.md#identity-and-node-number)); `0x24` is bits 11:1 of the PROM-table resets `0x1c110049` and `0x23012049` (see [the manufacturer code](#manufacturer-code-0x24-or-0x036)) and the IRIX 6.5.7 source's Hub register description gives the same `0x24` for the Hub's widget identification; the public widget tables' `0x036` is a vendor grouping that no hardware read backs (see [the manufacturer code](#manufacturer-code-0x24-or-0x036)), and the chip's own word is unobserved |
| widget control | port field 0xa, bit 17 clear | observed: the PROM's verbose print on a real Origin 300 shows the hub attached as widget 0xa and link 10 as master. The PROM register table's reset is `0x4011` (port field 1, tag mode set, destination credits 2, bit 17 clear; software expectation), so `0xa` is what the PROM leaves, not the table's reset |
| link control and status | `0x3fc03ff040a` | software expectation (PROM 6.210 register table, entry `II_ILCSR`): null timeout 10, link enable set, maximum retry `0x3ff`, maximum burst `0x3fc`, link status clear. The printed values below are a later state |
| outbound widget access, inbound widget access | 0 and 0 | software expectation (PROM 6.210 register table, entries `II_IOWA` at image offset `0x15fa90` and `II_IIWA` at `0x15faa8`). The PROM then writes `0xff01` to both (widget 0 and widgets 8 to F), so a guest after PROM start sees them enabled; the value on silicon before any store is unknown |
| inbound device error mask (`+0x400120`) | all ones | software expectation (PROM 6.210 register table, entry `II_IIDEM` at image offset `0x15fac0`); no store to it was found in the decoded part of the PROM, so a guest after PROM start sees the table value; the value on silicon is unknown |
| miscellaneous error mask | `0x111` (widget 0 and both engines enabled) | software expectation for the value (PROM 6.210 register table, entry `II_IMEM`); that the bits mean "enabled" is inferred from the register description and a later chip's recovery write |
| translation entries | unknown | a fresh entry reading widget 0 is a model choice |

The link control and status word the PROM prints is not a reset value: the PROM prints `0x3fc0fff6403` on an Origin 300 (data-available select 3) and `0x3fc03ff6403` on a Tezro and an Origin 350, read after the PROM had run (observed, a PROM line printed early in boot). It rules values out and settles nothing about the register's state at reset.

Settled by: a read of the three registers before the PROM's first store, or a Bedrock specification. (The table gives the values the PROM expects; it is not a read of the chip.)

### Manufacturer code: `0x24` or `0x036`

The word in bits 11:1 of the widget identification (and of the local block's revision register) is `0x24` in this map
(inferred). The PROM 6.210 register table resets give `0x24` for the Bedrock (`0x1c110049` and `0x23012049`) and for the Hub
(`0x1c101048`), and the IRIX 6.5.7 source's Hub register description also gives manufacturer `0x24` for the Hub's widget
identification. The public Linux and OpenBSD widget tables list
the Bedrock under `0x036`, together with the Hub, the Bridge and Heart. That value is not a hardware read: OpenBSD's table
line for the Bedrock part `0xc110` dates from the first cut of its crossbar support in April 2008, before it ran on any
Bedrock machine; its October 2009 Origin 350 boot recognises widget 0 by a different line (manufacturer 0, part `0xd100`,
the crossbar face) and prints "Bedrock" for that. The Linux table is a list of constants, with the Bridge at `0x036` and the XBridge
at `0x024`. Rating: software expectation for `0x24` (firmware and IRIX tables); `0x036` is a naming grouping with no hardware
evidence. Unknown: the word a real Bedrock returns. A read of the widget identification on an Origin 300 or 350 would settle it.

## Bring-up and software expectations

- The stock PROM reads link control and status first. Only with bit 13 (link up) set does it read widget 0's identification,
  accept part numbers `0xd000`, `0xd100` or 0, and write `0xff` to widget-0 offsets `0x84` to `0xbc`; either way it then
  sets bit 8 of the register. Rating: software expectation, from PROM 6.210 disassembly.
- Its reset-time assembly writes outbound widget access `0xff01`; its per-node I/O bring-up writes local access protection
  all ones and both widget-access registers `0xff01`; a later step writes inbound widget access `0xff01` again.
  Software expectation.
- IRIX 6.5.30 never writes local access protection or inbound widget access. Its PIO-mode routine saves outbound widget
  access, writes zero, programs the PIO request buffers and restores the saved value. Unregistering a PCI device clears its
  device bit and registering one sets it. On stock firmware the widget check never refuses IRIX traffic. Software
  expectation, from disassembly.
- OpenBSD constrains DMA to the first 2 GB and writes the bridge's direct-map register with offset 0 and the node's hub
  widget; the out-of-tree Linux MIPS port does the same with the master widget; the Itanium port puts the node's memory base
  shifted right by 31 in the offset field. Software expectation, public source.
- The Itanium port programs, per hub: buffer management, BTE control, a prescaler of `0x1000`, a timeout of `0xff`, the nine
  request buffers with overflow count 1, NACK counters 0, fire-and-forget 0 and 3 credits, an all-ones error clear, then
  the interrupt destination; later it writes translation-entry disables (through a macro whose argument order is wrong, so
  all six land on entry 0) and restores outbound access. Software expectation.
- The IP35 PROM's own hub block-transfer check is described under [Block transfer engines](#block-transfer-engines).

## Errors and error interrupts

- The II's error interrupt goes to the interrupt-destination register's node and level through hard-coded addresses
  (`0x1800090` for interface 0 and `0x1a00090` for interface 1); credit and tail timeouts use the same destination.
  Rating: header, software expectation as the header's claim.
- Misc error mask: the header says the hub clears each field when an error requires widget 0 or an engine to be shut
  down, and software sets it by writing one; the companion header's macro comments instead call bits 0, 4 and 8 "shut down
  due to error". The register description and a later chip's recovery write agree that setting a bit re-enables the source.
  The vendor's system-level test reads the register after each pass and fails the node when the engine bits are clear. The
  hardware's reading is unknown; a read after PROM hand-off would settle it.
- What a refused inbound request produces (error response, discard, interrupt or latch) is unknown. The same read after a
  refused DMA on hardware, or the II specification, would settle it.
- The error clear register is write-one-to-clear, so it reads 0 after a write.

## Byte order, revisions and wiring

- Byte order. All registers are 64 bit. DMA byte swap is a bit in the bus address the bridge emits (the out-of-tree port
  builds it as master widget 63:60, barrier 56, swap 55 and precise 58 over the physical address), so swapping is the
  bridge's and the address's, not a mode of this unit. Rating: software expectation, public source.
- Revisions. The widget identification carries its own revision field, which need not equal the local block's (see the
  [local block](../bedrock_lb/README.md)): the PROM table's resets give revision 1 for the widget identification and 2 for the
  local block's revision register, and an Origin 350 OpenBSD boot prints revision 3 from the widget word. Which revision
  silicon reports is unknown; a read of both words on one node would settle it. The data-available select differs between the IP45 (3) and IP53 (0) in the printed
  link word. No other difference is known; a Bedrock revision guide would settle it.
- Board wiring. On an Origin 3000 C-brick the II port is an external Crosstown2 connector
  (Origin 3000 System Architecture 108-0240-002, p. 2-16), so the link word depends on the cable; see
  [Crosstown and KTOWN](../crosstown-ktown/README.md).

## Errata and driver workarounds

- The Itanium consumer sets its BTE notification line to all ones and, after a delay, copies length-status into the line
  itself; its comment says this works around notification failures seen on real SN0 and SN1 hardware. That is the only
  hardware report; its cause is unknown ([Block transfer engines](#block-transfer-engines)).
- The Itanium port's translation-entry disable macro has its arguments in the wrong order, so six writes land on entry 0.
- IRIX clears a device error-mask bit by writing back the old value without it, which does nothing if the register is
  write-one-to-set as the header says ([Processor PIO and widget access](#processor-pio-and-widget-access)).

## Registers and semantics from the public headers

Rating: established as header statements (public Linux 2.5.40 SN1 `hubio.h` and `hubio_next.h`), with consumer behaviour as
software expectation.

- LLP log (`0x400130`, `hubio.h` 1192-1193): bits 15:0 count sequence-number errors, bits 31:16 count check-bit errors.
  The Itanium counter code treats `0xffff` as saturation and writes 0 to clear (`hubcounters.c` lines 178-185, 179 and 216).
- Graphics map (`0x400140` and `0x400148`, `hubio_next.h` 93-109, `hubio.h` 1290-1296): bits 3:0 widget, bit 4 PI,
  bits 12:5 node, bit 16 processor slot, no valid bit. Unknown: what the chip does with a response from a graphics
  widget that no entry names; the entries have no valid bit and no source says. The Hub's equivalent register, which has
  a valid bit, has the same open question
  ([Hub graphics node and widget map](../hub/io-interface.md#graphics-node-and-widget-map-iio_igfx_0-iio_igfx_1)).
- Request-buffer entries (`0x400400` to `0x4005d8`): 15 entries of 4 words. Reset initialises only the valid,
  priority-count, timeout, timeout-valid and context-valid fields; software must clear the rest. Reads are safe; write
  only when quiesced (`hubio.h` 3915-3918).
- Credit-count timeout: counts 128-clock ticks while outbound credits are below 1 (direct) or below 2 (through a
  crossbar), saturates and raises one interrupt (`hubio.h` 2535-2546). The request-buffer timeout prescaler wraps (3831,
  3865-3870).
- Translation entries: mode M uses processor address bits 31:29 to select the entry, N mode uses 30:28. A 5-bit offset is
  prepended to bits 28:0 (27:0) to form crosstalk bits 33:0, with 47:34 zero. The I/O-space bit becomes crosstalk bit 47
  (`hubio.h` 1425-1446). Software numbers the entries 0-6; the header names them ITTE1-7. OpenBSD (`ip27_machdep.c`
  533-572) reads, writes and reads back, and expects the PROM to have loaded entry 6 with widget 0 offset 0. The Itanium
  code (`io/io.c` 104-111, 252-254) writes the disabled form (widget 3) through a macro with swapped arguments, so six
  writes land on entry 0. Software expectation.
- Widget-control consumers (software expectation): out-of-tree Linux `ip35-xtalk.c` lines 159-163 test link bit 13, and
  lines 165-179 (also 75-79) use bits 3:0 as the node's own port to skip; Itanium `ip37.c` 24-31 and `io/io.c` 783-796 use
  bit 17 to pick Bridge (3 credits) or Crossbow (1 credit); `huberror.c` 161-171 clears the enable bit when the link is
  down; OpenBSD walks `0xf` then 8..0xe without excluding the hub's master link (`xbow.c` 246-247 and 344-353,
  `sginode.c` 338). Itanium interrupt bits: II error is level-1 bit 38 and Bridge error is bit 53 (`sn1/intr.h` 208 and
  228). OpenBSD allocates Bedrock bank-0 bits 62..59 to IO-8 devices in attach order and takes its own from bit 63 down
  (`ip27_machdep.c` 740-766).
- Node in a DMA offset (inferred): with the SN1 node at physical bits 39:33 and the Bridge offset field at crosstalk bits
  47:31, the node rides in offset bits 8:2. OpenBSD's direct 32-bit window uses offset 0 (`ip27_machdep.c` 216-222,
  `xbridge.c` 2048-2060); Itanium `pcibr.c` 3777-3787 uses the memory base shifted right by 31.
- The IRIX 6.5.30 kernel bus-error path does not read request buffers `0x400198` or `0x4001a0 + 8 * (w - 8)` (software
  expectation, disassembly). Its reclaim matches `0x10` or `0x18` plus the device number against the Bridge transaction
  numbers already recorded above.
- Misc mask `0x111`: the table value is a PROM-register-table reset, and its meaning (widget 0 and both engines enabled)
  is inferred (the stock PROM has no store, the self-test checks bits 4 and 8, and the engine-reset routine writes
  `0x110`). The grade of the value and the grade of its meaning are separate questions.

## PROM block-transfer self-check and the C-brick link routine

Rating: software expectation, from the IP35 PROM 6.210 disassembly.

- `hub_bte_diag` (`0x1fc5f950`) fills four 512 KiB buffers at physical `0x1500000`, `0x1580000`, `0x1600000` and
  `0x1680000`. Engine 0 copies buffer 1 to 3 and engine 1 copies 2 to 4, 4096 lines each, in interrupt mode at levels
  `0x3f` and `0x3e` on the PI chosen by bit 1 of the starting processor's number. The engines start back to back. The PROM
  polls pending register 0 of PI0 for bit 63 alone; if bit 62 is also set it clears both. It then compares copy 1, then
  copy 2. Failures print "Hub BTE test failed: miscompare." (result 159) or a "hang" timeout (result 160).
- The link routine at `0x1fc01a94`, reached only after the gate at `0x1fc01284`, first writes error clear `0x10001` and
  outbound access `0xff01` (`0x1fc01a60`, `0x1fc01a7c`), then reads the link register.
  - Bit 13 clear: it branches to `0x1fc01b84`, skipping the widget 0 reads at offsets `0xc` and `0x4` and the eight
    `0xff` writes to widget-0 offsets `0x84` to `0xbc`.
  - Bit 13 set: it reads widget 0 offset `0xc`. If bits 9:6 are not `0xa` it spins `0x8000` iterations and rewrites error
    clear `0x10001` (`0x1fc01aa4` to `0x1fc01aec`). It reads offset `0x4`, accepts part `0xd000`, `0xd100` or 0, then writes
    the eight `0xff` values; otherwise it skips (`0x1fc01b30`).
  - Either way it reads the link register and writes it back with bit 8 set (`0x1fc01b98` to `0x1fc01ba0`).
- Later discovery (`0x1fc66b08`, three callers) reads the link register in remote form and needs bits 13 and 10 set, or it
  gives up on the node before the widget read (`0x1fc66b8c` to `0x1fc66bb4`, same pair at `0x1fc669c8`). A guarded read
  that fails prints "*** Exception while reading WIDGETID register" and "*** Returning without doing I/O discovery".
  "Status of local IO" at `0x1fc6a2c0` only reads. The order of the two routines is inferred.

## Header and diagnostics-manual notes

- The public Linux header's little-endian form of the BTE 0 length-status union is guarded by a misspelt macro, so it never
  compiles; the one consumer uses masks that match the big-endian struct. Software expectation (public header); the
  little-endian layout was never exercised.
- The vendor's Origin 300 diagnostics manual (108-0264-004, printed pages 2-35 and 2-31) names a BTE test and says, for the
  cache-coherency test, that PIO and BTE accesses "are not implemented yet". It gives vocabulary, not behaviour.
- Which processor line each IO-8 interrupt bit reaches is unobserved. OpenBSD reports each IO-8 device's interrupt on the
  bridge pin numbered as its PCI device and allocates Bedrock bank-0 bits 62 down to 59 for them in attach order. Unknown:
  the processor line behind each bit. Bank 0 as a whole is inferred to drive the processor's level-2 line and bank 1 its level-3 line ([bedrock_pi](../bedrock_pi/README.md#what-is-unknown)), so there is no per-bit line to find; what stays unknown is which device raises each bit, which a read of the pending register with one IO-8 device interrupting on a node controller would settle.

## Open questions and the test that settles each

| Question | What would settle it |
|---|---|
| Whether busy is visible after a start, and engine throughput | A busy read after a start and a timed transfer on an Origin 300 |
| Whether the inbound device error mask clears by write-one-to-set or by write-back | A read of the mask after the same write on an Origin 300 |
| Reset values of the misc error mask and the inbound device error mask | A read of both after PROM hand-off on an Origin 300 |
| Direct-connect (widget control bit 17): whether anything sets it | PROM 6.210 has no store to widget control (below), so only a run-time-built address, a path not decoded or the module controller could; a read of the register after PROM hand-off on an Origin 300 would settle it |
| Whether a PIO aimed at the Bedrock's own crossbar port reaches the Bedrock | An Origin 300 console log showing which port OpenBSD attached at the hub, or the II specification; the PROM's port records do not say (below) |
| Link status field values, and bit 14 | A link-status print with the brick off, or the II specification's status-field text |
| The response to a refused inbound request | A capture of a refused DMA on hardware, or the II specification |
| Poison bit behaviour | The vendor's own diagnostic output, or the II specification |
| Protection override field width | The II specification; nothing public writes the register |
| Mapping of transaction numbers onto device bits | The II specification, or a device-to-bit capture on an Origin 300 |
| Node bits of a DMA address | A second node, or the II specification |

## Evidence check: Bedrock I/O and crossbar

Independent review of the Bedrock I/O and crossbar additions at chips commit 603bf52: the 16 newly named I/O offsets, the I/O and crossbar field layouts and rsvd masks, the manufacturer constant and the 60-bit resets. The reviewer wrote none of them. Sources were the SN1 `hubio.h` and `hubxb.h` of the Linux 2.5.40 tree at the pinned commit (fetched as single files), and the stock IP35 PROM 6.210 image for the register table.

**Checked.**
- All 126 fields of `registers.toml` (II) and the crossbar fields that cite a header member were compared by script with the first (low-bit-first) structure of the named `ii_*` or `xb_*` union: 126 of 126 positions match, none missing. Of the 25 `rsvd` masks, 22 match the members named reserved or unused by script; the other 3 (`xb_poq1_error`, `xb_piq1_error`, `xb_mp1_error`) were checked by hand against the first-instance structures, whose reserved members are spelled `rsrvd` and which include the unused bits.
- The 16 new register offsets equal the header's `#define` values, and each doc says the long name is ours. Access is rw (widget status r) and graded inferred, as the header gives none.
- `MANUFACTURER_BEDROCK` 0x24: bits 11:1 of 0x1c110049 and of 0x23012049 are both 0x24, and the Hub reset 0x1c101048 reads the same. The part fields (0xc110, 0x3012) match the header constants. Inferred is the right grade: it is read off two table resets with no silicon read, and 0x24 equals what the inventory recorded as the table value. The old 0x36 came from a vendor grouping in OpenBSD and agreed with no reset in this map.
- The register table of the PROM image was decoded directly (24-byte register records, 16-byte field records, reset in the last eight bytes). Exactly three single 64-bit fields have the reset 0x0fffffffffffffff: offsets 0x400100 (II local access protection), 0x604000 (LB CPU permission) and 0x604020 (LB region present).
- The inventory's 21 mismatches: no register's offset, access, width, reset or grade changed in these commits (generated JSON compared before and after); only `MANUFACTURER_BEDROCK` changed value, which resolves inventory item B1 and moves it onto the reset values as that item recommended. ci-check exits 0.

**Findings.**
1. **Duplicate definitions.** Offsets 0x400008, 0x400220 and 0x400228 are now defined twice: `bedrock_extra` as `ii_widget_status`, `ii_error_header_1`, `ii_error_header_2` (access r, graded established, reset from the PROM table) and `bedrock_ii` as `widget_status`, `incoming_error_header_1`, `incoming_error_header_2` (the first r, the other two rw, all inferred, with fields). The pair at 0x4001e8 (`ii_shutdown_status` and `misc_error_mask`) was already a duplicate. The export has both: unit `extra` and unit `ii`, so iris would see two names for one register, and two access letters for the error headers. The field constants in `extra` (for example `II_ERROR_HEADER_1_PRINT_GATE`, bit 44) are the same bits as the `ii` fields (`valid`). Recommendation, not applied because it removes names a consumer may use: keep the `ii` unit as the single definition; delete the four `bedrock_extra` register rows and move its field constants onto the `ii` registers (or mark them as aliases); set the two error headers to r in `ii` to agree with the established row, or drop the established claim. Until then iris should read these four registers from unit `ii` only.
2. **The 60-bit resets stay.** The author kept 0x0fffffffffffffff and recorded the decode, but the stated reason was wrong: "no other 64-bit field in the table has an all-ones reset". The table also has single 64-bit fields that reset to all 64 bits set, in the processor interface block (offsets 0x0, 0x10 and 0x18) and for the first register of the memory-directory block. So the table can write 64 set bits, and the three 60-bit records are deliberate. That strengthens the decision to keep the value; the docs of the three registers now say it (fixed in this review). Whether silicon reads the top four bits clear is still unknown, and no change of value or grade is warranted: the reset is a table value, graded established as the others from that table are.
3. The cited tree is the 2.5.40 pin; our copy of the same header sits under a different revision label and was not used.

Resolved after review: devices/bedrock_ii: keep one definition of the four registers named twice

**Cleared:** the 126 field positions, 25 rsvd masks, 16 names and offsets, the manufacturer decode and the 60-bit decode. **Not cleared:** access types of the new registers (inferred), the second-instance crossbar layouts (graded inferred), and the resolution of finding 1.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up and software expectations](#bring-up-and-software-expectations) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA routing](#dma-routing) and [Block transfer engines](#block-transfer-engines) |
| byte order | [Byte order, revisions and wiring](#byte-order-revisions-and-wiring) |
| error behaviour | [Errors and error interrupts](#errors-and-error-interrupts) |
| timing and ordering | [Block transfer engines](#block-transfer-engines) and [Link control and the PROM's link test](#link-control-and-the-proms-link-test) |
| revision differences | [Byte order, revisions and wiring](#byte-order-revisions-and-wiring) |
| software expectations | [Bring-up and software expectations](#bring-up-and-software-expectations) |
| pixel formats and arithmetic | Not applicable: the unit moves widget and memory traffic and block transfers, never interpreting pixels |
| algorithms | Not applicable: no hash, CRC or filter; the block transfer engines copy lines and are described in [Block transfer engines](#block-transfer-engines) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Byte order, revisions and wiring](#byte-order-revisions-and-wiring) |

Checklist: complete
