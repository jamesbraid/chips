# Bridge: who the chip talks to, interrupts, reset pins, and what firmware expects of it

Applies to the Bridge (`0xc002`) as the Origin 200 (board IP29, software platform IP27), the Origin 2000 and Onyx2 BaseIO
and IO6 boards, and the Octane (IP30) use it; XBridge and PIC differences are noted where the sources show them. Chips
that come up beside it: Hub (the host end on IP27), HEART (Octane), Crossbow, ISP1040, IOC3, DS2505 (Bridge NIC pin).
Register layouts are in [README.md](README.md) and [family.md](family.md); byte order is in [byte-order.md](byte-order.md).

Grades: established, observed, software expectation, inferred, unknown. Sources are IRIX 6.5.7 kernel and boot-firmware
source plus the shipped 6.5.30 binaries already read for [README.md](README.md); the Bridge specification rev 4.0 and
the public Linux and OpenBSD drivers where named.

## Which widget a Bridge targets for DMA and interrupts

- One fixed master per Bridge, set at attach, never retargeted (software expectation, IRIX 6.5.7 PCI bridge attach routine: the master
  widget id and the master's target id are read once from the widget record and used for the direct map, the 32-bit
  and 64-bit direct addresses, page-mapped DMA, and the interrupt target). The reason the source gives is ordering: one shared
  target is what makes a completion interrupt arrive only after the transfer's data has reached memory.
- The target widget is the Hub's own widget number on the Crossbow or direct link: the low four bits of the Hub's
  widget control register (`devices/crosstalk/host-ends.md`, "Widget id"). The PROM's Bridge set-up writes the direct
  map as `widget << 20` (offset field 0, add-512 clear) and Control with the crossbar credit field set to 3
  (software expectation, IRIX 6.5.7 firmware library, `bridge_init`; the Hub widget id comes from a slot-to-widget table that
  gives 0xa on an Origin 200, see [host-ends.md](../crosstalk/host-ends.md)). IRIX re-programs the direct map at attach, so
  anything the PROM wrote is replaced before the first kernel DMA.
- The PROM's direct-map write happens in Bridge set-up, before any device DMA, so the reset value of the direct-map
  register does not matter to PROM-time DMA (software expectation; reset value itself: the specification gives DIR_OFF 0
  and DIR_ADD512 1 but marks them unverified).
- Interrupt address the Bridge writes: the master Hub's PI interrupt-modify register at `(nasid << 38) + 0x0000_8000_0180_0090`
  for node `nasid`, vector in the low bits; the Bridge interrupt-destination upper word holds the target widget in bits 19:16
  and address bits 47:32 in bits 15:0, with the vector in the per-pin register (specification Table 13; an earlier reading
  of 6.5.7 `pcibr_setwidint` said "vector << 24" in the upper word and was not rechecked; the 6.5.30 object lays the fields out as described in
  [family.md](family.md) "Interrupt delivery"). Software expectation for the Hub-side register; software expectation for the
  Bridge side.
- Two-node Onyx2 deskside, BaseIO at widget F: IRIX assigns every Crossbow port to exactly one "master" Hub among the Hubs
  that volunteer on that Crossbow. The master BaseIO widget goes to the node that owned it in the PROM (the console node);
  other widgets go to the node whose slot the table calls ideal, otherwise round-robin (IRIX 6.5.7 widget-to-Hub assignment routine in the I/O graph set-up). A widget is registered only by its master's walk of the Crossbow. So the BaseIO Bridge at widget F addresses
  the master (console) node's Hub only. Software expectation for IRIX. Whether the slave node's PROM can see widget F is
  Unknown: each node's PROM discovers widgets through its own Hub's link, and the held material does not show whether a
  slave Hub's walk of the shared Crossbow lists widget F; a PROM log from a real two-node Onyx2 slave would settle it.
  Different Bridges behind one Crossbow can have different masters (software expectation, the assignment routine above).

## DMA address formation as the PROM and IRIX see it

