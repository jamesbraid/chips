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

## From the public header

The field layouts, bank-size codes and default constants come from the public Linux SN0 Hub
memory and directory header (Linux v7.2-rc7). The header
gives names, masks and shifts. It gives no access types and no reset values. The header's composite default for the memory configuration is graded
inferred; its other default constants are graded established as header values, which software writes rather than reset reads. Resets in `registers-extra.toml` come from the IRIX register table (established, not a hardware read; see
[Firmware evidence](#firmware-evidence-for-the-memory-and-directory-unit-established-unless-stated)); the hardware
reset of every register is unknown.

- **Memory configuration.** Eight three-bit bank size codes at bits 23:0, a four-bit reply
  guarantee at 27:24, the directory format bit at 28 and the ignore-ECC bit at 29. Bit 30 has a
  name and no stated meaning. The I/O protection enable is bit 31. The header also gives a DIMM 0
  select at 33:32 and four five-bit timing fields: the write and cycle timings of the boot flash at
  48:44 and 53:49, and a second pair the header calls UCTLR at 38:34 and 43:39. Their meanings are
  inferred from the names, except the DIMM select: the IP27 PROM sets it to 2 while it exchanges the size codes of
  bank pairs (0,1), (2,3), (4,5) and (6,7), and the IRIX kernel XORs it with address bits 31:29 to name a failing
  module (both established; that the select permutes which DIMM serves a bank window is inferred). IRIX source treats
  the field as 0 or 2 only and, when it is non-zero, swaps each bank pair of the register's size codes to recover the
  physical module order; the PROM uses the swap to make bank 1 the base of memory when bank 0 is absent or disabled
  (established). See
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
- **DIMM initialisation sweep.** The IP27 PROM writes each of the two registers sixteen times, with the select running 0
  to 15 and the mode field a constant `0x029` (established, PROM disassembly, as the datasheet recorded it). The
  fields are write-only.

## One-wire control (`MD_MLAN_CTL`, microlan, NIC)

Also searched as: MicroLAN, NIC register, DS2505, DS1982, node-board identity bus, `0x2000a8`.

The register at `0x2000a8` drives one Dallas 1-Wire line, one bit slot per write. The IRIX kernel and the PROM use
the same access routine (established: IRIX source, which defines the routine in full, and the kernel's one-wire accessor at `0x6a4d0`):

- **Access.** Doubleword loads and stores only. The word it builds uses 34 bits (33:0); nothing above bit 33 is
  used. Software writes the control word, then **polls the same register until bit 1 is set, with no timeout**, then
  sleeps a per-operation recovery delay and returns bit 0. The loop is a plain busy-wait, so the slot may complete
  at any later time. A model that completes at once is acceptable; one that never sets bit 1 hangs the guest.
- **Bit 1 is the done flag and bit 0 is the received data** (the level the Hub sampled at the sample point).
  Both are written by hardware. The control word software writes always has bits 1:0 clear, so no software relies on
  writing them. That a write starts a new slot and clears done is inferred: without it the poll after the second
  slot would end at once on the first slot's done flag. Whether a guest store to bits 1:0 sticks is not tested by any
  software, so it is unknown.
- **Fields written** (established, IRIX source): bits 33:27 and 26:20 are the two seven-bit phase values, both set to
  `(hub clock in MHz / 2) - 1`, which makes one tick of the pulse and sample fields one microsecond; bits 19:10 are
  the pulse length in those ticks and bits 9:2 the sample time. The IRIX register table resets the phase fields to `0x31` in
  each (established, a 100 MHz hub clock; the completion-bit conflict is under
  [One-wire records](#one-wire-records-seen-on-real-machines-and-what-is-unsettled)).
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
sampling reads 1; that is inferred from the 1-Wire convention, not from a held document. The physical meaning of the pulse, sample and
phase fields, and the real part's timing, would be settled by the Hub specification or the IP29 schematic with a bus measurement (neither is held).

## Boot flash access

Also searched as: flash controller, flash PROM command register, strided flash writes, Am29F080.

The Hub has **no separate flash controller register block**. The boot flash is memory-mapped through the Hub, and the
only Hub registers that touch it are the timing fields in `MD_MEMORY_CONFIG` (write timing at 48:44, cycle timing at
53:49) and the flash-ready bit 4 of `MD_SLOTID_USTAT`. Everything else is plain loads and stores to the flash window
(established, IRIX source of the flash programmer, which handles Am29F080 and Am29LV800 parts):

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

Software reads only the low byte; the slot field is not the node number (that is `NI_STATUS_REV_ID`, see [node numbers](../../platforms/ip27/node-ids-and-assignment.md)) and does not name the module. The decode depends on the board's machine type word (SN0 or SN00, `mach_type` in the flash configuration block, see [node configuration](../../platforms/ip27/node-configuration.md)). Established, IRIX source (`hub_slotbits_to_slot`, `get_my_slotid`, `get_node_slotid`).

SN0 boards (Origin 2000, Onyx2) decode bits 2:0:

| Bits 2:0 | Slot reported | Where |
|---|---|---|
| 7 | node slot 1 | node board slots of an Origin 2000 or Onyx2 module (four slots) |
| 6 | node slot 2 | same |
| 5 | node slot 3 | same |
| 4 | node slot 4 | same |
| 3 | deskside-class node slot 1 | Origin 2000 deskside (Kego) module |
| 2 | deskside-class node slot 2 | same |
| 0, 1 | invalid | not decoded |

The 12-processor four-I/O configuration (`config_type` bit 0) uses a second table for the same bits: values 7 down to 2 are slots 1 to 6, and 0 and 1 are invalid.

SN00 boards (Origin 200, single-node) decode bit 7 alone and ignore bits 2:0:

| Bit 7 | Slot reported |
|---|---|
| set | node slot 1 |
| clear | node slot 2 |

That is slot = 2 - bit 7. The header also reads bits 7:4 on a PIMM as a power-supply code; the same bits carry other signals below, so the two decodes overlay.

So an SN0 node's field counts down from 7 for slot 1, and nodes 2, 3 and so on of a rack are told apart by module number from the
system controller, not by this register: every module's slot 1 reads 7. Bits 7 to 3 are not the slot on SN0: they are the core clock test, core clock, network sync, flash-ready
and I2C interrupt bits (see the register reference). The register is read-only to software. The PROM's park and wake-up paths do not read this register ([node numbering](../../software/firmware/ip27/prom-node-numbering.md)), so no parking rule keyed to it exists in held software: a model can leave a third node's processor parked by the same mechanism as the second's. Unknown: whether any hardware beyond slot decoding reads it.

## Behaviour notes

Ratings: software expectations from IRIX source, shipped binaries and public Linux and OpenBSD code unless stated.

- **Console choice depends on the junk-bus UART's presence test.** The firmware's console-selection routine treats this port as
  the highest-priority console and moves on only when its presence test fails, so a model that lets the test pass by
  accident (returning the last value written, or a general fallback over the range) silently redirects the console.
  Established.
- **Indicator registers.** The one-register-per-processor indicator writes carry the firmware's progress and failure codes (one
  byte codes: progress `0x00` to `0x60` in boot order, failures `0x81` to `0xb5`) as a single 64-bit store with no
  read-modify-write; the firmware's character-wait routine reuses the register to flash a pattern against the base `0x80`.
  OpenBSD and Linux write the same address for unrelated purposes (initialising on-board devices, enabling an ethernet
  transceiver), so a value seen there is not necessarily a fault. Established; the register is write-only.
  On an SN00 board (Origin 200) the same writes go to the first and fifth registers of the second block instead, `0x220080`
  for the first processor and `0x2200a0` for the second, a spacing of `0x20` per processor against `8` on SN0 (established, IRIX source: the kernel and PROM indicator routines test the board type and pick the address).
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

## Firmware evidence for the memory and directory unit (established unless stated)

Everything here is read from IRIX 6.5.7 firmware source and the PROM 6.156 image, so it says what software
expects, not what silicon does. Nobody has read these registers on a machine.

**Reset value of the memory configuration.** The IRIX register table (the Hub description table, read by the library's
hwreg reader, which ORs each declared field reset into zero) gives `0x001e_7fbc_3fff_ffff` for the whole register:
every bank code 7, reply guarantee `0xf`, directory-format and ignore-ECC bits both 1, bits 31:30 clear, DIMM select
0, flash write timing 7, flash cycle timing 15, second timing pair 15 (bits 38:34) and 31 (bits 43:39); 54 bits are
defined and the rest read zero. The composite default constant in the IRIX memory header evaluates to the same value
but is the same lineage. The header calls its own constant a value software writes, so the table value is established, not an observed
reset, and the register's reset is graded inferred in [registers-extra.md](registers-extra.md) (the other registers' table resets are graded established in the
retools sense, because the table states them).

**Operational values differ from reset.** The PROM read-modify-writes the register in two places. It reloads both
flash timings from the flash configuration block (cycle 15, equal to reset; write 4, reset 7) (these are the Origin 200 pair, and the IRIX kernel's own flash-timing store uses them for SN00 boards; the distribution image `firmware/ip27prom.img` (SHA-256 `0dbd5d5f7027e380383ce81523e1f614d58343ca82e07ec48bb4740b287eba0e`, PROM 6.156), whose payload SHA-256 is `c2c69bf33c375b43ec7ac511fab41ddf595be1b6838ae717e58a9a1273437fdd`, carries 8 at payload offset `0x8c` and 1 at `0x9c`, the Origin 2000 pair the kernel stores for non-SN00 boards; read from the file, see [the node configuration page](../../platforms/ip27/node-configuration.md)) and writes the second
timing pair's write-speed field to a fixed value. It clears the ignore-ECC bit and sets it again only when the
configuration block disables ECC, so after firmware with ECC on the bit is clear, the opposite of reset. The IRIX 6.5.7 sizing code (`mdir_config`) sets every bank code to 7 and forces bit 28 while probing; its two small-bank checks also set bit 29 and then restore the register. The final write keeps the earlier bit 29 and takes bit 28 from the probe result (established, IRIX source).

**Directory format on an Origin 200.** Bit 28 resets set (premium). The PROM manual says the Origin 200 does not
support premium directory memory, and the PROM writes a test pattern into a directory location, reads back which
format survives and sets or clears bit 28 to match; later it reads the bit back to interpret directory errors. On an
Origin 200 the bit is therefore clear after firmware (inferred). Standard directory memory shares the main memory
DIMMs, so there is no separate directory population.

**Origin 200 memory population (established, Origin 200 Owner's Guide 007-3708-002 ch. 1; PROM manual).** Eight
sockets in four banks of two modules. Modules go in matched pairs, one pair per bank; bank 0 (the outermost pair)
must be populated; banks 1 to 3 are optional and may differ in size; bank 3 is the innermost. The board has no banks
4 to 7 although the chip has eight descriptors. Established (firmware report, not a descriptor read): a 1 GB Origin 200
printed four banks of 256, 512, 128 and 128 MB in index order (PROM `hinv -v` capture posted 2012-06-17 and a
`hinv -vm` capture posted 2012-11-27); a held 225 MHz Origin 200 reports 2048 MB as four 512 MB banks. Origin 2000 and
Onyx2 captures (IP31 node boards by part number or clock, see the table below) show 512 MB banks on the same Hub (eight 512 MB banks per node on Onyx2 captures; 128 and 256 MB
banks on a 2013 Origin 2000 PROM capture). These captures were not re-opened.

**Node memory (established, Theory of Operations 007-3439-002 printed pp. 35-36).** An IP27 node wires eight banks,
each a matched pair of DIMMs. 16-Mb parts give 64 or 128 MB banks (up to 1 GB a node); 64-Mb parts give 512 MB banks
(up to 4 GB a node). Directory memory shares the DIMMs, or, above 32 processors, sits in a separate directory DIMM per
bank. Sizes mix freely if each bank is a matched pair.

**256 MB banks are gated by clock, not board type (established, PROM 6.156 disassembly).** The PROM does
not refuse 256 MB banks by board type. It disables a 256 MB bank only when the node's processor clock is 180 or 195
MHz: the clock is read in hertz from the flash configuration block (offset 0x10, through the remote boot window),
divided by 1e6 and compared. The warning is printed at three sites: the early per-node test (`0x1fc5a2fc` to
`0x1fc5a3f0`), the later all-memory test (`0x1fc4ccbc` to `0x1fc4cd30`) and a third bank check (`0x1fc4692c` to
`0x1fc46a28`). The PROM needs working memory in bank 0 or 1 (bank 1 may be promoted) and ends with "No useable RAM
installed" only if neither survives. A held 270 MHz Origin 200 reports 256 MB banks 0 and 1 enabled on both nodes
(established, PROM `hinv -v` capture 2012-06-17); a forum report says 256 MB banks needed 250 MHz or faster nodes
(secondhand). This contradicts the statements elsewhere that the IP27 PROM always refuses 256 MB banks; the page
[platforms/ip27/klconfig-memory-banks.md](../../platforms/ip27/klconfig-memory-banks.md) and the "refusal path not
traced" note in [platforms/decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md)
are superseded by the disassembly ranges above for the clock-gated case.

**Code 6 comes from firmware.** The sizing routine probes downward from the largest code, applies a 256 MB check that
decrements the result, and writes that code. The library routine that builds the klconfig memory-bank record later
reads the register back and copies it, so a real descriptor holds code 6 because firmware wrote it and a 256 MB bank
is not represented as two 128 MB banks. The header does not annotate code 6 as valid. Unknown: whether silicon honours
a code its table does not mark valid; would be settled by reading the register on a machine after firmware has written
a 256 MB bank. Unit trap: the register holds a 3-bit code (4 MB << code), the klconfig graph holds megabytes, so a
count written into the field truncates (128 becomes 0, meaning empty) and a code read as a count is wrong (code 5 reads
as 5 MB).

**512 MB bank 0 and the reset vector (inferred).** Bank 0 spans node offsets 0 to `0x1fff_ffff`, so a 512 MB bank 0
covers `0x1fc0_0000`, where the reset vector reaches the boot flash. The reset fetch is an uncached reference
(compatibility segment attribute 3). Machines with a 512 MB bank 0 pass the PROM memory test, so on hardware an uncached
reference at that offset reaches flash and a cached one reaches RAM (Owner's Guide p. 48; mainline Linux defines
`IP27PROM_BASE_MAPPED` as `UNCAC_BASE | 0x1fc00000`, unused). No register selects it. Unknown: what device DMA, a BTE or
another node's uncached reference reaches there; would be settled by writing a pattern through a cached address at node
offset `0x1fc0_0000` on a real 512 MB-bank-0 machine, reading it back cached, then reading the same offset uncached.

**Boot flash geometry.** The part is an Am29F080 of 1 MB in sixteen 64 KB sectors on the junk bus (command set: `0xaa`
and `0x55` unlock, `0x90` autoselect, `0x80` then `0x10` chip erase, `0x80` then `0x30` sector erase, `0xa0` program;
the IRIX flash-PROM programming code for the SN0 Hub). The base I/O board's separate I/O PROM is reached by half-word cycles with the offset
strided by 2. The programmer retries the probe with the address and data lines permuted. Whether that permutation is a
defective early board revision only, as the Origin 200 datasheet asserts, is not backed by any capture and stays
unknown: the page says elsewhere that an SN00 board wires address lines 4 to 15 and the data lines in reverse, and
[boot-flash.md](../../software/firmware/ip27/boot-flash.md) says which boards need it is not stated. Would be settled by a
programmer trace or a flash read on a board of each revision.

**Refresh, protection and other register resets (established, the IRIX Hub description table).** Refresh control
(`0x200020`) is read-write in the table, reset `0x400` (threshold 11:0, counter 23:12 zero, enable bit 63 clear), so
refresh is off with the threshold programmed; the register file records it read-write.
I/O access protection (`0x200000`) and hub-special access protection (`0x200010`) reset to all ones (permissive). The
protection override (`0x200008`) has no reset (a password is written). Fetch-and-op cache status address field resets to 3
and output-queue sizes to reply `0x32`, request `0x12`. The one-wire register's two clock-phase fields reset `0x31` each.
Indicator registers (`0x220050`, `0x220058`) are write-only, 8-bit, reset 0; the DIMM-init registers (`0x200090`,
`0x200098`) are write-only (DIMM select 35:32, mode 11:0). Performance counter 0 (`0x210010`) is a 20-bit read-write field
in the table (the register file records it read-write) and PROM 6.156 also uses it as retained lock storage: at `0xc00000001fc54710` to `0xc00000001fc54730` it
compares the real-time counter with a deadline (an unsigned `deadline < current count` test, so equality permits one more
lock test and the next sample normally exceeds the deadline; only an interval that straddles the 52-bit real-time counter
wrap turns that ordering into a wrap-length wait; established, PROM 6.156 disassembly) and loops while counter 0
bit 15 is set (IRIX 6.5.7 Hub support source
selects counter 0 as the lock word; that source builds PROM 6.49, so identical control flow is not established). The IRIX
table also has a companion directory table of twelve registers whose fields all reset to zero: six premium-format directory entry halves (A, B and C, each high and low), four standard-format halves (A and C, each high and low) and the premium and standard protection words. They describe the directory entry layout in memory (the contents of directory storage), not registers in the Hub's address space, so no reset applies to hardware (established, IRIX source).

**One-wire completion bit.** The register is at least 34 bits wide (upper phase field 33:27), so a model that truncates to
32 bits turns phase value 44 into 12. The public header's reset constant (both phase fields non-zero, completion clear)
has no consumer, and the IRIX table says done is set at reset. Starting a transaction must clear completion (inferred, as above).
Unsettled: see [Completion-bit reset](#one-wire-records-seen-on-real-machines-and-what-is-unsettled), which names the read that would settle it.

**Error latch aliases.** The PROM's basic memory diagnostic first reads all four error-clear aliases (`0x200058`,
`0x200068`, `0x200078`, `0x200088`), then checks every valid bit in the four plain registers (`0x200050`, `0x60`, `0x70`,
`0x80`), and prints "Unable to clear memory errors" and aborts if any is set, so on a machine whose memory never errs
all eight read zero. The IRIX table gives each alias the plain register's fields and does not mark it clear-on-read;
clear-on-read is inferred from the routine name.

**Slot identity variants.** On the SN00 (Origin 200) layout of `0x220048` the named single bits are master/slave sense at
bit 7, bus fault at bit 5, jumper identity at bit 2 and processor speed at bit 1, with flash-ready at both bit 4 and
bit 0 (table note: bits 0 and 4 are the same); none is a grouped field and no reset is declared. The SN0 layout instead
has reversed-sense slot, clock select and net-sync select. On Origin 2000, raw bits 2:0 are 7, 6, 5, 4 for slots 1 to 4;
raw 0 and 1 are invalid and raw 2 and 3 identify a different node class (established, IRIX libkl and Linux
`hubmd.h`). With zero-based slot `s`, the I2C bus-arbitration code is `2*s + cpu` where cpu is bit 0 of the read-only
processor-interface register at Hub-local offset `0x20` (A reads 0, B reads 1): grant signal bytes `0xe0`/`0xe1` and
`0xe8`/`0xe9` for slot 1, `0xe2`/`0xe3` and `0xea`/`0xeb` for slot 2, `0xe4`/`0xe5` and `0xec`/`0xed` for slot 3,
`0xe6`/`0xe7` and `0xee`/`0xef` for slot 4 (established). The register's status bits 3 to 7 are independent, so a
model must not hard-code `0x14` to `0x17`.

**The block at `0x220000` is a PCF8584 I2C controller on a shipped machine (established).** IRIX names the
address `KL_I2C_REG`; the PROM library's I2C code drives the Hub's PCF8584 through `0x220000` (data, 8-bit; the control register
selects own address, clock divider or interrupt vector) and `0x220008` (control/status). The UART header calls the same
eight registers "not actually a UART", a simulator debugging port compiled only into simulator PROM builds. The PROM
initialises the I2C chip within microseconds of reset, before any other bus write, including indicator writes. Status
bits once ESO (`0x40`) is set: not-pending-interrupt `0x80`, stop-detected `0x20`, bus-error `0x10`, last-received-bit
`0x08`, addressed-as-slave `0x04`, lost-arbitration `0x02`, bus-not-busy `0x01`; control bits are write-only while ESO is
clear. A controller reporting ready and bus free reads `0x81` (the register layout is the part's public datasheet; that
`0x81` is the right idle answer with no other party present is inferred). The IRIX liveness probe reads the data register
repeatedly looking for a change; the arbitration routine's outer loop exits when bus-not-busy is set and the data byte is
not a grant value; its inner loop exits only on a grant byte a real system controller writes.

**Junk UART at `0x2200c0` (established; the 64-bit register spacing is from IRIX source, the byte lane is inferred).** Block 2
(`0x2200c0` to `0x2200f8`) is an NS16550-compatible UART in standard register order, one per eight bytes. Reference clock
12 MHz and 9600 baud, so firmware writes divisor 78 (12e6/9600/16 = 78.125 truncated). Polled; the driver has no interrupt
handler. Presence test: write `0x55` to the scratch register (`0x2200f8`), write 0 to the interrupt-enable register
(`0x2200c8`), read the scratch register back masked to a byte and compare; the `0xaa` round runs only if the first
matched. Accesses are 64-bit (the PROM's UART code declares its registers 64-bit aligned for the junk bus, IRIX source) and the byte is the last of the eight in big-endian order (inferred from the big-endian layout of a byte-wide register; no held source states the lane, and runs on an emulator do not count as evidence). With no port fitted the read
returns 0 and the routine reports absent; the success path was never executed. The production 6.5-base PROM image
contains no `hubuart` or `junkuart` string and does contain `ioc3` 29 times, with `-DIOC3_UART` and no `-DSABLE` in its
embedded flags (established, string search); this is compatible with the Junk console record the page reads from the same
image because names and table data are different things.

**Progress and failure codes (established, IRIX 6.5.7 source, PROM LED code table).** Progress runs `0x00` to `0x60` in boot
order (`0x00` reset, `0x08` Hub local registers, `0x1b` junk UART probe, `0x22` POD prompt, `0x2a` boot stack, `0x3a` flash
init, `0x4a`/`0x4b` memory and directory setup, `0x4e` to `0x51` config graph, widget and entry writes, `0x57` to `0x59`
error-register save, clear and enable, `0x5c` interrupt test, `0x5e` to `0x60` reset and I2C reset); `0x55` is reserved.
Failure codes `0x81` to `0xb5` are unordered, one diagnosed condition each: `0x81` FPU, `0x87` real-time counter broken,
`0x90` Hub interrupt test, `0x91` local-register test, `0x93` node unexpectedly non-premium, `0x95` UART init, `0x98` no
local memory, `0x9a` processor disabled by an environment variable, `0xa0` Hub I/O init failed, `0xa9` no good local memory, `0xb2`
SN0 mixed with SN00. `0xaa` is a pattern the source says to avoid and `0x94` is named unused, whose source comment describes a request to re-enter the PROM monitor through an NMI. Four progress/failure pairs share one name: `0x4e`/`0xa1`,
`0x4f`/`0x9d`, `0x50`/`0x9e`, `0x51`/`0x9f`. The code `0x9a` (published in IP27 PROM Technical Reference 108-0170-001
Table 3-2, p. 3-6) is the one the PROM stores when a processor is disabled by the `DisableA` or `DisableB` environment variable (the same wording as the manual's table; IRIX source, PROM disable routine): it clears the slice's
firmware interrupt state and processor-enable register and stops (PC `0xc00000001fc57ffc` in 6.156). These are not the
klconfig diagnostic values, a different namespace (`0xa0` there is a BTE hang; see
[klconfig-diagnostic-values.md](../../platforms/ip27/klconfig-diagnostic-values.md)).

**Coherence sequences (established, Theory of Operations 007-3439-002 pp. 46-47 and 78-79, Figure 3-2).** Read miss: an
unowned line returns data and the home records the requester exclusive; a shared line returns data and adds the requester;
an exclusively owned line sends a read intervention, the owner returns data straight to the requester while a sharing
writeback reconciles the home (owner and requester end as sharers), the two messages running in parallel. Write: a
shared-hit upgrade sends an upgrade request, the home returns an acknowledgement without data and invalidates every other
sharer, whose acknowledgements go to the requester, not the home; read-exclusive on a shared line returns data and
ownership while invalidating; unowned read-exclusive returns exclusive data; an owned line sends a forwarded
read-exclusive intervention, the owner sends data to the requester and an ownership-transfer message to the home. The
manual gives no packet formats, arbitration, retry rules or ordering between fan-out and the home reply. The unit's input
FIFO takes requests from the processor, I/O and network interfaces, with separate request and reply logical queues.

**Origin 200 rear panel (established, Owner's Guide 007-3708-002 pp. 55, 86, 132, 183).** A CPU module's rear panel has two
general-purpose serial connectors and the system controller's port; nothing else takes a terminal, so a shipped Origin 200
has nowhere to attach a bring-up serial device. The guide calls the rear connector the diagnostic port, with line settings
and pinout, and a command set in which anything not escaped with Ctrl+T is relayed to a selected processor. The callout
figure was read as a rendered image.

**Absent-bank probe details (established, IRIX 6.5.7 `mdir.c`).** An entry's back-door address is the physical
address shifted right by 2, masked, plus the window base, so bank `b`'s entries sit at `[b x 128 MiB, (b+1) x 128 MiB)` in
the 1 GiB window. The probe's two writes go to different addresses; only the first is read back. For an absent bank the low
16 bits must not read back as the repeated `0x55` pattern; zero and all ones both qualify and the real value is
indeterminate (floating data lines). The sizing path has no fault guard; it widens the decoder first "to prevent address
exceptions from reaching memory holes". The two size-checking twins differ only in the second probe address (32 MB versus
64 MB past the base); a populated bank must match the narrow mask and fail the wide one. Detail of the formula is in
[prom-memory-sizing.md](../../software/firmware/ip27/prom-memory-sizing.md).

The second timing pair (the header's `UCTLR`, named `UCTRLR` in the IRIX register table) is probably the cycle and write timing of the junk-bus microcontroller block at `0x220000`, as the first pair times the boot flash on the same bus (inferred from the name and from the block being named uController/UART in the same table; no source says it). The PROM stores 10 (`0xa`) in the write field, bits 38:34, in the same read-modify-write that sets the flash timings (established: IRIX PROM source at two sites; PROM 6.156 at `0x1fc59024` to `0x1fc5905c`, where the pool mask at `0x1fcddd90` clears bits 53:44, 38:34 and 29 and `5 << 35` is ored in; only that site was located in the image). Reset is 15 for that field and 31 for the cycle field, which the PROM never writes, and no IRIX kernel path writes either. Which accesses it times is unknown; a Hub specification or bus timing measurement would settle it. Unknown: whether the two errata SGI's firmware guards (a
migration workaround and an error-status workaround, both naming this unit) change the unit's behaviour; the names are
known, the behaviour was not read. Would be settled by the unit's specification or a hardware measurement.

## One-wire records seen on real machines, and what is unsettled

**Completion-bit reset (conflict, unsettled).** Three positions exist and none is a measurement: the IRIX 6.5.7 source's Hub
register description table says the completion bit resets set (its done field reads 1 and each phase field `0x31`, giving `0x18b100002`; established for the register, inferred for silicon); the public header's reset-defaults
constant sets only both phase fields to `0x31` and leaves completion clear, with no mainline consumer; the Bridge specification's
equivalent bit resets clear. The Bridge one-wire master's low 20 bits match this register field for field (received level 0,
completion 1, sample offset 9:2, pulse 19:10), and the Hub register is that design plus the two phase fields (inferred); the vendor
PROM library abstracts the access so one identity implementation drives both. Would be settled by reading the register on a freshly
reset Hub. Linux defines the register in both trees with no C user. OpenBSD's kernel configuration declares one-wire on the I/O
controller only for this platform (the Octane configuration declares it on both the system ASIC and the I/O controller); one boot log
in the cache reports a family code the pinned OpenBSD driver does not match (unknown; would be settled by that log's full text and the
driver's table).

**Serial parse (established).** The firmware searches the manufacturing string for the first module-name substring and the
first serial-field label, copies bytes up to the next delimiter and encodes them into a serial-number structure (order-sensitive
substring logic). The parse sits behind a machine-variant test and is skipped on the real Origin 200 variant.

**Origin 200 records (established, third-party captures).** A real Origin 200 `hinv -vm` prints the node record `PIMM_2XT5_1MB`, barcode
DWK722, part 013-1896-001, revision D at `/hw/module/1/slot/MotherBoard/node`, and the IP29 board barcode DWT421, part 030-1025-002,
revision J at `.../xtalk/8` (Ebbes dissertation appendix B.2.1, printed p. 93). Other records: `PIMM_1XT5_2MB` part 013-2285-002
revision A, barcode DRA421 (Schmidt `hinv -mvv`, comp.sys.sgi.hardware, 17 Jan 2003); single-processor 180 MHz 1 MB `PIMM_1XT5_1MB`
part 013-1895-001 revision C (comp.sys.sgi.marketplace, 25 May 1998); a dealer list (26 Jan 2004) names 013-1895-001 as the 180 MHz
module and 013-1896-001 as the 2x180 MHz; 225 MHz 2 MB two-processor `PIMM_225_2M_2P` part 013-2382-002 revision B (Higher Intellect
Origin 200 page; captures of 2008-03-06, 2012-11-27 and 2016-09-09). Revision letters vary per unit (a later capture reads F). No
record is known for the 180 MHz 2 MB two-processor or the 270 MHz R12000 4 MB module; 013-1896-001 appears on both modules in one capture.

**Group, capability and variety.** These print `ff`, `ffffffff` and `ff` on every real record seen: PIMM, IP29, IP31, base I/O, MIO, KONA,
Octane and the power supplies (captures by Schmidt, Onyx2, 18 Oct 2003; Pigot, 3 Jun 2003; Eberini, Octane, 1 Feb 2003; an Origin 2400
`hinv -mvv`, 8 Nov 2007) (established). IRIX 6.5.30's formatter prints group from page B byte 10, capability from bytes 11 to 14 and variety
from byte 15 (record bytes 42 to 47) as hex, so those bytes are `0xff` on real parts (established). Whether record bytes 30 and 31
and 62 and 63 are the complemented CRC-16 as in the Bridge record is inferred from IRIX reading both through one routine; not observed.

**Origin 2000 records (established / inferred).** An Onyx2 deskside `hinv -mvvv` (IRIXNet forum, 21 Jun 2024) prints part 030-0733-003, name
IP27, serial DAM254, revision G, group ff, capability ffffffff, variety ff, two 195 MHz R10000 4 MB. The SGI PROM manual names the IP27
node card 030-0733; the parts catalogue HMM-408-B p. 27 lists 013-1346-002 and 013-1347-002 for one and two processors at 180 MHz 1 MB;
the one-wire record is expected to carry 030-0733-003 (inferred; no 180 MHz IP27 record is seen). On IP27 the family-`0x0b` Hub record is
the node board's own, with no separate PIMM record (unlike IP31, which lists IP31 and IP31PIMM). The Origin 2000 and Onyx2 list one module-id
record per module at `slot/n1`; midplane records are `4P1GS_MPLN` 013-1839-001 revision C, `8P12_MPLN` 013-1547-003 revision E and
030-0762-006 revision H (Origin 2400 rack capture); the captures disagree on the part family, and which bus carries the record and which
midplane part fits which module are unsettled. IRIX 6.5.7 PROM source shows the node-local Hub bus may enumerate both a family-`0x0b`
node or PIMM manufacturing part and a family-`0x09` module-identity part; the PROM Technical Reference says an identity chip exists on each
board type including the node card, holding a 48-bit laser-burned identifier, with pages carrying board type, revision, barcode serial and
board-specific data (established; the manual covers two machines and the passage names the larger one). An empty bus is open-drain
with a pull-up, idle high, so every sampled bit reads 1 and completion still signals; the firmware has a nothing-present path (inferred
from 1-Wire convention).

Unknown: which package or reference designator holds the DS2505-compatible responder on the Origin 200 (PIMM or IP29 board) and the
connector contact and copper route to the Hub; public photographs do not settle it and no Hub specification is held (specifications are held
for Bridge, Crossbow and XBridge). Would be settled by an IP29 or PIMM schematic, assembly drawing, bill of materials, package close-ups or a
continuity measurement. Also unknown: the pulse width and sample offset a real part needs, and what the two phase fields shape; the same documents or a bus measurement would settle them.

## Further facts from the memory and directory datasheet

Established from IRIX 6.5.7 firmware source and the public Linux header unless stated.

- **Three one-wire masters on a base Origin 200.** This Hub's `MD_MLAN_CTL`, the Bridge's one-wire master and the I/O controller's MicroLAN are all present, and the GIGAchannel variant keeps all three. The Crossbow's NIC register exists but its MicroLAN controller is nonfunctional. The buses have different responders: the I/O controller's supplies the Ethernet address, the Bridge's the IP29 board identity, and this Hub's a DS2505-compatible record describing the PIMM (population, part number, revision, barcode serial). A reading from one bus does not identify another bus's responder. Which package holds this responder is unknown (see below).
- **Bit 30 of the memory configuration.** The public header names it `MMC_ARB_MLSS`, an arbitration bit, and the IRIX register table lists it as a read-write field `ARB_MLSS` resetting clear. The public IRIX 6.5.7 source never sets or tests it: the only mentions are the definition and that table entry (established as a search of that tree). The PROM 6.156 image holds no 64-bit constant with only bit 30 set or only bit 30 clear (checked in the payload, so no mask for it is loaded from the constant pool; shifts built in code were not searched). Its meaning is unknown, and no shipped software of ours depends on it; a Hub specification, or a hardware test that sets it and measures memory arbitration, would settle it.
- **Block layout at `0x220000`.** Two eight-register blocks sit at `0x220000` to `0x220038` and `0x220080` to `0x2200f8`, each named "uController/UART" in the IRIX register table. On SN00 the first and fifth registers of the second block, `0x220080` and `0x2200a0`, are also the per-processor indicators (see Indicator registers above); the other SN0 indicator registers at `0x220050` and `0x220058` are not used there. The public Linux header names sixteen offsets of the second range `MD_UREG1_0` to `MD_UREG1_15` at an eight-byte stride; the junk-bus serial port takes the upper eight, and the stride belongs to the junk bus rather than to the 16550 (an NS16550's registers are a byte wide). The port takes no interrupt (nothing drives or reads one; the driver has no handler).
- **Console-selection order.** The firmware's selection routine takes an ordered list of candidates from its caller and stops at the first whose presence test answers. Three different lists are passed at three call sites. The bring-up serial port heads all of them. After it the lists disagree: one tries the I/O controller's UART before the module system controller, another reverses the two, and the earliest names no I/O controller because it runs before I/O is up; a network fallback is last wherever it appears. The PROM reference documentation gives the I/O-controller-first order as normal. SGI's published Origin2000 and Onyx2 hardware quick-reference booklet documents an operator command `junk` ("Use the junk bus UART"), and a public reproduction of the POD progress-code table names code `0x1b` "Probe for Junk UART". The production PROM image has no `hubuart` or `junkuart` string and `ioc3` 29 times, and its embedded build flags carry `-DIOC3_UART` and no `-DSABLE` (checked as an exact flag; a case-insensitive substring match for `sable` gives 43 hits, all `disable` and kin).
- **I/O PROM.** The base I/O board's separate PROM is reached by half-word cycles with the offset strided by two and the upper byte unused. It is a different device and path from the Hub boot flash; the strided-by-eight mapping must not be applied to it.
- **Per-node memory on later boards.** Held inventories with 512 MB banks are IP31 node boards on this same Hub, not IP27 boards, so they show what the Hub decodes and nothing about a 512 MB bank on an IP27 board (established, third-party captures):

| Capture | Board and product | Banks per node |
|---|---|---|
| Onyx2 deskside, posted 2024-07-21 | IP31 (030-1523), 350 MHz R12000 | eight 512 MB (4096 MB) on one node, six on the other |
| Onyx2 rack, posted 2007-12-03 | IP31 (030-1523, 030-1255); module 1 nodes 500 MHz R14000, modules 2 and 3 400 MHz R12000 | eight 512 MB on most nodes |
| Origin 2400 rack, posted 2016-11-20 | IP31 (030-1255, 030-1523), 250 and 300 MHz | 128, 256 and 512 MB banks; 256 MB bank 0 on several nodes; up to 4096 MB a node |
| Origin 2200 `hinv -vm`, posted 2015-04-17 | IP31 (030-1255), 250 MHz R10000 | eight 128 MB (1024 MB) |
| Onyx2 PROM `hinv -v`, posted 2010-04-19 | IP31 by clock (PROM label "IP27 Node Board"), 300 MHz R12000 | four 512 MB, bank 0 included |
| Origin 2000 PROM `hinv -v`, posted 2013-06-22 | IP31 by clock (same label), 250 MHz R10000 | 128 MB and 256 MB banks |
| Onyx2, posted 2012-10-15 | not named, 400 MHz, "4 CPUs on 2 nodes" | 8192 MB total, so 4096 MB a node (inferred) |

  A real Origin 2000 with 256 MB on node n1 reports two 128 MB banks. The IP27 node manual 007-3439-002 pp. 35-36 gives 64, 128 and 512 MB banks and at most 4 GB a node; that maximum, and bank 0 being 512 MB, rest on that manual alone (established, vendor document).
- **Bank-size trap.** A bank's size is a three-bit code (4 MB shifted left by the code) in this register and a plain megabyte count in the configuration graph. Writing a code where a count belongs shrinks the bank (128 reads as 5 MB for code 5); writing a count where a code belongs truncates (128 MB becomes 0, which declares the bank absent).
- **Back-door probe classification.** The directory-entry probe writes a `0x55` byte pattern to the first entry and zero to the second, eight bytes on, reads back only the first, and saves and restores both entries. Low 48 bits matching the pattern means premium-width directory storage, otherwise low 16 bits matching means standard width, otherwise the bank is absent. The two writes go to different addresses and only the first is compared; the zero write disturbs the data lines. The sizing path has no fault guard and widens the decoder first. Two sizing twins fire from different size codes (the 32 MB check from the 64 MB capacity, the 256 MB check from 512 MB). Before probing, the firmware writes every bank to its maximum size with the premium directory format and afterwards overwrites the register with the probed result, to widen the decode so the probe cannot reach an address hole.
- **One-wire register width.** The upper phase field starts at bit 27 and is seven bits wide, so the written value occupies bits 33 to 27 and the register is at least 34 bits wide. Truncating the access to 32 bits turns phase value 44 into 12. The control word software writes always has bits 1:0 clear.
- **Slot register layout per variant.** The SN0 layout of `0x220048` gives a reversed-sense slot, a clock select and a network-synchronisation select; the SN00 layout (Origin 200) has none of them. No reset is declared for either. Bits 3 to 7 sample external signals (controller interrupt, boot-flash ready, clock and network synchronisation inputs). The SN00 bit names in the register table are `SC_MSTSLV` (7), `PCIBAD3` (5), `XJMP_ID` (2), `P_HIGH` (1) and `FPROM_RDY` at both bits 4 and 0, whose note reads "Bits 0 and 4 are same".
- **Indicator registers.** Both (`0x220050`, `0x220058`) are write-only eight-bit fields resetting to zero; the SN00 pair is at `0x220080` and `0x2200a0`. The firmware's indicator routine writes the register of the calling processor's slice with a single 64-bit store, no read-modify-write. The firmware's character-wait routine reuses the register to flash a device-identifying pattern XORed against `0x80`. OpenBSD writes it twice under a comment about initialising on-board devices, and mainline Linux writes the same value to enable an Ethernet transceiver on a second module, so a value there is not necessarily a progress code.

### Progress and failure code tables

Established, IRIX 6.5.7 source, PROM LED code table, meanings in our own words. Progress codes run `0x00` to `0x60` in boot order; failure codes run `0x81` to `0xb5` and are unordered. `0x55` and `0xaa` are marked in the source as patterns to avoid; `0x94` is named unused and carries a comment describing a request to re-enter the PROM monitor through an NMI.

Progress:

| Value | Stage | Value | Stage |
|---|---|---|---|
| `0x00` | processor reset | `0x31` | handling a non-maskable interrupt |
| `0x01` | initializing the CPU | `0x32` | slave invalidating instruction and data caches |
| `0x02` | testing the floating-point unit | `0x33` | slave invalidating the secondary cache |
| `0x03` | TLB test | `0x34` | writing the configuration entry |
| `0x04` | testing the instruction cache | `0x35` | initializing the real-time clock |
| `0x05` | testing the data cache | `0x36` | real-time clock initialization complete |
| `0x06` | testing the secondary cache | `0x37` | taking a hardware lock |
| `0x07` | flushing caches | `0x38` | synchronization barrier cleared |
| `0x08` | checking the Hub's local registers | `0x39` | hardware lock acquired |
| `0x09` | checking the Hub's configuration | `0x3a` | initializing the flash PROM |
| `0x0a` | invalidating the instruction cache | `0x3b` | flash PROM initialization complete |
| `0x0b` | invalidating the data cache | `0x3c` | jumping to uncached RAM code |
| `0x0c` | invalidating the secondary cache | `0x3d` | running from uncached RAM, confirmed |
| `0x0d` | early `main()` entry | `0x3e` | jumping to cached RAM code |
| `0x0e` | measuring processor speed | `0x3f` | running from cached RAM, confirmed |
| `0x0f` | processor speed measured | `0x40` | switching the stack to RAM |
| `0x10` | initializing the data cache | `0x41` | stack running from RAM, confirmed |
| `0x11` | initializing the instruction cache | `0x42` | signalling a slave processor |
| `0x12` | initializing coprocessor 0 | `0x43` | calling a slave processor's routine |
| `0x13` | flushing the TLB | `0x44` | slave's routine returned |
| `0x14` | clearing cache tags | `0x45` | waiting in the processor-launch loop |
| `0x15` | UART init failed (one path) | `0x46` | processor-launch interrupt received |
| `0x16` | initializing the Hub | `0x47` | calling the launched routine |
| `0x17` | UART init failed (another path) | `0x48` | processor launch complete |
| `0x18` | UART init failed, no clock detected | `0x49` | computing the UART base address |
| `0x19` | Hub initialization complete | `0x4a` | beginning memory/directory setup |
| `0x1a` | probing the system controller | `0x4b` | configuring the memory/directory unit |
| `0x1b` | probing the Junk UART | `0x4c` | starting I2C bus initialization |
| `0x1c` | console device probing complete | `0x4d` | I2C bus initialization complete |
| `0x1d` | initializing the UART | `0x4e` | beginning configuration-graph construction |
| `0x1e` | UART initialization complete | `0x4f` | discovering I/O widgets |
| `0x1f` | checking the Hub chip | `0x50` | writing the Hub's own configuration entry |
| `0x20` | entering POD diagnostics | `0x51` | writing a router's configuration entry |
| `0x21` | running the POD diagnostic loop | `0x52` | initializing I/O devices |
| `0x22` | at the POD command prompt | `0x53` | locating the console device |
| `0x23` | POD mode | `0x54` | console device located |
| `0x24` | arbitrating for local resources | `0x55` | reserved |
| `0x25` | initializing the system controller | `0x56` | I/O device initialization complete |
| `0x26` | arbitrating for boot-master status | `0x57` | Hub error-status registers saved |
| `0x27` | elected boot master | `0x58` | Hub error-status registers cleared |
| `0x28` | waiting at a synchronization barrier | `0x59` | Hub error-interrupt checking enabled |
| `0x29` | checking the primary data cache | `0x5a` | I/O widget discovery complete |
| `0x2a` | setting up the boot stack | `0x5b` | setting up the NMI path |
| `0x2b` | entering `main()` | `0x5c` | testing interrupts |
| `0x2c` | loading the I/O-board firmware | `0x5d` | resetting I/O devices |
| `0x2d` | checking secondary cache RAM | `0x5e` | processor has exited reset |
| `0x2e` | checking secondary cache tags | `0x5f` | about to reset the I2C bus |
| `0x2f` | entering slave-processor mode | `0x60` | I2C bus reset complete |
| `0x30` | jumping into the loaded firmware | | |

Failure:

| Value | Failure | Value | Failure |
|---|---|---|---|
| `0x81` | floating-point unit self-test | `0x9d` | I/O widget discovery |
| `0x82` | restarting after failure | `0x9e` | writing the Hub's configuration entry |
| `0x83` | instruction cache self-test | `0x9f` | writing a router's configuration entry |
| `0x84` | data cache self-test | `0xa0` | Hub I/O interface initialization |
| `0x85` | secondary cache self-test | `0xa1` | node configuration-graph construction |
| `0x86` | processor disabled by another processor | `0xa2` | router chip diagnostics |
| `0x87` | real-time counter broken | `0xa3` | fabric link diagnostics |
| `0x88` | ECC error | `0xa4` | Hub built-in self-test |
| `0x89` | unexpected extended TLB miss | `0xa5` | router built-in self-test |
| `0x8a` | unexpected user TLB miss | `0xa6` | waiting for a reset to complete |
| `0x8b` | unexpected kernel TLB miss | `0xa7` | fabric protocol failed after reset |
| `0x8c` | exception outside every handled category | `0xa8` | fabric protocol never came up after reset |
| `0x8d` | unimplemented-instruction exception | `0xa9` | no good local memory found |
| `0x8e` | cache parity or ECC fault | `0xaa` | reserved |
| `0x8f` | the operating system requested this code | `0xab` | surveying the interconnect fabric failed |
| `0x90` | Hub interrupt self-test | `0xac` | node-id calculation |
| `0x91` | Hub local-register self-test | `0xad` | computing routing paths |
| `0x92` | Hub configuration self-test | `0xae` | distributing the routing table |
| `0x93` | a node reported non-premium unexpectedly | `0xaf` | node-id distribution |
| `0x94` | unused name, comment describes re-entering the PROM monitor through an NMI | `0xb0` | boot master assigned no node id |
| `0x95` | Hub UART initialization | `0xb1` | module-id arbitration |
| `0x96` | Hub cross-processor interrupt self-test | `0xb2` | SN0 node mixed with SN00 node |
| `0x97` | execution fell out of `main()` | `0xb3` | partition-configuration error |
| `0x98` | node has no memory of its own | `0xb4` | error copying mode bits |
| `0x99` | an impossible I2C condition | `0xb5` | error calculating the backplane frequency |
| `0x9a` | processor disabled by an environment variable | | |
| `0x9b` | a data transfer into memory did not complete correctly | | |
| `0x9c` | could not set the core-debug register | | |

The four pairs `0x4e`/`0xa1`, `0x4f`/`0x9d`, `0x50`/`0x9e` and `0x51`/`0x9f` are one activity's progress and failure codes sharing a source name; every other code is unique.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers-extra.md](registers-extra.md#registers) and [the Hub register reference](../hub/registers.md) |
| reset values | IRIX table values only, not silicon. The memory configuration resets to `0x001e_7fbc_3fff_ffff` in the IRIX register table, and the table's other values are in [the Hub register reference](../hub/registers.md) (see [Firmware evidence](#firmware-evidence-for-the-memory-and-directory-unit-established-unless-stated)); no value is read from hardware, and the header states none. Unknown for silicon: settled by a Hub specification or a read of each register before firmware writes it ([What stays open](#what-stays-open)) |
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

- The hardware reset value of every register in this unit. The header states none; the values here are the IRIX table's. Access
  comes from the census and the table where it states it, and is assumed (inferred) for the rest. A Hub specification, or a read of each
  register on a node before firmware writes it, would settle both.
- The reset value of the one-wire done bit, whether a guest store to bits 1:0 sticks (see
  [One-wire control](#one-wire-control-md_mlan_ctl-microlan-nic)) and the physical meaning of the one-wire phase, pulse and
  sample fields. The part class on the bus is settled below.
- The meaning of bit 30 of the memory configuration (no shipped software sets or tests it; a Hub specification would settle it),
  what the DIMM 0 select does to which physical module serves a window beyond the bank-pair exchange software performs (settled by the
  probe in [the decode page](../../platforms/decode-mapped-uncached-and-region.md#3-the-hub-memory-configuration-word-md_memory_config-offset-0x200018)
  with the select changed), and which accesses the second timing pair times (a Hub specification or bus timing measurement).
- What the chip does for a normal memory access beyond a bank's populated size or inside an empty bank window
  once the PROM has set the final bank sizes (the PROM's own probe of absent banks is settled in
  [memory-sizing-and-init.md](memory-sizing-and-init.md); the probe as the PROM 6.156 binary performs it is in
  [software/firmware/ip27/prom-memory-sizing.md](../../software/firmware/ip27/prom-memory-sizing.md)). Would be settled by a load and store past a
  small bank's populated size, and into an empty bank's window, on a machine after firmware sizing.
- The meaning of the candidate initiator and node fields, which overlap in the header.
- Whether the header's default constants match a hardware reset. They describe what software writes.

## The part on the Hub's one-wire line (MD_MLAN_CTL, `0x2000a8`)

Also searched as: Hub NIC, number-in-a-can, microlan, node-board identity part, DS2505, family code `0x0b`, "Laser:" serial.

On a base Origin 200 (IP29 board) three ASICs each carry a one-wire master: this Hub's, the [Bridge](../bridge/README.md)'s and the [IOC3](../ioc3/README.md)'s MicroLAN engine (inferred, from the board's component list and each part's own register page). They serve different responders: IOC3 supplies the Ethernet address, Bridge the board identity, and the Hub reaches the DS2505-compatible memory that records the PIMM's population, part number, revision and barcode serial (the roles are software expectations from the PROM and IRIX readers described below). Crossbow's NIC register exists, but its MicroLAN controller is nonfunctional (established, Crossbow ASIC specification p. 93; see [the Crossbow page](../xbow/README.md)).

The Hub's line carries a Dallas manufacturing-data memory of **family code `0x0b`, the DS2505** (16 Kb add-only memory), not a MAC-address part and not a
DS2502 (`0x09`). Established, read in full from the public IRIX 6.5.7m source: the PROM's Hub NIC read (`hub_nic_get`) runs the generic search-ROM walk on this register, then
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

The following were not imported from the reviewed datasheet at its first import: they rest on vendor kernel and PROM
source text that was not allowed then, a published manual whose copy was not available to check, or behaviour that is
not evidence from hardware. The public IRIX source tree is an allowed basis now (read, written in our own words, rated
established), and the IP27 PROM 6.156 disassembly is held; the items below say where each has since been written
up, and the rest stay unwritten.

- The bank population of the Origin 200 board, its DIMM pairs and the mandatory bank 0: now written under "Firmware evidence" (Origin 200 memory population).
- The premium-directory probe at boot and the firmware's writes to the memory configuration: now written from the
  IRIX source in [memory-sizing-and-init.md](memory-sizing-and-init.md); the PROM's bank-pair exchange, its stores
  that set bits 28 and 29, and its flash-timing store are in
  [platforms/decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md); the PROM 6.156's
  size probe is in [software/firmware/ip27/prom-memory-sizing.md](../../software/firmware/ip27/prom-memory-sizing.md).
- The read-miss, write and invalidation sequences of the directory protocol: now written under "Firmware evidence" (Coherence sequences).
- The boot flash address decode and its uncached and cached views. The access rules are under "Boot flash access".
- The PIMM record behind the one-wire bus. The parts on the bus are DS2505 and DS1982 style identity memories (family
  codes `0x0b` and `0x09`, IRIX source), read as described above.
- The junk-bus UART behaviour: now written from the IRIX source under "Firmware evidence" (Junk UART at `0x2200c0`).
- The error-clear and read-to-clear semantics of the error aliases. Clear-on-read is inferred from the routine name (see the error latch aliases above); reading an alias while a latch is set on a machine with a real error would settle it.

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 6 gaps fixed, 8 hardware-only, 9 model approximations listed below.

- QEMU `hw/misc/sgi-hub.c` at `d21ddde88792` resets `MD_MLAN_CTL` with the done bit clear; the IRIX table says set. Partial: whether the done bit resets set on silicon, which a read of a freshly reset Hub settles.
- The model drops stores to `MD_MLAN_CTL` bits 1:0. Partial: whether a guest store to bits 1:0 sticks.
- The model completes a one-wire slot one virtual microsecond after its write; the page leaves slot time unknown and accepts completion at any later time.
- The model resets `MD_MEMORY_CONFIG` to the Linux default and stores writes, but no write resizes memory or changes access past a bank's size. Partial: the silicon reset, and what an access past a bank's populated size does.
- The model's memory and directory error latches read zero and never latch. Partial: whether an absent-bank back-door read sets an error latch.
- The model's performance counters store 20 bits, never count, ignore `MD_PERF_SEL` and reset to 0. Partial: the silicon reset of counters 0 to 5.
- The model does not store `MD_IO_PROTECT`, `MD_HSPEC_PROTECT`, the protection override, `MD_REFRESH_CONTROL`, `MD_MOQ_SIZE` or the page-migration registers; they read zero and log. The page gives resets of all ones, `0x400` and `0x3212`.
- The model's IP27 back doors (`hw/mips/sgi/sn0.c`) keep only the low two bytes of each eight-byte entry of a fitted bank, so the bank probe finds standard directory memory, never premium; an absent bank drops writes and reads a fixed `0xa5` pattern, where real data lines float.
- The model's `MD_SLOTID_USTAT` reads bits 0 and 2 set on an Origin 200, bit 7 set on the master module, and bits 1, 3, 5 and 6 clear. Partial: the values of bits 1, 3, 5 and 6, which the page does not give.
