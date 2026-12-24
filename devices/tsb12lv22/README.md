# TI TSB12LV22 PCI-to-IEEE 1394 link controller

The TSB12LV22 is Texas Instruments' PCI-to-1394 link controller. It implements the IEEE 1394 OHCI 1.00 register interface and carries PCI identity `104c:8009`, revision `01`. On the Origin 3000 and Onyx 3000 I-brick it sits on the IO7 board's head F as PCI device 6. Its register and identity constants are in [devices/tsb12lv22/registers.md](registers.md), generated from [devices/tsb12lv22/registers.toml](registers.toml). Each item there carries its grade, and the default source is named at the top of that file.

Also searched as: TSB12LV22, OHCI-Lynx, `104c:8009`, FireWire controller, IEEE 1394 OHCI link, I-brick 1394, `ieee1394` driver.

This page holds what the register table cannot: the product boundary, PCI configuration, reset rules, interrupt rules, what the datasheet leaves open, and what the shipped I-brick PROM and IRIX driver expect of the part.

## What the contract rests on

The main source is the TI datasheet *TSB12LV22 OHCI-Lynx PCI-Based IEEE 1394 Host Controller*, SLLS290, July 1998. Page references below are to that publication. The facts here were checked against the Library PDF, and each carries its printed page.

The IEEE 1394 Open Host Controller Interface Specification, Release 1.1 (6 January 2000) is cited only where it says something about OHCI in general. Its 1.1-only requirements do not fill a 1.00 gap, so each such fact is marked inferred for this part.

Shipped code is cited as established only. That means the I-brick PROM 1394 probe and the IRIX 1394 driver, read from disassembly. A driver's expectation is not a measurement of the part.

The Linux `drivers/firewire` code corroborates the software interface.

The TI datasheet copy is the Library file `ti-tsb12lv22-slls290-199807.pdf`, 663,939 bytes, SHA-256
`64a976caa921a308a4bd55ca16606a0f0b68c23784820fe901514c9765035e51`. Printed pages 1 to 44 equal PDF pages 1 to 44;
PDF page 45 is TI's notice and page 46 a distributor advertisement, not part of the technical source. The cover
(SLLS290, July 1998, PRODUCTION DATA) and the TI notice carry no confidentiality legend. The OHCI 1.1 specification
(6 January 2000) is the Library file `ieee1394-ohci-1.1-20000106.pdf`, SHA-256
`2adec44d4cba783bfee233602ce58ac836442d9812efd4fb18386f48617945b0`; it has no confidentiality legend either. The 1.00
OHCI specification itself has not been qualified or read.

## Product boundary

The part is a PCI-to-1394 link controller. It supports 100, 200 and 400 Mbit/s. It needs a separate PHY, which supplies the 49.152 MHz clock and takes part in PHY and link ownership, register transfers and bus initialization (established, TI pp. 1, 6).

The registers are memory mapped and nonprefetchable (established, TI p. 1). The serial ROM is optional. The SDA pin is held low to show that no ROM is fitted (established, TI p. 6). An optional external 8 kHz input controls cycle synchronization (established, TI p. 6).

No PHY, port count, cable topology, GUID, subsystem identity or EEPROM image is fixed by the datasheet. A test configuration has to state those choices. A full controller also needs a PHY and bus contract and working DMA. Register probe values alone do not establish a working controller.

On the I-brick, the PHY part is unknown. Neither the PROM nor IRIX reads a PHY identity register, and no source held here names the part. A TI TSB41LV0x-series PHY is plausible on vendor grounds, but nothing here supports it (unknown).

## PCI configuration

PCI configuration registers a model needs, from the datasheet's reset diagrams (established unless noted; printed page in the last column). The register table in [registers.md](registers.md) holds only the identity constants.

