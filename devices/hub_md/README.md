# Hub memory and directory

The Hub's memory and directory unit is its memory controller and the keeper of the coherence
directory. It sits at offsets `0x200000` to `0x2000ff` in the Hub register space, with the
performance counters at `0x210000` and the microcontroller/UART blocks, slot identity and indicator
registers at `0x220000`. The register list, the census reach and the reset-value status are in
[devices/hub/registers.md](../hub/registers.md). The field layouts added here are in
[devices/hub_md/registers-extra.md](registers-extra.md), built from
[devices/hub_md/registers-extra.toml](registers-extra.toml).

Also searched as: Hub MD, memory controller, directory controller, DIMM or SIMM bank sizing, back door, boot flash
controller, microlan NIC, `MD_MEMORY_CONFIG`, `MD_SLOTID_USTAT`, `MD_MLAN_CTL`. How the IP27 PROM probes the banks, starts
refresh and fills the directory: [memory-sizing-and-init.md](memory-sizing-and-init.md).

Mapped uncached accesses, the region-present register and the memory configuration word, as the PROMs and IRIX use them: [platforms/decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md).

## Added from the public header

The field layouts, bank-size codes and default constants come from the public Linux SN0 Hub
memory and directory header (Linux v7.2-rc7). The header
gives names, masks and shifts. It gives no access types and no reset values, so the reset of each
register stays unknown and the header's default constants are graded inferred.

- **Memory configuration.** Eight three-bit bank size codes at bits 23:0, a four-bit reply
  guarantee at 27:24, the directory format bit at 28 and the ignore-ECC bit at 29. Bit 30 has a
  name and no stated meaning. The I/O protection enable is bit 31. The header also gives a DIMM 0
  select at 33:32 and four five-bit timing fields: the write and cycle timings of the boot flash at
  48:44 and 53:49, and a second pair the header calls UCTLR at 38:34 and 43:39. Their meanings are
  inferred from the names, except the DIMM select: the IP27 PROM sets it to 2 while it exchanges the size codes of
  bank pairs (0,1), (2,3), (4,5) and (6,7), and the IRIX kernel XORs it with address bits 31:29 to name a failing
  module (both established; that the select permutes which DIMM serves a bank window is inferred). See
  [platforms/decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md).
- **Bank size codes.** Code 0 is empty. Codes 1 to 10 are 8 MB, 16 MB, 32 MB, 64 MB, 128 MB, 256
  MB, 512 MB, 1 GB, 2 GB and 4 GB. The bank size in bytes is 4 MB shifted left by the code. The
  header annotates codes 0, 4, 5 and 7 as valid in the memory configuration register, and code 3
  as broken in the first Hub revision. Codes 8 to 10 do not fit a three-bit bank field, so the
  table is wider than the register can store.
- **Default constant of the memory configuration.** The header's default composite is
  `0x001e_7fbc_3fff_ffff`. It is a value software writes as a starting point, so it is inferred
  and is not a reset read from hardware.
- **Bank granule and build modes.** The header's bank index is address bits 31:29, a 512 MB
  granule. Its build modes give four banks in N mode and eight in M mode.
- **Directory format.** Clear selects the standard format and set the premium format. The
  directory state values are shared 0, poisoned 1, exclusive 2, busy shared 3, busy exclusive 4,
  wait 5 and unowned 7.
- **Refresh control.** Enable at bit 63, a twelve-bit counter at 23:12 and a twelve-bit threshold
  at 11:0. The header's default is `0x400`.
- **Outgoing queue size.** Reply queue size at 13:8 and request queue size at 4:0. The header's
  default is `0x3212`. The PROM writes that default; the IRIX kernel's per-node initialisation then writes `0x3012`
  (reply size 0x30, request size 0x12) to avoid queue-overflow corruption (IRIX source, node hub initialisation;
  established). The Origin 300/Tezro equivalent, reported by an emulator log as "MD register `0x40050`", is a
  different layout at hub offset `0x7c0050`: see [the Bedrock memory page](../bedrock_md/README.md).
- **One-wire control.** Two seven-bit phase fields, a ten-bit pulse field at 19:10, an eight-bit
  sample field at 9:2, a done bit at 1 and a read-data bit at 0. The header's own mask for the
  first phase field contradicts its shift, so the position of the second phase field (26:20) is
  inferred from its shift constant.