- A 64-bit ring address that begins `0xa0...`, as the IP27 PROM gives the ISP, is a 64-bit direct address: target widget
  `0xa` in bits 63:60 (the Hub), attribute bits 59:56 zero, and the low 48 bits are a Crosstalk address in that
  widget's space, which for the Hub is node physical memory. It is not inside the 32-bit window and not a raw physical
  address behind another window (inferred from the bit layout of 64-bit addresses in [family.md](family.md) "DMA windows";
  the PROM's use of 64-bit ring addressing for the ISP is not itself read from a held source).
- The 32-bit direct window maps `0x8000_0000 + x` to Crosstalk address `(DIR_OFF << 31) + x`, plus 512 MiB when ADD512
  is set. IRIX sets the offset from the translated address shifted right by 31 and sets ADD512 only when the translated
  address is exactly `0x2000_0000` (software expectation, see [README.md](README.md)); the IP27 PROM never sets ADD512 (the Octane
  PROM does, because HEART memory starts at `0x2000_0000`). Node memory on an IP27 starts at node offset 0, so a result of
  about 542 MiB (512 MiB plus a PROM load address) means ADD512 was applied to an address that belongs to the 64-bit form.
  Inferred.
- A bit-31-set PCI address is the direct window by definition; the Bridge does not mishandle it. Which window an address
  hits is by its top bits only (see [byte-order.md](byte-order.md)). Whether a driver gets 32-bit direct, page-mapped or
  64-bit direct is chosen by the driver flag `PCIIO_DMA_A64`, not by the address (software expectation).
- 64-bit attribute bits 59:56 (prefetch 59, precise 58, virtual channel 57, barrier 56) are attributes, not translation
  selectors: the translation is by target widget (63:60) and address (47:0); with `DIR_RMF_64` clear PCI address bits 55:48
  become the remote map field (spec Table 21). 6.5.7 header names: target 63:60, prefetch 59, precise 58, virtual 57,
  barrier 56, remote-map field 55:48 (no swap field in that release; PIC adds the swap attribute at bit 55).
- Multi-node: the Crosstalk address a node's memory has from another node's view is `nasid << 32` in M mode (see
  [host-ends.md](../crosstalk/host-ends.md)); a Bridge mastered by node 1 uses node 1's widget id and an offset that
  places node 1's memory, so the same PCI address means different physical memory behind different Bridges. Software expectation
  for the formula (the offset field is the translated address shifted right 31, see [README.md](README.md)).

## Translation entries

- The kernel writes each translation entry as one 64-bit store (`bridge_ate_p` is a pointer to a volatile 64-bit value;
  the entry value advances by one I/O page per store). Entries 0 to 127 are internal: the 64-bit entry at `0x10000 + 8i`
  is write-only; its upper word can be read at `+4`, and the lower word is readable at `0x11000 + 4 + 8i` (IRIX Bridge header: one write-only 64-bit window and a read-only 32-bit alias). Entries 128 and up are in external SSRAM at
  `0x80000 + 8i`. Software expectation.
- Entry layout from the source: address bits 47:12, target widget bits 11:8, valid bit 0, coherent bit 1, precise bit
  2, prefetch bit 3, barrier bit 4, remote-map field 63:48. The target widget comes from the Crosstalk address's port or
  from the map's own recorded port. Software expectation.
- The index is bits 29:12 of the PCI address in 4 KB-page mode and 29:14 in 16 KB mode (Control bit 21).
- Which driver uses a persistent page map versus direct windows (for example the tg frame buffer map) is driver policy
  (`PCIIO_DMA_A64` and the map allocation flags); a persistent map exercises the same entry format as a transient one.
  Established for the format; no hardware difference is described.
- Hardware reads of an unfitted external SSRAM window: IRIX probes the window by writing a known 64-bit pattern to the last entry
  of a candidate size with Bridge PCI master-timeout interrupts masked around the probe, and the PROM's sizer writes
  markers to three entry positions and reads entry 0 back with no fault guard, treating an absent external SSRAM
  as something that reads back junk. So software expects the read to complete with junk, not to raise a bus error (software
  expectation; the writes must be 64-bit). Hardware behaviour is not observed.

### XBridge page translation, rev 0.5

- Form the candidate index from PCI bits 29:12 (4 KB pages) or 29:14 (16 KB pages). An index above 511 is outside the 512-entry table.
  A 4 KB translation takes ATE address bits 47:12 and PCI offset 11:0; a 16 KB translation takes ATE bits 47:14 and PCI bits 13:0, and ATE
  bits 13:12 do not affect it. ATE target bits 11:8 may be zero, because the target-zero limit applies only to direct 64-bit DMA. Bit 5
  swaps; bits 4:1 are barrier, prefetch, precise, coherent. Bits 63:48 and 7:6 are ignored for translation, and their storage and readback
  are unresolved. Established (specification) for the field rules.
- Inferred, a combination of three descriptions the specification does not enumerate: an invalid entry, or an index above 511 inside the
  PMU region, sets status bit 30 with no translated transaction. The register at `0x90` has no field layout, capture trigger or reset value
  anywhere in the retained specification.
- Revision 2: public software treats PCI bit 29 as a swap request and omits it from the index (Linux v2.5.40 selects it by part identity
  without a revision test, and leaves ATE bit 5 clear); inferred. IRIX 6.5.30 never sets ATE bit 5 (disassembly; software expectation).
  Whether revision 2 honours bit 29, entry bit 5, or both together is unknown; would be settled by a DMA with each and both set on an
  Origin 300.

## Interrupts

- Pin mapping IRIX uses (software expectation, 6.5.7 `pcibr_intr_bits`): INTA and INTC of slot `n` drive Bridge pin `n`; INTB and
  INTD drive pin `n XOR 4`. So slot 4: INTA and INTC on pin 4, INTB and INTD on pin 0. Which Hub interrupt level (the
  PI_INT_PEND bit) a pin lands on is chosen at run time when the interrupt is allocated, so the level is not a fixed
  function of the slot: the value programmed in the pin's INT_ADDR low field and in the host-error field is whatever the
  allocator returned. The number for a given boot is unknown from source; read the pin's INT_ADDR register to see it.
- Status: INT_STATUS (at `0x100`; the 32-bit accessor reads `+4`) bit n for pins 0 to 7 shows the pin state, inverted,
  whether or not the pin is enabled (spec rev 4.0, printed p. 117). INT_ENABLE gates reporting; a disabled pin still
  shows in INT_STATUS. IRIX writes `1 << pin` into INT_ENABLE when it connects a handler and clears it at disconnect
  (`pcibr_intr_connect`, `pcibr_intr_disconnect`), so a kernel that disables a pin leaves its INT_ADDR programmed and
  relies on the enable bit alone to stop packets. Software expectation for IRIX. Whether the miniroot's SCSI scan disconnects and
  reconnects the controller's interrupt is Unknown from source (a runtime question); the list wrapper (below) also clears
  the enable of a pin that has no handler.
- Packets: the Bridge sends one write to the Hub when a pin goes active; `INT_MODE` bit n set also sends a clear write
  when the pin deactivates (spec Table 33). IRIX sets `INT_MODE` to 0 at attach, so no clear packets are sent: the Hub
  pending bit stays set until the processor clears it (software expectation, 6.5.7 `pcibr_attach`).
- IRIX acknowledges the Hub pending bit before it calls the handler (the interrupt dispatcher clears the PI_INT_PEND
  bit for the level, then runs the handler). A handler that stops with the device still requesting does not get a second
  packet from a held level in an edge-style model; the shared-pin wrapper therefore loops while any of its pins'
  INT_STATUS bits is set. When only one device uses a pin the interrupt goes directly to that device's handler and no
  INT_STATUS read is part of the path. Established for the IRIX source. Whether real hardware re-sends a packet for a
  level that is still active after the Hub bit is cleared is Unknown (the spec shows an edge-sent packet; OpenBSD works
  around a two-pin race by re-raising when the status bit is still set).
- Error interrupts: the invalid-address error (INT_STATUS bit 24, "INVLD_ADDR") belongs to the request-dispatch group,
  cleared by bit 3 of the reset register at `0x110` (`REQ_DSP_GRP_CLR`); that group also holds unsupported-operation,
  bad-request-packet and request-Crosstalk-error. The seven groups are 0 PCI, 1 SSRAM, 2 LLP link, 3 request
  dispatch, 4 response buffer, 5 CRP (unexpected response, request FIFO overflow), 6 multiple-error. Software expectation (IRIX
  Bridge header group macros; the specification's reset-register table lists the same groups). Neither the Linux
  `bridge.h` nor OpenBSD names which group an individual status bit belongs to beyond defining the group-clear bits;
  both write all seven (`0x7f`) at attach.

## Control register: reset pins (bits 27:24)

- Writing 0 to a pin bit asserts that PCI reset output, writing 1 releases it; the register resets to all ones. IRIX
  and the IP27 firmware library clear all four (`BRIDGE_CTRL_RST_MASK`), wait (about 2000 time units in the
  firmware library, 8 microseconds in the GIO driver), then set them again to release (software expectation, 6.5.7 firmware
  library `bridge_init` and `do_giobr_bus_reset`; the 6.5.30 `pcibr_reset` object clears then sets bit `24 + slot`).
- Slot to pin: the IRIX reset routine maps slots 0 to 3 to bits 24 to 27 and has no reset for slots 4 to 7 (software expectation
  for the routine). Bit n drives reset pin n is inferred (the specification gives no table); which physical slot each pin
  reaches on a board is board wiring, unknown from the chip.

## What the firmware diagnostic expects (IP27 PROM `bridge_sanity`)

Read from the 6.5.7 firmware diagnostic source (software expectation; the shipped 6.5.30 PROM binary was not re-read for
this page). Unless the diagnostic is told to skip reset checks it requires, in order:

- identification word with bit 0 set, part number `0xc002`, and status bit 5 (PCI mode) set;
- request-timeout low 20 bits all ones; Control equal to `0x7f0033ff` (so the reset pins read `0xf`);
- Device(0) `0x18001000`, Device(1) `0x18001002`, and Device(i) `0x18001002 + i` for i = 2 to 7 (error-lock and page-check-
  disable bits plus I/O-memory bit 12 and window offsets 0, 2, 4 to 9 in 1 MiB units); interrupt status zero;
- an interrupt-destination test: write `0xa5a5a5a5` to the lower word and `0x5a5a5a5a` to the upper word, require the
  upper word masked to 20 bits to read `0xa5a5a`;
- an interrupt-delivery test for status bits 0 and 7 to 19: point the host-error field at the bit, then do a 4-byte store
  of `0xdeadbeef` to Bridge widget offset `0x7c`. The source treats this as a write to an invalid address that is meant to
  raise the error interrupt: it is a deliberate provoke. The expected result is `INVLD_ADDR` (status bit 24) set, the matching Hub
  pending bit raised, then group-clear bit 3 written to `0x110`.

So the store to offset `0x7c` is not a register write that should complete. The Bridge treats the unlisted offset as an invalid
address and raises the error interrupt (whether it also captures the address in the error-address registers is inferred; see
"Undefined addresses in the register block" below); a store that ends in a bus error instead of the error
interrupt fails the diagnostic at that step. Whether the real Origin 200 PROM treats a failure there as fatal (stop at the menu) or continues is
a question of the PROM's own result handling and is not settled from the source: the diagnostic returns a failure code
and the caller decides. Unknown; a boot of a real Origin 200 with a deliberately failed `bridge_sanity` would settle it.

## Processor access to Bridge widget faces

- Small-window addresses: widget `w` of node `nasid` is at physical `(nasid << 32) + (w << 24)`, 16 MiB each, so the
  Bridge at widget 8 starts at `0x0800_0000` on node 0 ([host-ends.md](../crosstalk/host-ends.md) "How processor PIO reaches
  widget space"; IRIX address macros: the node's I/O base plus `widget << 24`). Registers start at offset 0, the type-0 configuration
  window at `0x20000` (device `d` at `0x20000 + d * 0x1000`, function `f` adds `f * 0x100`), type-1 configuration at
  `0x28000`, PCI interrupt-acknowledge at `0x30000`, external SSRAM at `0x80000`, device windows from `0x200000`
  (devices 0 and 1 are 2 MiB, the rest 1 MiB, so device 7 ends at `0xbfffff`), and the external flash at `0xc00000` to
  `0xffffff` (IRIX Bridge header). A configuration read from the diagnostic goes CPU, Hub, Crosstalk, Bridge type-0 window,
  PCI configuration cycle to the device; the value read back is from the device's own configuration register, via that path
  (software expectation: the diagnostic uses the window addresses above).
- Widget 0 on an Origin 200: the base board has no Crossbow, and widget 0 answers with the Bridge identity (see
  [../crosstalk/README.md](../crosstalk/README.md)). Whether it is a full 16 MiB alias or only identity and control is
  Unknown; the kernel's use is to read the Bridge's Control register through it to learn its own widget id (8).
- Widget `0xa` is the Hub's own widget number as the Bridge addresses it; it is the destination of the Bridge's interrupt
  and DMA packets, not a Bridge register face. A processor access to widget `0xa`'s window leaves the Hub on a link where
  no widget answers (inferred; no source reads that window).
- Offset `0x400208` in widget 2 (physical `0x2_0040_0208` on node 0, window offset `0x400208`): IRIX reads it on purpose.
  The Hub error-status workaround takes the address of the Hub's I/O bus-error register (`IIO_IIBUSERR`, already
  including the widget-1 base), the macro adds the alias base again, giving a widget-2 window address, and the source notes
  that reads there end in a bus error; the access is an 8-byte read made through the bad-address probe routine, only when the
  processor error-status valid bit is clear (IRIX 6.5.7 Hub error-status workaround routine and the PROM's `do_hub_errsts_war`). So it is a deliberate
  8-byte bus-error generator, not a loop over widgets, and it is bounded because it runs once per call of the workaround.
  On a real Bridge at widget 2 the address would fall in a device window (device 1 starts at `0x400000`), but on an Origin
  200 nothing answers at widget 2, and the expected result is the bus error. Established for the intent, inferred for what
  an actual Bridge at widget 2 would do. Whether an 8-byte access to a Bridge device window is allowed is
  Unknown here (the Bridge's own docs allow doubleword packets, see byte-order.md for the 32-bit-device split).
- Octane Bridge, XIO offset `0xc00000`: that is the Bridge's external flash window, not a device BAR and not the
  configuration window. IRIX's PIO error handler prints "does not correspond to any PCI address" for an offset outside the
  device windows (`0x200000` to `0xbfffff`), the configuration space and the PCI-memory aliases, so a driver that touched
  `0xc00000` ran its BAR 0 mapping past the end of the last device window or pointed it at the flash. Inferred. The Octane
  Bridge window arrangement needs the board to present PCI memory at the aliases `0x4000_0000` (32-bit memory),
  `0x8000_0000` (64-bit memory) and `0x1_0000_0000` (I/O) in the widget's space (IRIX Bridge header).
- Octane widget-0 large-window addresses, and HEART alias or remap behaviour: see [host-ends.md](../crosstalk/host-ends.md) for the
  HEART side; whether a given large-window physical address is decoded by a real HEART is Unknown from the Bridge side.

## Undefined addresses in the register block

- An access to an undefined address inside the 16 MB widget face gets no error response. The Bridge sets INT_STATUS bit
  24 ("address invalid for this widget"). If the bit is enabled in INT_ENABLE (`0x108`) it raises the interrupt through the
  host-error field (`0x128`) at the destination in the widget interrupt destination registers (`0x30` and `0x38`); the
  per-pin `0x130 + 8n` registers are not used. Established (specification register roles); software expectation that the
  provoking store completes without a processor fault (`bridge_sanity` runs under a handler that fails on any processor
  exception).
- The store posts. The R10000 raises no precise bus error on an uncached store because there is no completion channel, and a
  store that reaches no device at all completes silently on the processor side. The error-address registers (`0x10` and
  `0x18`) are read-only and hold the address "when any error occurs", logging nothing more until cleared (specification
  Table 9). The specification does not name the invalid-address error there, so capture of this error is inferred; the
  layout (47:32 upper, 31:0 lower) is unverified and the captured value for a reserved-slot store is unknown. This replaces the
  statement above that the Bridge "latches" the unlisted offset, which the specification does not say.
- Slots `0x170` to `0x1f8` are undefined on the Bridge (the XBridge defines `0x170`, `0x178`, `0x180` and `0x1c0`). With the
  slot + 4 data-half convention, byte address `0x19c` is the data half of undefined slot `0x198`. The Origin 200 processor
  PROM issues one 32-bit zero store to `0x19c` after partition setup, and rejecting it raises a processor exception and stops
  the normal boot path. Software expectation (bounded execution and disassembly; the PROM image address is not recorded).
  On the XBridge `0x19c` is the data half of force-always interrupt 3, a write-only register that is data-independent: with the
  pin enabled, a valid 32-bit write sends a set packet and performs the buffer flushes (XBridge specification rev 0.5, Table 37,
  p. 126 and p. 159).
- Unknown: whether the `0x19c` store sets INT_STATUS bit 24 when enabled; would be settled by a read-only trace of `0x100`
  after the store on a real Origin 200, or by the PROM's own handling. The specification says undefined areas raise an address
  error, so "completes" and "address error" are reconciled only by the posted-store reading above (inferred). Reads at `0x19c`
  and accesses to every other undefined slot are not established by this.

## DMA error paths

- A 32-bit direct-map or translated request takes its widget from the selected Bridge map. A destination of widget 0 is legal
  at the Crossbow and sets no illegal-destination error merely for coming from the Bridge. A 64-bit request carries the target
  in bits 63:60. The Bridge specification excludes widget 0 in this form but gives no status, capture or completion result
  for an encoded zero. Established (the exclusion); unknown (the result).
- The Crossbow records an illegal destination for values 1 to 7 on the ingress link. For a legal external destination whose
  link is absent, exhausting the LLP retry limit records maximum retry on that link, and the timed-out-source bitmap records the
  ingress ports whose queued traffic is drained. An unavailable link alone is not a new retry-exhaustion event per request.
  See [the Crossbow page](../crosstalk/README.md). Established per the earlier datasheet, which cited the Crossbow
  specification without a page.
- Bridge DMA writes request no response, so no later write-completion error exists. A DMA read owns a response buffer. If no
  response arrives before the Bridge request timer expires, INT_STATUS bit 9 (EN_XREAD_REQ_TOUT in the enable table) sets and the
  Bridge captures the low 48 PCI address bits, the response-buffer number and the requesting device in response-buffer group 4.
  If enabled, it follows the widget-error destination and host-error selection, separately from the Crossbow error interrupt.
  Established.

## Interrupt notes from the drivers

- IRIX's Bridge handler services a pin by looping while the live INT_STATUS shows it asserted and has no software re-arm; the
  Hub-level dispatch clears the Hub pending bit before the handler runs (software expectation, 6.5.7 handler).
- OpenBSD on the Bridge issues no re-post write. It re-arms through the Hub when its pin is still set, and only on the XBridge
  writes the per-pin force register. The interrupt patent describes a hardware re-examination (a non-blocking write that makes
  the Bridge re-check the pin and re-send). No register shows that mechanism and no guest uses it. Unknown whether it is in
  silicon.
- Hub vector numbers 11 to 63 are handed out high-first by OpenBSD (`ip27_hub_intr_register` in `ip27_machdep.c`,
  `HUBPI_INTR0_WIDGET_MAX` 63, `_MIN` 11) and low-first by Linux (`alloc_level` in `ip27-irq.c`, `find_first_zero_bit`, bits
  0 to 10 and 39 to 63 pre-marked, 63 the panic vector). Software expectation; this belongs on the Hub page.
- Nothing at the Hub is enabled while a driver programs these Bridge registers: establishing a handler only sets a software
  mask, and the Hub's own interrupt mask registers are written later, when the guest next lowers its interrupt priority
  level. A trace therefore shows the four Bridge writes and a flush read, then later, from unrelated code, a Hub mask register
  write and a read of the corresponding pending register; no Hub mask write right after the Bridge writes is correct.
  Software expectation (guest interrupt set-up).
- Pin routing for an add-in card (specification section 8.5, p. 206): the Bridge has eight active-low `INT_N` pins with no
  restriction on which goes to which device; board wiring decides. INT_DEVICE (`0x120`) assigns each pin to a device with 3
  bits per pin, and each pin has its own host address and level. Established for the chip. OpenBSD maps INTA and INTC to the
  device number and INTB and INTD to device XOR 4 (`sys/arch/sgi/xbow/xbridge.c` lines 1247 to 1288, 7.9 branch); IRIX 6.5.30
  on PIC uses configuration device minus 1 for INTA/INTC and XOR 4 for INTB/INTD (software expectation). Witnesses (observed):
  a real Fuel Intel 82550 at widget 14 device 2 reports XBridge interrupt 2, and a real Origin 350 dual-port BCM5704 on the
  second PCI bus (OpenBSD devices 0 and 1) reports interrupts 0, 4, 1, 5 (Miod Vallat, Oct 2009).
- Interrupt destination: the upper word holds the target widget in bits 19:16 and address bits 47:32 in bits 15:0
  (specification Table 13, printed p. 23). The vector goes in the per-pin register bits 7:0 and its low byte in the host-error
  field `0x128`. The earlier statement above that the upper word holds "vector << 24" is not supported by Table 13 and is
  unverified; the 6.5.7 reading that produced it was not rechecked here.

## Error command word (offsets `0x40` and `0x58`)

Read-only: both are listed read-only in the specification's address map and register tables (Table 6, Table 15, Table
17). The "0x44" a 32-bit accessor uses is the low half of the 64-bit slot at `0x40`. IRIX only reads it. Software expectation
(specification); no write behaviour is documented, so a write is Unknown (the specification says nothing about the effect
of a write to a read-only register).

## One-wire NIC pin (offset `0xb0`)

The IRIX one-wire reader (6.5.7, `nic_read_mfg`) reads a DS2505 manufacturing page with Read Status (`0xaa`) starting at address
`0x0100` and reads 64 bytes in eight groups of eight plus a CRC each, so the status bytes it uses run from `0x100` to
`0x13f` and it never reads above `0x13f`. Software expectation. The other readers use Read Memory (`0xf0`) from address 0. See
[../ds2502/README.md](../ds2502/README.md).

## One-wire NIC: register fields, commands and record contents

- Register (specification Table 24, PDF p. 45, printed p. 31, unverified in the transcription): bits 19:10 NIC_BMP bus-master
  pulse in microseconds, 9:2 NIC_OFFSET sampling offset from the strobe deassertion, 1 NIC_DATA_VLD sample-data-valid, 0 NIC_DATA
  sample data. Reset: BMP, OFFSET and VLD are 0, DATA is X. Established (specification, single-sourced). No driver reads the
  register before writing it: the reset and every bit slot store a timing pair first, then poll the done bit, so VLD's reset
  value is never observed. Linux's one-wire master driver matches the layout independently (software expectation). Linux routes
  both the Bridge and XBridge widget part numbers to the same platform driver, which reads this register first and abandons
  the widget if the read fails, so it is not Bridge-only.
  The Crossbow's equivalent register resets that bit set (SGI's machine-readable Crossbow register table; the scanned Crossbow
  specification does not carry it), so the two chips differ and the Crossbow value does not transfer to the Bridge.
- Commands: the IRIX firmware one-wire library (6.5.7) uses only SEARCH ROM (`0xf0`) and MATCH ROM (`0x55`) and never sends
  SKIP ROM (`0xcc`) or READ ROM (`0x33`); Linux uses SKIP ROM. After a successful MATCH ROM, `0xf0` is READ MEMORY followed by
  two address bytes and `0x55` is a status-write function, so the part must track ROM against memory phase. MATCH ROM sends 64
  bits least-significant first, compared whole; a hit selects the part, a miss deselects it until the next reset. The open-drain
  wire reads high when no part answers. Software expectation.
- Record fields beyond the base I/O page: OpenBSD 7.9 `owserial` (reads only the first two 32-byte pages) requires `0x01` at
  byte 0, twenty printable bytes from byte 1 (the serial, spaces trimmed), a part number built from bytes 21-29 and 35-37
  containing only digits and dashes, `0xff` in bytes 42-47 and a 14-byte printable name at bytes 48-61, and rejects the page
  otherwise. It attaches only under the I/O controller (`onewire* at ioc?` in GENERIC-IP27; on the Octane under Heart), never
  on the Bridge, so applying its checks to Bridge records is inferred. Linux `bridge_get_partnum` checks each 32-byte half with
  CRC-16 against residue `0xb001`, then builds the part number from bytes 11-29 and 32-37 with spaces dropped, matches a
  prefix table (`030-0734-` and `030-0880-` select the BaseIO-G setup) and reads only the first family-`0x0b` part it finds.
  Byte ranges for `hinv`: barcode bytes 1-10, part 11-29 and 32-37, revision 38-41, name 48-61. The longest real barcode seen
  is ten characters (`AAC7400026`, 108-0217-002). No `:` or `;` in a field (the formatter substitutes `?`); no `0x00` in text
  (IRIX shows `.` in `hinv -mv` and `_` in the hardware-graph name); memory beyond the record reads `0xff` (add-only EPROM
  unprogrammed state, from the part datasheet). Board-record text fields are space-padded (inferred); the Hub family-`0x09`
  module record pads with `0xff`. IRIX prints `<Name> Board: barcode <Serial> part <Part> rev <Revision>` with the name
  right-aligned in 16 columns, the barcode left-aligned in 10 and the revision at minimum width 2 (inferred from real
  inventory lines). The `Laser` value is the part's 48-bit factory ROM number in 12 hex digits, not a page field.
- Fixed-offset layout of a 64-byte board record, from the four readers above (software expectation; positions marked "inferred" are
  inferred for Bridge records because only I/O-controller or Hub records were read by the other readers). Byte 0 is the format, `0x01`.
  Bytes 1 to 10 are the barcode (`Serial`), printable, space padded. Bytes 11 to 29 and 32 to 37 are the part number: spaces, then the
  nine-character base such as `030-1244-` at 21 to 29 and the three-digit dash number at 35 to 37. Bytes 30 and 31 hold the stored
  check value of page 0 and bytes 62 and 63 that of page 1 (established, Linux and the Hub record design): the ones' complement of the
  Dallas CRC-16 (reflected polynomial `0xa001`, initial value 0) over bytes 0 to 29 and 32 to 61 respectively, low byte first, so that
  the CRC of each whole 32-byte page is the residue `0xb001`. Bytes 38 to 41 are the revision letter (position from the Hub design
  only; padding unknown). Bytes 42, 43 to 46 and 47 are group, capability and variety, all `0xff`, which the formatted string prints as
  `Group:ff`, `Capability:ffffffff` and `Variety:ff` (inferred for Bridge records). Bytes 48 to 61 are the board name, up to 14
  printable characters. The software that reads the record formats it into `Part:..;Name:..;Serial:..;Revision:..;Group:..;`
  `Capability:..;Variety:..;Laser:..;` and the named-field lookups work on that text, not on the stored bytes; an earlier reading that
  the page itself held `Field:value;` text put `Part:` at byte 6, which lands inside the barcode field and makes IRIX print the barcode
  as `?Part?` (observed on an emulated board, which is also how the byte ranges for the barcode, part, revision and name were
  confirmed). The page of a real Origin 200 motherboard record reads part `030-1244-001`, name `IP29`, revision H on the machines
  posted in the public Usenet inventories above.
- The SGI PROM manual (document number not given by the earlier datasheet; identify before citing) says the identity part is a
  small Dallas device on every board type, carrying a laser-burned 48-bit number and several pages of non-volatile memory with
  board type, revision, serial number and board-specific data (an ethernet address on an I/O board). The memory is
  factory-programmed and system software never writes it. A part can be present with unprogrammed memory, which reads as an
  identity with no part number, distinct from an absent part. Its common-part-number table lists `030-1124` as the Server
  BaseIO Card (Origin 2000 add-in), the Origin 200 Motherboard separately, the MENET Card and the MIO Card. Established
  (primary document).
- Real Origin 200 IP29 record: `hinv -mvvv` reads `Part:030-1244-001;Name:IP29;Serial:GCH576;Revision:H;Group:ff;Capability:ffffffff;Variety:ff;Laser:00000017a582;`.
  Public posts: Schubert, "Trouble with CrayLink", 6 Feb 2001 (`<95oo9r$f16$1@mlucom4.urz.uni-halle.de>`) places the line at
  `Location: /hw/module/1/slot/MotherBoard/node/xtalk/8`, the Bridge's own widget; D. Voetelink, 28 Nov 2000
  (`<3A23907E.A0A6BD61@ecn.nl>`) shows `IP29 Board: barcode ... part 030-1244-001 rev H` and a second IP29 at `030-1244-001` rev
  D beside a CRC-failure line. The `MotherBoard` slot name does not come from the record's name field. Other IP29 parts:
  `030-1389-001` rev A and B, `030-1389-002` rev B, `030-1025-002` rev J, K and M (a solder-side label photograph); a wiki
  line gives `IP29 Board: barcode HTR389 part 030-1389-001 rev A`. The Octane IDE Reference Guide 108-0217-002 prints the eight
  formatted fields from printed p. 3-3. Observed.
- IP29 part to interrupt pin: Linux maps `030-1025-`, `030-1244-` and `030-1389-` to the IP29 board setup. It sets the IOC3's
  second interrupt (device at PCI slot 2) to Bridge pin 3 and substitutes a synthetic PCI subsystem identity into IOC3
  configuration reads, which its IOC3 driver uses to decide the chip carries a console and ethernet. OpenBSD computes pin 3
  from the first empty PCI device number (devices 0 to 2 occupied: two SCSI controllers at 0 and 1, IOC3 at 2). Other Linux
  families map the same interrupt to 4 (the `030-1124` BaseIO row). Software expectation; observed for the occupancy. If the part
  number matches no table prefix the Bridge still attaches but loses the per-board fixups (no console); an unreadable image
  (CRC-16 fail) gives no Bridge at all.
- Controller (IOC3) one-wire: exactly one part, the Ethernet-address part (family `0x91`), across the captures swept, with no
  serial-memory part; nine of the machines carry a second controller with the identical single-part bus. Observed. The earlier
  datasheet counted 31 captures; [the IOC3 ports page](../ioc3/ports.md) says 40 of 40, which is larger and later, so prefer it.
  The IRIX one-wire loop walks past parts until it finds a readable Ethernet-address part and names the Origin 200 motherboard
  as an example of several, which is permissiveness, not inventory. IRIX skips the identity scan only on boards marked as separate
  I/O cards (Origin 2000), not on the Origin 200.

## Reset pins: additions

- The XBridge has `PE_PCI_RSTN(3:0)` and `PF_PCI_RSTN(3:0)` per port (XBridge specification printed pp. 37 and 39); its RST_PIN_N
  description is at printed p. 134. Linux `arch/mips/include/asm/pci/bridge.h` defines `BRIDGE_CTRL_RST(n)` as `n << 24`,
  `BRIDGE_CTRL_RST_MASK` and `BRIDGE_CTRL_RST_PIN(x)` (`db2ddb871435`, lines 421-423); nothing in the held Linux trees uses
  `BRIDGE_CTRL_RST_PIN`. OpenBSD `xbridgereg.h` and `xbridge.c` (`2df91d80c104`) have no definition and never change the field.
  Established (public source).
- The reset chapter lists `LLP_RST_N`, `PLL_RST_N` and `SIM_RST_N` as the chip's resets and derives the core reset from the link
  reset (printed p. 89), not from the RST_PIN_N bits. Inferred that a pin resets only the PCI devices wired to it.
- Unknown: the slot map. Would be settled by a shoehorn, carrier or Octane module schematic or photograph trace, or a firmware
  capture that clears one bit and reports the card that disappears.