| Offset | Register | Reset or value | TI page |
|---|---|---|---|
| `00`, `02` | vendor, device | `104c`, `8009` | 8 |
| `04` | command | `0000`; bits 8 (SERR# enable), 6 (parity error response), 4 (memory write and invalidate), 2 (bus master) and 1 (memory space) are read-write, bits 9, 7, 5, 3 and 0 read zero | 8 |
| `06` | status | `0210`: medium DEVSEL (bit 9) and capabilities list (bit 4) | 9 |
| `08` | class code and revision | `0c001001`: serial bus, IEEE 1394, programming interface `10` (OHCI), revision `01` | 9 to 10 |
| `0c`, `0e` | cache line, latency timer, header type, BIST | reset zero | 10 |
| `34` | capabilities pointer | `44` | 12 |
| `3c` | interrupt line (read-write), interrupt pin (read-only) | line zero; the pin text says `01` (INTA) and the reset diagram shows zero, which this page takes as an editorial error (inferred) | 12 |
| `3e` | MIN_GNT, MAX_LAT | the text says 2 and 4 when no serial ROM is detected; the reset diagram shows `0202`. Which is right is unknown; a read on a real part would settle it | 12 |
| `44` | capability ID `01` (power management), next pointer `00` | `0001` | 13 |
| `46` | power management capabilities | diagram `4001` (D3hot PME, version 1). The per-bit text on p. 14 says only bit 14 reads 1 in bits 15:11 (established); the summary's "01001b" would also set bit 11, so it is taken as an editorial error | 13 to 14 |
| `48` | PM control and status | reset zero. PME_STS (bit 15) is tagged `rc`. Table 2 defines `c` as cleared by a write of one, and Table 15 says a write of zero has no effect, so write-one-clear is inferred. Table 15's other sentence, "cleared by a write back of 0", conflicts with that. The PCI power management specification (not held) or a write test on a real part would settle it | 7, 14 |
| `fc` | GPIO control | `00001010`; GPIO0 and GPIO1 default to the bus manager contender and link power status pins | 16 |

BAR 1 is at configuration offset `0x14`. The datasheet says it is the base of memory-mapped TI extension registers and takes its field details from BAR 0 (established, TI p. 11). No extension register is documented, and the size of 2 KiB is inferred from a cross-reference. Its contents are unknown.

The BAR sizing text on TI p. 11 calls bits 31:11 "upper 20 bits". That range has 21 bits. The mask and the range agree with each other, so the mask is taken as the coherent address representation. The conflict is an editorial error in the datasheet and stays visible in review.

The datasheet's PCI table does not define the byte-level behaviour of the reserved configuration range `4c` to `f2`. Treatment of the bytes between named fields, and of PCI byte enables, needs the original interface specifications. A writable mask here does not establish an access-width rule.

For 1394a acceleration, the datasheet requires both enab_accel (PCI configuration `f4` bit 1) and aPhyEnhanceEnable (HCControl bit 22) to be set (established, TI p. 15). A serial EEPROM can preset `f4`. Whether an I-brick board uses that is unknown.

The PCI subsystem identification register at `f8` is not independent storage: its contents are aliased to the subsystem
register at `2c` (TI p. 15, "PCI register F8h"), which a serial EEPROM can initialise (p. 11). The link-enhancement
register at `f4` has `enab_unfair` in bit 7, `enab_insert_idle` in bit 2 and `enab_accel` in bit 1, and takes effect only
when HCControl `aPhyEnhanceEnable` is set (p. 15); established.

## Reset

The reset domains, as the datasheet gives them. `X` in a published reset diagram is an unspecified value, not a physical zero.

| Reset domain | Established effect | Still open | TI pages |
|---|---|---|---|
| Hardware and PCI reset | The published reset diagrams apply. An optional serial ROM loads the identity and bus-information fields it specifies | Exact timing, and which externally sampled inputs change at each reset. A logic-analyser capture of PCI RST# against the first register access on a real board would settle the timing | 6–7, 11–12, 20, 23 |
| Controller SoftReset | Flushes FIFOs, resets controller state and OHCI registers to hardware values unless an exception applies. PCI registers are not affected. HCControl bit 16 stays set during reset and clears on completion | Completion latency, reset of fields the datasheet leaves undefined, and persistence exceptions | 25, table 30 |
| SoftReset exception | BusOptions max_rec survives. Its hardware default is 2048 bytes (max_rec 10) | Other BusOptions fields have unspecified reset bits. Bit 27 is writable and resets to zero | 22–23, table 26 |
| D3hot to D0 | An internally generated reset leaves PM control and status unaffected | Remaining scope and timing of this reset, and the effect of writes to unsupported power states | 14 |
| 1394 bus reset | Clears NodeID validity and updates the self-ID generation. Sets the bus-reset event and turns off self-ID-complete | The PHY and bus state machine, and every field they affect, need the PHY and 1.00 contracts | 26, 28, 32 |

The datasheet's PM control and status bits 1:0 are the power state field, read and write, encoded `00` (D0), `01` (D1), `10` (D2) and `11` (D3hot) (TI p. 14, Table 15). The part supports only D0 and D3hot: the D1 and D2 support bits in the PM capabilities read zero (TI p. 14, Table 14; established). The D3hot to D0 transition runs an internal reset that leaves this register alone (TI p. 14; established). What a write of D1 or D2 does, and whether the field then holds it, is not stated and is unknown; the PCI power management specification the datasheet cites (revision 1.0, not held) or a write and read-back on a real part would settle it. Cycle timer, posted-write error address, NodeID validity and self-ID count are read and updated by the controller. Their update conditions in response to bus events are not specified here.

### GUID registers

GUIDHi (`24`) and GUIDLo (`28`) reset to zero, an illegal GUID. When the serial ROM is detected, both are loaded through the ROM interface after PCI reset and then cannot change. With no ROM, each may be written once and then holds (TI p. 23; established). OHCI 1.1 says a soft reset does not affect these registers and that firmware writes them once per power-on (OHCI 1.1 section 5.5.5; established for 1.1, inferred for this part). TI's SoftReset text says all OHCI registers return to hardware values "unless otherwise specified" and does not list the GUID registers as an exception, so whether a soft reset clears the written GUID on this part is unknown; a write, SoftReset and read-back on a real part would settle it. Whether a write after the lock is ignored or reported is not stated.

### Reset bits TI's diagrams leave unspecified

TI's reset diagrams mark some bit positions `X`: the datasheet gives no reset value, which is not a claim of zero. The
masks of such bits per register, with the TI page of the diagram (established as "unspecified"):

| Offsets | Unspecified-at-reset bits | TI pages |
|---|---|---|
| `004` | `00ff0000` (hardware read-data byte) | 20 |
| `00c`, `010` | `ffffffff` | 21 |
| `014` | `00000003` | 21 |
| `018` | `0000ffff` (CRC, no-ROM case) | 22 |
| `020` | `f0ff00c0` (bit 27 is writable and resets to zero) | 22 |
| `038`, `03c` | `ffffffff` | 24 |
| `050`, `054` | `40040000` (bits 30 and 18) | 25 |
| `064` | `fffff800` | 26 |
| `068` | `80ff0000` | 26 |
| `070`/`074`, `078`/`07c` | `ffffffff` | 26 to 27 |
| `080`/`084` | `47fb03ff` (implemented event bits; derived summaries are still computed; bit 30 is vendor-defined) | 27 |
| `088`/`08c` | `c7fb03ff` (vendor bit 30 as above) | 28 |
| `090`/`094`, `098`/`09c` | `000000ff` | 29 |
| `0a0`/`0a4`, `0a8`/`0ac` | `0000000f` | 30 |
| `0dc` | `ffffff00` | 30 |
| `0e0`/`0e4` | `00700600` | 31 |
| `0e8` | `0000003f` | 32 |
| `0ec` | `8fff0fff` | 32 |
| `0f0` | `ffffffff` | 33 |
| asynchronous context control | `000010ff` | 35 |
| isochronous transmit context control | `ffff10ff` | 36 |
| isochronous receive context control | `f00010ff` | 37 |
| all context command pointers | `ffffffff` | 36 to 38 |
| isochronous receive context match | `f1ffff7f` (bits 27 to 25 and bit 7 reset to zero) | 39 |

Documented reset exceptions still apply, notably BusOptions `max_rec` surviving SoftReset. Bit positions that TI does
not mark X reset to the value its diagram shows. (The context-register rows were checked against pages 35 to 39 of the
manual; the other rows follow the datasheet record and match the unit's register docs where the unit states them.)

## Interrupts

The defined interrupt event bits are 26 to 19, 17 to 16 and 9 to 0. Bit 30 is vendor-defined and its meaning is not given (unknown). Bits 7 and 6 are derived summaries, not independent latches (established, TI pp. 27–29, tables 34–35):

- Bit 7 is the OR of the isochronous receive event and mask.
- Bit 6 is the OR of the isochronous transmit event and mask.
- Software writes to the summary positions have no effect.

The other named events are latched. Source edges and software writes to IntEventSet can set them.

- Reads of IntEventClear return IntEvent AND IntMask. Reads of either mask address return IntMask (established, TI pp. 27–29).
- Mask bit 31 enables external interrupt delivery on INTA, together with the enabled pending sources. INTA follows the pin table (established, TI pp. 12, 28–29).
- Pending event state stays separate from the mask. The interrupt output must be recomputed when the mask changes (established, TI pp. 17, 27–30).
- A bus reset sets busReset and turns off self-ID-complete at the same time (established, TI p. 28).
- A fatal context error sets unrecoverableError. Normal interrupts for the responsible contexts are blocked while that event stays set (established, TI p. 27).
- A cycle-too-long event clears cycleMaster, and cycleMaster cannot be set again until the event is cleared (established, TI pp. 27, 31).

The datasheet says in one place that event bits clear only by software. That conflicts with its explicit bus-reset effect. The specific effect is recorded above, and the general statement is not used.

The event bit numbers are in TI Table 34 (p. 27 to 28; established): phyRegRcvd 26, cycleTooLong 25, unrecoverableError 24, cycleInconsistent 23, cycleLost 22, cycle64Seconds 21, cycleSynch 20, phy 19 (the PHY requests an interrupt through a status transfer), busReset 17, selfIDcomplete 16 (TI prints "selfDcomplete"), lockRespErr 9, postedWriteErr 8, isochRx 7, isochTx 6, RSPkt 5, RQPkt 4, ARRS 3, ARRQ 2, respTxComplete 1, reqTxComplete 0. Bit 18 has no row and its reset state is zero in the diagram. The IRIX driver tests it as clear before a PHY register access (established); in OHCI 1.1 that bit is regAccessFail, set when a register access fails for want of the PHY's SCLK clock (the IntEvent table in section 6.1), which this datasheet does not define. The PROM and IRIX masks (`0x03aa03f3`) enable bits 25, 24, 23, 21, 19 and 17 and the event bits 9 to 4, 1 and 0, not 16 or 26.

- Isochronous transmit and receive event registers: reads of the clear address return the event bits ANDed with the context
  mask (IsoXmitEvent and IsoXmitMask, IsoRecvEvent and IsoRecvMask); the set address and the event state keep pending bits
  independently of the context mask; the only way to clear a bit is to write a one to the clear address; bits are set by the
  asserting edge of the source or by a one written to the set address. Reads of either address of a context mask register
  return the mask (established, TI pp. 29 to 30).

## Link and PHY rules

LPS (HCControl bit 19) must be set before any PHY or link communication (established, TI p. 25). Clearing linkEnable disconnects the controller at once: no packet is received, processed or sent. Software sets linkEnable when it is ready and then forces a bus reset (established, TI p. 25). Write-posting enable can change only while linkEnable is zero (established, TI p. 25).

PHY read and PHY write commands are mutually exclusive. Receiving a PHY transfer sets rdDone and raises the PHY-register-received event (established, TI pp. 27, 32). Timing, and the behaviour with no PHY attached, are unknown.

PHY completion, node-ID validity and self-ID-complete depend on PHY and bus operation that this unit does not describe. Their register values are not evidence of a live bus.

## Not in the datasheet

These are unknown and block any claim beyond the register stage:

- DMA. The datasheet has no descriptor formats, command or event encodings, branching rules, transfer status, residual counts, completion timing, data ordering, bus retry behaviour or PCI error mapping. The context register offsets are in its register map (Table 20). No DMA or completion behaviour is established here.
- Isochronous receive context count. The event and mask reset diagrams mark only bits 3 to 0 as implemented (TI pp. 29 to 30) and the register map text prints the context index as "0,1,2,3,...4"; OHCI 1.1 puts the minimum at four, so four is inferred, not stated. Writing all ones to IsoRecvIntMaskSet and reading it back, which OHCI 1.1 section 10.4.4 gives as the way to count them, would settle it; the isochronous transmit side is eight (bits 7 to 0, index 0 to 7).
- Cycle scheduling, channel and tag matching, and bus operation.
- SBP-2. The datasheet does not specify it. A storage target needs its own public contract for discovery, login, request chains, status and reset.
- Attached PHY behaviour, EEPROM contents and the I-brick's interrupt wiring.

## Shipped software expectations

Verification note: the register offsets, field bits and reset states in the unit were re-read against SLLS290 (July 1998), whose printed pages equal its PDF pages. Two corrections came out of it: the isochronous receive channel mask at `0x70` is the high register (channels 32 to 63) and `0x78` the low one, and the `0x50` bit 30 field is named for the datasheet's `noByteSwapData`. The PROM constants were later located in the I/O PROM image (see the image addresses under PROM probe); the IRIX register values were read from the 6.5.30 IP35 `fire.a` member `fw.o`.

This section records what the shipped I-brick PROM 1394 probe and the IRIX 1394 driver do with the controller. The probe and driver code was read from disassembly. Under the rule for shipped code, these readings are software expectations of the part. Where a step rests on a reading of loop shape or an indirect call, it is marked inferred. Image addresses are file offsets into the I/O PROM payload `io7prom.bin` (SHA-256 `f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`, link base `0xc000000013000000`), from IP35 PROM 6.210.

### PROM probe

The probe runs without interrupts. It never sets masterIntEnable and polls the masked event view instead.

Its register writes, in order:

1. HCControlSet `0x00080000` (LPS, `0x8c804`). Then BusOptions `0xe064a002` (`0x8c7dc` to `0x8c810`), the self-ID buffer pointer, LinkControlSet `0x00100600` (cycle timer enable, receive self-ID, receive PHY packets; `0x8c86c`), and HCControlSet `0x400e0000` (no byte swap of data, LPS, posted-write enable, linkEnable; `0x8c8bc`). All four constants are loaded as immediates and stored to the register offsets named here (established for the code). It writes the configuration ROM header and map, builds descriptor rings for two asynchronous receive contexts, writes their command pointers and sets run. It writes no programPhyEnable or PHY-enhancement bit.
2. IntMaskSet `0x03aa03f3` (`0x980a0`, stored to register `0x88`). The mask includes busReset. It does not include selfIDComplete or masterIntEnable.
3. It reads GUID high and low and prints a banner.
4. It fills the 2 KiB self-ID buffer with the pattern `0xdeadbeef`, to tell a fresh write from stale data.
5. It starts a bus reset with one PHY write, PhyControl `0x0000417f` (write register 1, data `0x7f`: initiate bus reset, gap count 63; the caller passes register 1 and data `0x7f` at `0x8c798`, and the write routine at `0x45358` builds PhyControl as `0x4000`, the register number shifted left 8 and the data byte). It polls wrReg until it clears, ten polls in all. On timeout it logs a message and carries on.
6. It polls the masked event view until the attach finishes or a bound expires. While the masked view reads nonzero it writes IntEventClear with the bits it saw, except busReset and selfIDComplete, which their own handlers clear.

It reads no PHY register. Its only PhyControl write is the register 1 write above.

The waits, with their bounds:

- PHY write: wrReg reads zero. Ten polls, then it logs and continues.
- Event drain: no bound. A masked event that stays set holds the probe in this loop.
- busReset clear after writing `0x00020000` to IntEventClear, and selfIDComplete clear after writing `0x00010000`: each waits on the raw bit with no bound. A raw bit that stays set after the write holds the probe forever.
- Self-ID data valid: the error bit clear, the generation in the buffer header matching SelfIDCount, the last buffer quadlet no longer `0xdeadbeef`, and busReset not set again. Up to about 16 reads, then another bus reset, at most four retries.
- Self-ID packets: each packet has bits 31:30 as `10`, and each inverse XORs to all ones. Port connections form a tree. If the root bit is set, the last packet's PHY ID equals the node number.
- Attach phases: 15 time-of-day seconds per phase, or 60 when a driver variable equals 10 (meaning unknown).

For a link with no PHY the waits time out, provided the time-of-day clock advances: the PROM then logs a failure and returns success, so boot continues. With a clock that never moves the bounds never expire (see Time-of-day clock). Which of the two the I-brick is in is unknown: the clock part on the IOC3 external bus is not identified.

The bus-reset handler reads NodeID first, taking the root bit and the node number. It does not test idValid. It then writes LinkControlSet cycleMaster if the node is root, otherwise LinkControlClear for that bit.

With two or more nodes, phase 2 reads remote configuration ROMs, which requires asynchronous transmit and receive. That path was not read in full (inferred).

Additions to the write order and wait list above (established, PROM 6.210 I/O PROM payload, read in full for these
paths; no PROM image addresses were recorded, see the verification note above):

- Step 1 detail. The two asynchronous receive contexts are the request and response receive contexts: it writes their command
  pointers `1cc` and `1ec` and sets run by writing `0x8000` to `1c0` and `1e0`.
- Banner. The number printed with `Probing ieee1394 Adapter` is the low byte of the key the attach receives; that this is a
  controller index and not the PCI device number is inferred.
- Timing units, all inferred: the PHY-write wait is ten polls with a short delay between, about 100 ms in all, and on timeout
  it logs and continues; the event poll waits about 500 us between polls; the self-ID data-valid loop makes about 16 reads
  20 ms apart before forcing another bus reset, at most four retries.
- The probe's only PHY-register access is the register 1 write; the 1394 code has no PHY read request (rdReg, bit 15) on any
  direct path. A request through a function pointer is not excluded, so "no PHY read" is inferred.
- Event drain: each poll writes IntEventClear with the bits it saw except bits 16 and 17, which only their handlers clear.
- Self-ID wait after the bus reset: it ends when raw IntEventSet (`080`) bit 16 is set or when the elapsed time-of-day seconds
  reach the bound. The comparison in the loops at `0x8f104` to `0x8f11c`, `0x94c4c` to `0x94c5c` and `0x98168` to `0x98180` is an
  unsigned less-than on the elapsed seconds, so a reading that jumps past the bound still ends the wait. The bound in the first
  two is a per-controller word divided by 100, plus one; its value was not traced, so a reading of exactly five is not
  confirmed (unknown).
- Self-ID packet checks, in full: after the header quadlet come packet and inverse pairs; each packet has bits 31:30 = `10` and
  its inverse XORs to all ones; port-connection counts form a tree (as many parent ports as child ports, one root, fewer than
  64 nodes); if NodeID root (bit 30) is set the last packet's PHY ID (29:24) equals NodeID 5:0.
- Attach phase 2 (node probe) finishes without any bus transaction when the self-ID data holds fewer than two nodes, and skips
  its own node.
- Handler order: the bus-reset handler waits for selfIDComplete, clears busReset, then writes AsynchronousRequestFilterHiSet
  `0x7fffffff` and AsynchronousRequestFilterLoSet `0xffffffff` before it examines the self-ID data; it reads NodeID (`0e8`) first
  (root bit 30 and node number 5:0) and does not test idValid (bit 31); once the packets pass it writes LinkControlSet
  `0x00200000` (cycleMaster) if root, else LinkControlClear of that bit.
- The two attach bounds are 15 time-of-day seconds each, or 60 when a driver variable equals 10 (meaning unknown). Expiry logs a
  failure and returns success; a link with no working PHY would end this way, with the message `ohci_attach: Failed to reset during attach`.

### Time-of-day clock

Both attach bounds and the self-ID wait are measured in seconds from a time-of-day clock, not from a hub counter;
the setup delays use a hub counter and finish before the banner prints. How the PROM's clock reader works (established,
PROM code read in full):

- It finds the IOC3's (failing that, the IOC4's) external-bus window and uses the part at offset `0x80000` from the function's
  base.
