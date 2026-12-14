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
  for node `nasid`, vector in the low bits; the Bridge interrupt-destination upper word holds vector << 24, target widget
  bits 19:16 and address bits 15:0 (6.5.7 `pcibr_setwidint`; the 6.5.30 object lays the fields out as described in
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
address, latches it, and raises the error interrupt; a store that ends in a bus error instead of the error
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