- **Slot identity and status.** A flash PROM ready bit at 4, an I2C interrupt bit at 3, a slot ID
  at 2:0 and three clock and sync bits at 7 to 5. The IRIX source also defines a four-bit PIMM field at 7:4 (`0xf` = no processor module) and an SN00
  slot bit at 7, both overlapping bits above; the decode of the slot field is in the register row in [hub](../hub/README.md).
- **Error latches.** The directory, memory, protocol and miscellaneous error registers each have a
  valid bit and an overrun bit. The directory latch has a valid bit for uncorrectable, protection
  and correctable errors at 63, 62 and 61. Its syndrome is at 38:32, its bad-access field at 41:39
  and its entry address at 29:3. The memory latch has a syndrome at 39:32 and an address at 31:3.
  The protocol latch has an initiator at 60:50, a message type at 47:40, a directory state at 36:33
  and an address at 31:3. The miscellaneous latch has five two-bit fields in bits 9:0. These come
  from the header's structures and masks, so they are established as layouts. Access types and
  reset values are not stated.
- **Migration thresholds.** Both thresholds have a valid bit at 63 and a twenty-bit value at 19:0.
  The candidate register has valid, type and overrun bits at 63, 30 and 29. Its initiator and
  node-number masks overlap at 28:20, so the node field (28:20) and the page field (17:0, from the
  address mask; the header's comment says the address starts at bit 14) are graded inferred.
- **Performance counters.** The select register has an enable bit at 3 and a three-bit event select
  at 2:0. Each counter holds twenty bits at 19:0. These bit positions follow the order in which the
  header's structures list fields, so they are inferred.
- **DIMM initialisation.** Both registers have a four-bit select at 35:32 and a twelve-bit mode field
  at 11:0.

## One-wire control (`MD_MLAN_CTL`, microlan, NIC)

Also searched as: MicroLAN, NIC register, DS2505, DS1982, node-board identity bus, `0x2000a8`.

The register at `0x2000a8` drives one Dallas 1-Wire line, one bit slot per write. The IRIX kernel and the PROM use
the same access routine (established, IRIX source and the kernel's one-wire accessor at `0x6a4d0`):

- **Access.** Doubleword loads and stores only. The word it builds uses 34 bits (33:0); nothing above bit 33 is
  used. Software writes the control word, then **polls the same register until bit 1 is set, with no timeout**, then
  sleeps a per-operation recovery delay and returns bit 0. The loop is a plain busy-wait, so the slot may complete
  at any later time. A model that completes at once is acceptable; one that never sets bit 1 hangs the guest.
- **Bit 1 is the done flag and bit 0 is the received data** (the level the Hub sampled at the sample point).
  Both are written by hardware. The control word software writes always has bits 1:0 clear, so no software relies on
  writing them. That a write starts a new slot and clears done is inferred: without it the poll after the second
  slot would end at once on the first slot's done flag. Whether a guest store to bits 1:0 sticks is not tested by any
  software, so it is unknown.
- **Fields written** (established): bits 33:27 and 26:20 are the two seven-bit phase values, both set to
  `(hub clock in MHz / 2) - 1`, which makes one tick of the pulse and sample fields one microsecond; bits 19:10 are
  the pulse length in those ticks and bits 9:2 the sample time. The power-on value of the phase fields is `0x31` in
  each (a 100 MHz hub clock).
- **Slot recipes the software uses** (pulse, sample, recovery delay in microseconds): reset and presence
  detect 520, 65, 500 (data bit reads 0 when a part answers); write 1: 6, 110, 0; write 0: 80, 30, 0; read bit:
  6, 13, 100.
- **What it reads.** Search ROM (command `0xf0`), serial numbers of every part, then for family `0x0b` (DS2505) and
  `0x09` (DS1982) the two 32-byte manufacturing pages A and B through the memory-read command `0xf0`, with
  CRC-16 on each page; the DS2505's redirection map is read with the status command `0xaa` at address `0x0100`:
  eight groups of eight bytes each followed by two CRC bytes, so status addresses `0x100` to `0x13f` and **nothing
  above `0x13f`** (established, IRIX source; the PROM's own copy of the routine is the same). Memory pages are read
  at page number times 32 after following the redirection map.
- **Who uses the data.** The PROM and kernel format it into a text record (part, name, serial, revision, group,
  capability, variety, and the 48-bit laser id of the part); the PROM's node-board read fails the node's NIC if the
  text names neither the IP27 nor the IP31 board. See the PROM pages for what it compares afterwards.

Open: the electrical behaviour on the wire. For a pull-up line an idle bus reads high, so a slot with no part
sampling reads 1; that is inferred from the 1-Wire convention, not from a held document.

## Boot flash access

Also searched as: flash controller, flash PROM command register, strided flash writes, Am29F080.

The Hub has **no separate flash controller register block**. The boot flash is memory-mapped through the Hub, and the
only Hub registers that touch it are the timing fields in `MD_MEMORY_CONFIG` (write timing at 48:44, cycle timing at
53:49) and the flash-ready bit 4 of `MD_SLOTID_USTAT`. Everything else is plain loads and stores to the flash window
(software expectation, IRIX source of the flash programmer, which handles Am29F080 and Am29LV800 parts):

- **Reads** may only be word or doubleword loads; the Hub turns them into four- and eight-byte flash reads. Bytes
  are contiguous, so byte *n* of the chip is at window offset *n* and software extracts it from the word.
- **Command and data writes** may only be doubleword stores, **the chip offset is multiplied by 8**, and only the
  low byte of the stored doubleword reaches the chip. This is the eight-to-one strided mapping the boot flash page
  shows for the later Bedrock.
- Programming completion is detected by reading the byte back and comparing it with the programmed value, or by the
  chip's time-out bit (`0x20`) with one re-read. The flash-ready bit is not used by that code.
- A single-node (SN00) board wires the chip with its address lines 4 to 15 and its data lines in reverse
  order; the programmer reverses both when its "swizzle" flag is set.

## Slot identity (`MD_SLOTID_USTAT`, `0x220048`): what it holds for each node of a module

Also searched as: node slot id, slot bits, hub slot, third node of an Origin 2000, parking a node's processor.

Software reads only the low byte; the slot field is not the node number (that is `NI_STATUS_REV_ID`, see [node numbers](../../platforms/ip27/node-ids-and-assignment.md)) and does not name the module. Software expectation, IRIX source (`hub_slotbits_to_slot`, `get_my_slotid`, `get_node_slotid`):

| Bits 2:0 | Slot reported | Where |
|---|---|---|
| 7 | node slot 1 | node board slots of an Origin 2000 or Onyx2 module (four slots) |
| 6 | node slot 2 | same |
| 5 | node slot 3 | same |
| 4 | node slot 4 | same |
| 3 | deskside-class node slot 1 | Origin 2000 deskside (Kego) module |
| 2 | deskside-class node slot 2 | same |
| 0, 1 | invalid | not decoded |

So a node's field counts down from 7 for slot 1, and nodes 2, 3 and so on of a rack are told apart by module number from the
system controller, not by this register: every module's slot 1 reads 7. On the Origin 200 (single-node board) the slot is bit 7 alone:
slot = 2 - bit 7, so bit 7 clear is slot 2 and set is slot 1; bits 7:4 are also a power-supply code on a PIMM, and the 12-processor
four-I/O configuration uses a second table (slots 6 down to 1 for values 2 to 7). Bits 7 to 3 are not the slot: they are the core clock test, core clock, network sync, flash-ready
and I2C interrupt bits (see the register reference). The register is read-only to software. The PROM's park and wake-up paths do not read this register ([node numbering](../../platforms/ip27/prom-node-numbering.md)), so no parking rule keyed to it exists in held software: a model can leave a third node's processor parked by the same mechanism as the second's. Unknown: whether any hardware beyond slot decoding reads it.

## Behaviour notes

Ratings: software expectations from IRIX source, shipped binaries and public Linux and OpenBSD code unless stated.

- **Console choice depends on the junk-bus UART's presence test.** The firmware's console-selection routine treats this port as
  the highest-priority console and moves on only when its presence test fails, so a model that lets the test pass by
  accident (returning the last value written, or a general fallback over the range) silently redirects the console.
  Software expectation.
- **Indicator registers.** The one-register-per-processor indicator writes carry the firmware's progress and failure codes (one
  byte codes: progress `0x00` to `0x60` in boot order, failures `0x81` to `0xb5`) as a single 64-bit store with no
  read-modify-write; the firmware's character-wait routine reuses the register to flash a pattern against the base `0x80`.
  OpenBSD and Linux write the same address for unrelated purposes (initialising on-board devices, enabling an ethernet
  transceiver), so a value seen there is not necessarily a fault. Software expectation; the register is write-only.
- **Flash ready.** Software that polls the flash-ready bit of `MD_SLOTID_USTAT` before a flash access waits forever if it
  reads clear (inferred); the IRIX flash programmer does not use the bit (see [Boot flash access](#boot-flash-access)).
- **Interrupts and errors.** Memory and directory single-bit errors, the error latches and the interrupt levels they use are
  in the [Hub error handling](../hub/README.md#md-error-latches); the memory-controller sizing and refresh sequence is
  [memory-sizing-and-init.md](memory-sizing-and-init.md).
- **Banks.** A node has memory banks sized by `MD_MEMORY_CONFIG` fields; the PROM probes each bank and trusts the register
  only after probing (see [memory-sizing-and-init.md](memory-sizing-and-init.md#the-bank-size-probe-mdir_config)). What an
  access beyond a bank's populated size does once sizes are final is open (below).

## Byte order, DMA, revisions, errata and wiring

- Byte order: registers are 64 bits. The boot flash is read with word or doubleword loads (bytes contiguous) and written with
  doubleword stores whose chip offset is multiplied by 8 and only the low byte reaches the chip; an Origin 200 board wires
  the chip's address and data lines reversed and the programmer reverses them back ([Boot flash access](#boot-flash-access)).
- DMA: the unit is the memory target of DMA and block transfers and has no descriptor engine; the engines are in
  [bte.md](../hub/bte.md).
- Revisions and errata: none specific to this unit; see the Hub's [revision differences](../hub/README.md#revision-differences)
  and [errata](../hub/README.md#errata-and-driver-workarounds). Unknown whether any exist beyond those; would be settled
  by a Hub revision guide.
- Board wiring: slot, flash and I2C bits are in [Slot identity](#slot-identity-md_slotid_ustat-0x220048-what-it-holds-for-each-node-of-a-module)
  and the one-wire bus in [One-wire control](#one-wire-control-md_mlan_ctl-microlan-nic).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers-extra.md](registers-extra.md#registers) and [the Hub register reference](../hub/registers.md) |
| reset values | Unknown: the header states none and the census reads most registers without a reset; the IRIX register description's values are in [the Hub register reference](../hub/registers.md); settled by a Hub specification or a read of each register before firmware writes it ([What stays open](#what-stays-open)) |
| bring-up sequence | [memory-sizing-and-init.md](memory-sizing-and-init.md) |
| interrupts | [Behaviour notes](#behaviour-notes) |
| DMA and descriptor formats | [Byte order, DMA, revisions, errata and wiring](#byte-order-dma-revisions-errata-and-wiring) |
| byte order | [Boot flash access](#boot-flash-access) |
| error behaviour | [Hub error handling: MD error latches](../hub/README.md#md-error-latches) |
| timing and ordering | [memory-sizing-and-init.md](memory-sizing-and-init.md#what-is-and-is-not-hardware-assisted) and [config-write-timing.md](../hub/config-write-timing.md) |
| revision differences | [Byte order, DMA, revisions, errata and wiring](#byte-order-dma-revisions-errata-and-wiring) |
| software expectations | [Behaviour notes](#behaviour-notes) |
| pixel formats and arithmetic | Not applicable: the unit holds memory, directory and flash state, not pixel data |
| algorithms | [memory-sizing-and-init.md](memory-sizing-and-init.md#the-bank-size-probe-mdir_config) for the bank size probe |
| errata and driver workarounds | [Byte order, DMA, revisions, errata and wiring](#byte-order-dma-revisions-errata-and-wiring) |
| board wiring | [Slot identity](#slot-identity-md_slotid_ustat-0x220048-what-it-holds-for-each-node-of-a-module) |

Checklist: complete

## What stays open

- The access type and reset value of every register in this unit. The census reads most of them and
  the header states neither.
- The reset value of the one-wire done bit, whether a guest store to bits 1:0 sticks (see
  [One-wire control](#one-wire-control-md_mlan_ctl-microlan-nic)) and the physical meaning of the one-wire phase, pulse and
  sample fields. The part class on the bus is settled below.
- The meaning of bit 30 of the memory configuration, what the DIMM 0 select does beyond the PROM's
  bank-pair exchange, and the timing fields beyond their names.
- What the chip does for a normal memory access beyond a bank's populated size or inside an empty bank window
  once the PROM has set the final bank sizes (the PROM's own probe of absent banks is settled in
  [memory-sizing-and-init.md](memory-sizing-and-init.md); the probe as the PROM 6.156 binary performs it is in
  [platforms/ip27/prom-memory-sizing.md](../../platforms/ip27/prom-memory-sizing.md)).
- The meaning of the candidate initiator and node fields, which overlap in the header.
- Whether the header's default constants match a hardware reset. They describe what software writes.

## The part on the Hub's one-wire line (MD_MLAN_CTL, `0x2000a8`)

Also searched as: Hub NIC, number-in-a-can, microlan, node-board identity part, DS2505, family code `0x0b`, "Laser:" serial.

The Hub's line carries a Dallas manufacturing-data memory of **family code `0x0b`, the DS2505** (16 Kb add-only memory), not a MAC-address part and not a
DS2502 (`0x09`). Established from the public IRIX 6.5.7m source: the PROM's Hub NIC read (`hub_nic_get`) runs the generic search-ROM walk on this register, then
reads the part's manufacturing record, and its verbose output is "Found family 0x0b Mfg. Board data". The shared reader (`nic_mfg_next`) accepts exactly
families `0x0b` (DS2505) and `0x09` (the DS1982 module-identity part), reads the redirection map with command `0xaa`
(eight bytes plus CRC-16 per read, 64 map entries, an entry of `0xff` meaning "this page is not redirected"), then pages 0 and 1 with command `0xf0` (32 bytes plus
CRC-16 each; page address `page * 32` as two bytes), and builds a text record "Part:...;Name:...;Serial:...;Revision:...;Group:...;Capability:...;Variety:...;Laser:`<48-bit
serial in hex>`;". Page A byte 0 must be `0x01` or the record is reported as "page A data not available". The Hub reader keeps the 48-bit serial after "Laser:" as the node's
NIC value, and requires the record to name "IP27" or "IP31" (else the NIC is ~0). The 48-bit serial is the unique laser-written part serial; the family byte
and the CRC-8 of the ROM are outside it (`devices/ds2502` has the ROM format).

Which physical DS2505 variant a given node board carries, and its page contents, are not in any held vendor board document: a Library search for the part and "number
in a can" found no vendor board-level document naming it. Unknown; would be settled by a read of a node board's ROM or a captured PROM log of its NIC string.

## Left out

The following were checked against the source material and not imported. They rest on sources the
reference rules do not allow here: vendor kernel and PROM source text, a published manual whose copy
was not available to check at this step, and behaviour that is not evidence from hardware. At the
time of that import no firmware disassembly was held; the IP27 PROM 6.156 now is, and the items
below that it bears on say what has since been read.

- The bank population of the Origin 200 board, its DIMM pairs and the mandatory bank 0.
- The premium-directory probe at boot and the firmware's writes to the memory configuration: now written from the
  IRIX source in [memory-sizing-and-init.md](memory-sizing-and-init.md); the PROM's bank-pair exchange, its stores
  that set bits 28 and 29, and its flash-timing store are in
  [platforms/decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md); the PROM 6.156's
  size probe is in [platforms/ip27/prom-memory-sizing.md](../../platforms/ip27/prom-memory-sizing.md).
- The read-miss, write and invalidation sequences of the directory protocol.
- The boot flash address decode and its uncached and cached views. The access rules are under "Boot flash access".
- The PIMM record behind the one-wire bus. The parts on the bus are DS2505 and DS1982 style identity memories (family
  codes `0x0b` and `0x09`, IRIX source), read as described above.
- The junk-bus UART behaviour.
- The error-clear and read-to-clear semantics of the error aliases beyond what the census shows.