- On first use it picks one of two register layouts. It writes 0 to byte `0xb`, `0xff` to byte 6, then `0x80` to byte `0xb`. If
  byte 6 reads back `0xff` (plain NVRAM there) it uses the layout with a control byte at `0x7ff8` and BCD seconds through year at
  `0x7ff9` to `0x7fff` (M48T35 style). Otherwise it writes 0 to the command byte `0xb`, reads BCD seconds, minutes, hours, date,
  month and year at bytes 1, 2, 4, 8, 9 and `0xa`, then writes `0x80` to byte `0xb`. Which part uses the second layout is
  unknown; no source read names it.
- The attach loop takes a start reading, polls the controller, takes a new reading and leaves when the unsigned difference
  reaches the bound. A clock that does not move never ends the wait; one that steps backwards ends it at once (the unsigned
  difference becomes huge). The self-ID wait uses the same compare (see the bullet under PROM probe).
- Both layouts convert the BCD year as year plus 1970. Only elapsed seconds matter here, so another year base (the I-brick's
  Timekeeper uses 1968 in its own page) does not change the probe.
- With no part answering on the IOC3 external bus every byte reads zero, byte 6 does not read back `0xff`, the second layout is
  chosen and the seconds never move: the bounds never expire and the probe stays in the masked-event poll. Three PROM waits have
  no bound at all (the event drain and the spins after clearing busReset and selfIDComplete), so a masked event or a raw bit
  that stays set after a write-one-to-clear holds the PROM forever.

### BAR placement

The CPU part of the IP35 PROM, not the I/O PROM, sets up each device on the bridge (established, per-device PCI set-up
routine read in full for this path). It computes one window base per device: window index `2n + 2` for devices 0 to 2 and
`n + 4` for devices 3 to 7, plus 16 times the bridge's widget number, shifted left by 20, then ORs in the PCI function number
shifted left by 19 and bit 23 of the bridge's own address. For function 0 of device 6 on widget 15 this is `0x0fa00000`. It
programs the bridge's Device(6) register with that window (base field `0xfa`, memory space) and sets memory and bus-master enable
in the PCI command register. It then writes BARs by PCI identity without sizing any BAR (it never writes all ones): for
`104c:8009` (this part), `104c:8019` and the QLogic ISP1020, ISP12160 and ISP2200 it writes the window base into both BAR0 and
BAR1; for a CMD IDE part five consecutive 4 KiB-spaced bases; for every other device BAR0 only, clearing BAR1 if BAR0 reads back
as a 64-bit BAR.

The I/O PROM's 1394 code reaches the OHCI registers at offset 0 of device 6's bridge window and never reads either BAR; it reads
only the PCI identity and revision. It picks the window from a per-device key, adding 8 MB when either of two key bits is
nonzero; whether that form, and the CPU PROM's bit-23 term, apply on IO7 was not checked (unknown; the 8 MB term is zero in the
case above). No access to an extension register was seen in the paths read (inferred for the whole 1394 code). TI documents no
extension register, gives no size other than the cross-reference to BAR0 (2 KiB, inferred), and says nothing about two BARs
programmed to one base; overlapping BARs give undefined results by the PCI rule, and nothing here says which decoder answers.

On a real I-brick the OHCI registers are expected to answer at the shared base. That follows from the shipped PROM driving the controller only there, and from published inventories that show the controller working under IRIX (inferred). The PCI rule for overlapping BARs gives undefined results, and nothing here says which decoder answers. The datasheet's extension decode is not documented, so this stays open until a datasheet or a PROM console that shows a 1394 probe succeeding on an I-brick settles it.

### Byte order of the self-ID buffer

OHCI 1.1 says the noByteSwapData control does not swap self-ID quadlets, because PHY packet data is not byte-swapped (1.1 sections 1.6 and 5.7.1). That is established for 1.1 only. For the 1.00 part it is inferred. Linux reads the self-ID buffer as little-endian quadlets, and the controller writes each quadlet as one 32-bit PCI value (inferred).

The PROM sets noByteSwapData, copies the buffer with a plain byte copy and reads each quadlet as a big-endian 32-bit value. Its checks pass only if each quadlet reaches memory as its numeric value. Whether the direct-DMA swap bit on the device register is set for device 6 is unknown.

Public Linux `drivers/firewire/ohci.c` (the revision the datasheet pinned) reads the self-ID buffer as little-endian quadlets,
and only an Apple controller gets the big-endian header quirk (established, public driver). The direct-DMA swap bit
(bit 19) of the bridge Device(6) register resets clear and neither PROM image was found to set it by a search of direct writes
to the device registers (inferred; pointer paths were not searched). The CPU PROM's device set-up keeps bits 31:13 as read; the
I/O PROM's own mapping code sets or clears only bits 12 and 13 (memory space and programmed-I/O swap) per mapping; what bit 13
holds for device 6 during the 1394 probe, and so the OHCI register byte order there, was not traced (unknown). [The bridge byte-order page](../bridge/byte-order.md)
places a swap-clear direct DMA from a 32-bit slot with bytes reversed in each word, which turns the PCI little-endian quadlet
into its big-endian numeric value; that table covers processor-to-PCI only, so the DMA direction is inferred.

### IRIX 1394 driver

The IRIX driver is interrupt driven. Its mask is the PROM's mask plus masterIntEnable (`0x83aa03f3`). It needs INTA to reach the CPU.

For this PCI identity it starts a bus reset at once with PhyControl `0x000041ff` (write register 1, data `0xff`: force root, initiate reset, gap count 63). It first checks that raw IntEvent bit 18 is clear, and fails the write if it is set. Bit 18 has no row in TI's table and resets to zero, so it must read zero (inferred). The write sets PhyControl to `0x4000`, the register number shifted left 8 and the data byte, and polls wrReg up to ten times with a one-tick delay (`fire_write_phyreg`, `fw.o` offset `0xc734`).

It then reads PHY register 1 back inside the same call (`fire_read_phyreg`, `fw.o` offset `0xc948`). It first writes `0x00040000` to IntEventClear, clearing bit 18, and not bit 19. It writes PhyControl `0x00008100` (read register 1) and within ten polls needs rdReg clear, bit 18 still clear, and rdDone set with rdAddr equal to 1. It takes rdData (bits 23:16), writes `0x00080000` to IntEventClear to clear bit 19 (the datasheet's `phy` event) and returns the data. A timeout fails the attach with a bus-reset error. A clock-check routine for two other device ids does the same bit 18 clear before its register 1 read.

So IRIX needs PHY register read completion, which the PROM does not. The write routine returns the value the read gave; whether any caller tests it was not read and is unknown. The waits are ten polls each.

No PHY register reset value is held. The PHY part is unknown, and both the PROM and IRIX write gap count 63 into register 1 themselves, so neither relies on a reset value. A model that returns gap count 63 from register 1 after reset is inferred.

The driver writes only PHY register 1. Register 1 has the root-holdoff bit (bit 7), the initiate-bus-reset bit (bit 6) and the gap count (bits 5:0). Bit names follow the Linux `core.h` definitions (inferred).

For two other TI device IDs (`8020`, `8024`) it first runs a PHY clock check (a read of PHY register 1); the TSB12LV22 does not
take that path. Only the attach register path, the bus-reset routine and the PHY register routines were read; the driver's own
reset, self-ID and probe handlers were not, and it starts bus resets from other places too (unknown). The only direct caller of
the PHY register write is the bus-reset routine, but calls through function pointers are not excluded, so "IRIX writes only PHY
register 1" is inferred. IRIX needs `0x000041ff`: register 1 with force-root (bit 7), initiate-reset (bit 6) and gap count 63.

### hinv inventory line

IRIX prints `Version 0 0` for this controller (established, IRIX 6.5.30 1394 driver and `/sbin/hinv` read for this
path; neither the OHCI Version register nor the GUID ROM produces it). For an ordinary controller the driver adds an inventory
record of the IEEE 1394 class with type 0, unit 0 and a state equal to the PCI revision ID byte. For TI device IDs `8020` and
`8024` it instead sets a flag and uses type 1 with state `0x10100` plus the revision, which hinv labels as a DMediaPro DM10
option; the TSB12LV22 does not take that path. hinv prints a type-0 record as `Type: OHCI, Version %s %d`. The `%d` is the unit,
always 0. The `%s` is a fixed string `"0"` in hinv's read-only data whenever the state is nonzero; hinv prints the string
`0x104C-1` there only when the state is 0, or when the state is 1 and the controller field equals `0x8009104c`, the TSB12LV22's
PCI identity. So `Version 0 0` means only "PCI revision nonzero, unit 0". Two published inventories from real IP35 systems print the
same line, each with a 1394 CD-ROM attached (established). A controller returning revision 0 would print `Version 0x104C-1 0`. The
string-selection rule above is the full reading of the driver and hinv for this path.

### What a one-node bus looks like to the PROM and IRIX

For a lone node with no cable the PROM and IRIX are expected to see (inferred from the checks above and from the OHCI
self-ID size definition): after the register 1 write with the reset bit set, wrReg reads zero; busReset (bit 17) sets and then
selfIDComplete (bit 16); SelfIDCount reads error 0, size 3 (header, one self-ID packet and its inverse) and the generation found in
buffer quadlet 0; quadlet 1 is a packet-0 self-ID with bits 31:30 = `10`, PHY ID 0 and no connected port, quadlet 2 its inverse
(a buffer pre-filled with `0xdeadbeef` has quadlet 2 overwritten); NodeID reads root (bit 30) with node number 0; after the
PROM writes IntEventClear `0x00020000` and then `0x00010000`, the raw view (`080`) reads each bit clear at once; PhyControl
`0x8100` clears rdReg, sets rdDone with rdAddr 1 and rdData equal to PHY register 1, and IntEvent bit 18 reads zero throughout.

## DMA and descriptor formats

The TI datasheet has no descriptor formats (see Not in the datasheet). The 1394 OHCI 1.1 specification
describes them, and its requirements are inferred for this 1.00 part: each asynchronous transmit packet is one
descriptor block of an `OUTPUT_LAST-Immediate` command, or an `OUTPUT_MORE-Immediate` followed by up to five
`OUTPUT_MORE` commands and an `OUTPUT_LAST`; `OUTPUT_MORE` and `OUTPUT_LAST` are 16 bytes and the immediate forms 32
bytes, all on 16-byte boundaries, with a command, key, branch control and request count in the first doubleword
and a data address in the second; a block may not exceed 128 bytes (OHCI 1.1 section 7.1, printed pp. 69 to 71).
Receive, isochronous and bufferFill descriptors are in the same specification's chapters 8 to 10. Which of these
this part implements beyond what the 1.00 register summary shows is unknown; it would be settled by the OHCI 1.00
specification or a 1394 capture driven by a driver for the part.

### DMA context registers (TI Table 20, printed pp. 17 to 19, and pp. 35 to 39; established)

Offsets (the TI table lists each context as a control set/clear pair, a reserved word, a command pointer):
- Asynchronous request transmit (ATRQ): ContextControlSet `180`, Clear `184`, CommandPtr `18c`.
- Asynchronous response transmit (ATRS): `1a0`, `1a4`, CommandPtr `1ac`.
- Asynchronous request receive (ARRQ): `1c0`, `1c4`, CommandPtr `1cc`.
- Asynchronous response receive (ARRS): `1e0`, `1e4`, CommandPtr `1ec`.
- Isochronous transmit context n: `200 + 16n` set, `204 + 16n` clear, CommandPtr `20c + 16n`; the table gives n as 0 to 7.
- Isochronous receive context n: `400 + 32n` set, `404 + 32n` clear, CommandPtr `40c + 32n`, ContextMatch `410 + 32n`;
  the table's text gives n as "0,1,2,3,...4", which does not settle the count (the event bits 3:0 give four, inferred).

ContextControl bits (Tables 47 to 50, pp. 36 to 38): `run` 15 (software sets and clears; the controller changes it only
on hardware or software reset), `wake` 12 (software sets; the controller clears it on every descriptor fetch), `dead` 11
(set by the controller on a fatal error, cleared when software clears `run`), `active` 10, `spd` 7:5 (000 = 100, 001 = 200,
010 = 400 Mbit/s; meaningful only for receive contexts), `eventcode` 4:0 (the acknowledge or internal error code). Isochronous
transmit adds `cycleMatchEnable` 31 and `cycleMatch` 30:16. Isochronous receive adds `bufferFill` 31, `isochHeader` 30,
`cycleMatchEnable` 29 and `multiChanMode` 28 (only one receive context may use the channel masks in multi-channel mode;
more than one gives undefined results). CommandPtr: `descriptorAddress` 31:4 (16-byte aligned block), `Z` 3:0 (number of
contiguous descriptors; zero means the address is not valid). ContextMatch (Table 51, p. 39): `tag3..tag0` 31:28, `cycleMatch`
24:12, `sync` 11:8, `tag1SyncFilter` 6, `channelNumber` 5:0.

Editorial errors in the TI text: the Table 20 command-pointer offset for ATRQ is `18c` but p. 36 says `19c`; the p. 35 list labels
`1e0` and `1e4` as ATRS where the table says ARRS, and p. 36 labels `1cc` and `1ec` as ATRQ and ATRS; the match register address
is printed `410Ch`; the isochronous transmit event clear register is printed `84h` on p. 29 (the table says `94h`). The isochronous receive row of the register map gives the context index as "0,1,2,3,...4" (see Not in the datasheet).

## Byte order

See "Byte order of the self-ID buffer" under Shipped software expectations: the PROM sets noByteSwapData and reads
quadlets as big-endian, the Linux driver reads them as little-endian, and the swap is the bridge's setting.

## Error behaviour

The datasheet's error events are in Interrupts: a fatal context error sets unrecoverableError and blocks the
responsible contexts' normal interrupts until cleared, a cycle-too-long event clears cycleMaster, and a posted write
error latches its address in a register (established, TI pp. 27 to 31). The PROM's recovery for a failed bus reset or
a stale self-ID buffer (retry up to four times) is under PROM probe.

## Timing and ordering

The ordering rules the datasheet states are under Link and PHY rules (LPS before any PHY or link traffic, linkEnable
cleared disconnects at once, PHY read and write mutually exclusive) and Interrupts (the mask change recomputes the
interrupt output). Timing of PHY completion and reset is unknown (see Link and PHY rules); the PROM and IRIX bounds on
their waits are under Shipped software expectations (established).

## Revision differences

This page's part is TSB12LV22 revision `01` at `104c:8009`. The OHCI 1.1 specification adds requirements the 1.00
interface does not have (self-ID byte order, out-of-order AT pipelining, extra events); this page treats each as
inferred for the part. Whether the I-brick carries any other TSB12LV2x revision is unknown; a published inventory of a
second I-brick would settle it.

## Errata and driver workarounds

No TI errata sheet for the TSB12LV22 is held. The datasheet's editorial conflicts are recorded where they arise: the
BAR sizing text (PCI configuration) and the statement about event bits clearing only in software (Interrupts). The
driver and PROM adaptations are the PROM writing the window base to BAR0 and BAR1 without sizing them (BAR placement)
and the IRIX driver's check that IntEvent bit 18 stays clear (IRIX 1394 driver); both are software expectations.

## Board wiring

The part is PCI device 6 on head F of the IO7 board of the Origin 3000 and Onyx 3000 I-brick (see the opening
paragraph). The PROM drives the OHCI registers at the shared BAR0 and BAR1 window base (BAR placement; the IRIX use of the same window is inferred), and the
IRIX driver needs INTA to reach the CPU. The PHY part, the 1394 connector and the interrupt pin routing are not in a
held source; the board schematic or a photograph of the IO7 would settle them (see Unknown).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers.md](registers.md) and [PCI configuration](#pci-configuration) |
| reset values | [Reset](#reset), including [the bits TI leaves unspecified](#reset-bits-tis-diagrams-leave-unspecified) |
| bring-up sequence | [PROM probe](#prom-probe) and [IRIX 1394 driver](#irix-1394-driver) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats), including [the context registers](#dma-context-registers-ti-table-20-printed-pp-17-to-19-and-pp-35-to-39-established) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) and [Time-of-day clock](#time-of-day-clock) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Shipped software expectations](#shipped-software-expectations) |
| pixel formats and arithmetic | Not applicable: a 1394 link controller carries no pixel data |
| algorithms | Not applicable: the link controller's computations (CRC, self-ID parsing) are fixed by the 1394 and OHCI specifications and the page records no device-specific one |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Unknown

- The PHY part on the I-brick, and whether the board uses 1394a acceleration. The `TI 1394` string in both PROM payloads labels the PCI link controller in a
  device-type table, not the PHY. Neither the PROM nor IRIX reads a PHY identity register, and neither writes a PHY register
  other than register 1 (established for the PROM; inferred for IRIX). A photograph of the PHY's package marking would settle the part.
- Reset values of the bits TI's diagrams mark unspecified (listed under Reset); the other registers' reset values are in the table. A register read straight after reset on a real part, before any driver runs, would settle them.
- DMA, cycle scheduling, SBP-2 and every PHY or bus behaviour beyond the register stage. The OHCI 1.00 specification (not held) for the descriptor formats, and a bus analyser capture or a driver trace on a real part for timing, would settle them.
- The I-brick's topology beyond what the inventories show: the controller and an internal CD-ROM. No inventory lists a PHY, and none could, because a PHY is not a PCI function.

## Cold read

Last read at 31e299e75343 on 2026-12-24: 4 gaps fixed, 10 hardware-only, 19 model approximations listed below.

- Reset is zero for every bit TI leaves unspecified, including node number and bus options 31:28. Partial: the reset values of those bits.
- MIN_GNT and MAX_LAT read 2 and 4 (text); the reset diagram shows 2 and 2. Partial: which no-ROM value the part reads.
- Only aligned 32-bit accesses reach the registers; other widths are refused. Partial: byte and halfword behaviour, since TI's Table 2 gives access tags and no byte-lane rule.
- SoftReset keeps both GUID values and their write-once locks. Partial: whether SoftReset clears a written GUID.
- Writes of D1, D2 or D3hot to PWR_STATE leave the part in D0 and log, although TI says the part supports D3hot. Partial: what writing `01` or `10` does.
- One lone PHY answers PHY register 1 only, reset to gap count 63; other PHY registers are refused. Partial: the PHY identity and the register 1 reset value.
- PHY reads and the bus reset complete synchronously. Partial: PHY completion timing.
- A bus reset stores a one-node self-ID with S400 speed and link-active bits. Partial: the speed and link bits a real PHY reports.
- Self-ID quadlets are stored little-endian whatever noByteSwapData holds. Partial: whether device 6's direct-DMA swap bit is set.
- SoftReset completes before the write returns. Partial: SoftReset completion latency.
- The cycle timer is plain storage and never counts, although the register description says it counts.
- Posted-write error address is never written. Partial: the conditions that update it.
- Link control bits 21 and 20 (cycle master, cycle timer enable) are refused and not stored. Partial: cycle scheduling behaviour.
- No DMA: setting run or wake starts nothing, and dead and active never set. Partial: DMA and completion behaviour.
- CSR control writes are refused and the done bit stays set, where the page says a write clears done.
- Config bytes `4c` to `f2` read zero and ignore writes. Partial: byte treatment in that reserved range.
- With BAR 1 equal to BAR 0's base, extension accesses reach the OHCI registers. Partial: which decoder answers at a shared base.
- GUID ROM writes are refused, since no ROM is fitted. Partial: GUID ROM access with no ROM.
- GPIO writable mask `0x3131b1b1` is a model choice, and interrupt event bit 30 is not stored. Partial: GPIO write effects and the meaning of bit 30.
