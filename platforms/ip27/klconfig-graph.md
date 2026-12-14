# IP27 configuration graph (KLCONFIG): header, console descriptor, board and component records, and what each guest reads

The 48 KB configuration graph that the Origin 200 (IP27 software platform) firmware leaves at node offset `0x4000`: its header, the inline console descriptor, the board and component record layouts, and what OpenBSD, Linux and IRIX read from each. Related: [firmware hand-off structures](firmware-handoff-structures.md) for the directory that points at it, [KLCONFIG memory banks](klconfig-memory-banks.md), [KLCONFIG diagnostic values](klconfig-diagnostic-values.md), [node numbering](node-ids-and-assignment.md), and for the IP35 and IP27 board lists the [SN2 KLCONFIG page](../sn2/klconfig.md).

Ratings follow the six prose ratings (established, observed, software expectation, inferred, approximation, unknown). Consumer behavior comes from OpenBSD (the sgi branch at commit `2df91d80c1`, the 7.9 `GENERIC-IP27` kernel), mainline Linux and the IRIX 6.5.7 and 6.5.30 kernels, and is a software expectation: it shows what each guest reads, not what hardware does.

## Layout

A 48 KB region at offset `0x4000`: a header, then a singly-linked list of board records, each pointing at component records. All links inside it are 32-bit offsets from the start of the node's memory, never pointers, so the graph is position-independent within the node.

The offset, the signature and the version are **observed** on a real Origin 200: its firmware announces the graph's address and its own signature and version on the console before any guest runs. The address it prints is node-local `0x4000` reached through uncached memory space (attribute 3), not through a compatibility segment. The board and component type numbers below are corroborated by the same console session.

**Header**, 112 bytes at `0x4000`:

| Offset | Width | Field |
|---|---|---|
| `0x00` | 8 | signature, `0xbeedbabe` |
| `0x08` | 4 | structure version; real firmware writes **0** and no consumer checks it |
| `0x0c` | 4 | offset of the allocation-arena headers |
| `0x10` | 4 | **offset of the console descriptor**, which must be `0x18` |
| `0x14` | 4 | **offset of the first board record** |
| `0x18` | 48 | console descriptor, inline |
| `0x48` | 36 | three allocation-arena headers, twelve bytes each |
| `0x6c` | 2 | two confidence bytes |
| `0x6e` | 2 | tail padding to the eight-byte boundary |

The console offset is redundant with the inline descriptor and must agree with it: a guest reaches the descriptor by adding that offset to the header's own address, so a value other than `0x18` points the console at the middle of the header.

**Console descriptor**, 48 bytes, inline at `0x18`:

| Offset | Width | Field | Consumers |
|---|---|---|---|
| `0x00` | 8 | serial-port register base address | OpenBSD splits it into a bus and an offset. IRIX does not reference it. |
| `0x08` | 8 | serial-port configuration base address | IRIX's machine-level reset passes it as the first argument of the I/O controller reset, with the memory base second. The two loads are four instructions apart in the same function; the memory-base load sits in the call's delay slot, so it must come last because it overwrites the register it indexes (software expectation: `unix.IP27` 6.5.30 disassembly; argument order matches IRIX 6.5.7 source for that call). OpenBSD and Linux do not read it. |
| `0x10` | 8 | memory base address | Linux's early console dereferences it as the chip base and adds the serial-register offset itself. IRIX references it five times across four subsystems (controller reset, non-volatile-memory base, clock driver base, and two sites that extract the widget number from bits 31 to 24). |
| `0x18` | 2 | baud rate | OpenBSD takes its console rate straight from it. |
| `0x1a` | 2 | flags | No consumer in OpenBSD, Linux or IRIX. |
| `0x1c` | 4 | console type | OpenBSD compares it against the I/O controller's PCI identifier. |
| `0x20` | 2 | node identifier | Read by OpenBSD with the other three below. |
| `0x22` | 1 | crossbar widget number | IRIX does not read it; OpenBSD reads it in its glass-console path. |
| `0x23` | 1 | **PCI device number of the console**, not a device count | OpenBSD and IRIX, as below. |
| `0x28` | 8 | base-I/O board identity number | No consumer in any of the three trees. |

Per-field reference counts for IRIX are from a count over the whole IRIX kernel source, so they describe what that kernel's authors wrote, not what the fields mean on silicon. A zero count for IRIX does not make a field irrelevant: OpenBSD's console depends entirely on the serial-port register base.

**The byte at `0x23` is a PCI device number**, not a count of devices behind the bridge. IRIX assigns it to a variable named for the console's PCI slot. OpenBSD assigns it to a local called `device` and says in a comment that the PCI location is computed from it. Two independent implementations treating it the same way is strong evidence for what the field means (software expectation). What firmware writes there is unknown: no capture of this field from a real Origin 200 is held, and the controller's observed PCI placement is device 2. The value is unexercised: IRIX stores it in a static whose accessor has no callers and OpenBSD reads it only on a path that needs a glass console.

**IRIX takes the console's widget number from the memory base, not from byte `0x22`.** The vendor kernel's master-bridge base setup loads the memory base at `0x10`, shifts it right 24 and masks to a byte; no instruction in that routine reads offset `0x22`. IRIX 6.5.7 source takes the widget identifier out of the memory base through a macro. So a memory base with wrong widget bits sends IRIX to the wrong widget while the widget byte still reads correctly. A widget number that looks stored but is derived also turns up in the crossbar component's hub-link widget number.

**Console type, node identifier, widget number and PCI device number** are read by OpenBSD inside one routine that works out where the console device physically sits, and that routine's only caller returns early when there is no glass console. They are unexercised on a machine without graphics. OpenBSD compares the console type against the I/O controller's PCI identifier; a zero does not match, but the test is an `or` whose second arm asks whether the machine belongs to the later (Origin 300) family, so on this family the correct branch is taken whatever the type holds. The zero is wrong and harmless here, and stops being harmless on the later family.

### The three base addresses

All three derive from one I/O-controller placement. Each starts with the crosstalk-I/O space base and widget 8. The serial-port and memory pointers add PCI device 2's memory window at `0x60_0000`. The configuration pointer adds device 2's Type 0 configuration aperture instead: the Bridge's Type 0 aperture begins at widget offset `0x02_0000` with `0x1000` bytes per device, so device 2's is `0x02_2000`, giving `0x9200_0000_0802_2000`. That configuration value is derived from public Bridge geometry (inferred) and has not been captured from real firmware.

**Serial-port base**, composed from named parts (observed in full as `0x9200_0000_0862_0178`, below):

| Part | Value |
|---|---|
| Crosstalk I/O space, uncached attribute 1 | `0x9200_0000_0000_0000` |
| Widget 8's small window | `0x0800_0000` |
| The Bridge's window for its third device (device 2) | `0x0060_0000` |
| Serial port A inside the controller (serial block at `0x20000`, port A at `0x178`) | `0x0002_0178` |
| **Total for an Origin 200** | **`0x9200_0000_0862_0178`** |

The Bridge places device 0 at `0x20_0000` and device 1 at `0x40_0000`, both 2 MB, then devices 2 to 7 in 1 MB windows from `0x60_0000`. A real Origin 200's firmware console descriptor, captured by an instrumented kernel, prints `console 0x9200000008620178 baud 9600`, which is this field with every term accounted for (observed). A separate Linux capture from another machine, `ttyS0 at IOC3 0x8620178`, arrives at the same number but records where Linux mapped the port, not what firmware wrote.

**Why the full address matters.** A value of widget-plus-`0x20178` without the device window lands inside the Bridge's PCI Type 0 configuration space at the first device's function 0. It decodes and answers and is not a serial port, so a byte store to it takes a bus error far from anything that mentions the console. The value `0x178` alone also passes OpenBSD's controller-generation check, because that check looks only at the low twelve bits, and is not a register. SGI's controller header and mainline Linux's driver compute `0x20178` by structure arithmetic (the serial block's position plus the port's position within it), on a route where `0x178` is not expressible. A guest given `0x178` therefore identifies the console correctly and then drives an address that answers nothing; the first symptom is a bus error on a byte store of `0x03` to offset +3, the line-control register, which is the guest setting 8N1 (software expectation: OpenBSD sgi branch `2df91d80c1` console setup; a guest symptom, not firmware behaviour).

**How OpenBSD splits it.** The guest, not the firmware, cuts the address; where it cuts is a property of the guest release. OpenBSD 7.9 clears the low twenty bits to get the bus and keeps them as the register offset, then compares the low twelve bits of that offset against `0x380`: below means the generation this machine has, at or above means the later one, which makes the guest read a configuration register at an address that does not exist here. A 2008 capture shows an older kernel cutting the same firmware address twenty-four bits along instead.

| Cut | Bus base | Offset | Generation bits |
|---|---|---|---|
| twenty bits (OpenBSD 7.9) | `0x9200_0000_0860_0000` | `0x2_0178` | `0x178`, below the threshold |
| twenty-four bits (2008 kernel) | `0x9200_0000_0800_0000` | `0x62_0178` | `0x178`, below the threshold |

Both sum back to the captured address and both select this machine's controller generation. The descriptor holds one address, not a bus base and an offset: the instrumented kernel's printed "bus base" and "I/O address" are what two masks produced. Only the firmware value is a fact about the machine. The offset `0x20178` that falls out of the twenty-bit cut of the captured address agrees with the value derived independently from the controller's register map in two vendors' headers.

**Memory base.** Linux dereferences the field as-is, with no null check, signature check or timeout, so a wrong value gives a bus error or an endless wait for a transmitter-empty bit, either way a silent boot. It must be an address the processor can issue, not a bare physical one: an unmapped reference takes its uncached attribute from address bits 58 and 57, and attribute 1 routes a reference to a crosstalk widget, so the field carries the crosstalk space base `0x9200_0000_0000_0000` over the node offset and widget shift. A bare physical address carries attribute 0, which is hub-special space, and reaches the wrong place with no fault. Real firmware's own console descriptor holds `0x9200_0000_0862_0178`, which shows the attribute belongs there (observed). The two base fields therefore need different content for their two readers: Linux wants the attribute in the memory base, OpenBSD splits the serial-port base and wants what makes that split come out right.

OpenBSD reaches a banner using the baud rate at `0x18`, so it is the one descriptor field a booting guest has read and used.

## Board record

192 bytes:

| Offset | Width | Field |
|---|---|---|
| `0x00` | 4 | offset of the next board, or zero to end the list |
| `0x04` | 1 | record kind: 1 = local board, 2 = remote board |
| `0x05` | 1 | **board type**: the high nibble is the class, the low nibble the type within it |
| `0x06` | 1 | record version |
| `0x07` | 1 | board revision |
| `0x08` | 1 | board firmware version |
| `0x09` | 1 | flags |
| `0x0a` | 1 | slot number |
| `0x0c` | 2 | debug switches |
| `0x0e` | 2 | module number |
| `0x10` | 1 | partition number |
| `0x12` | 2 | diagnostic result |
| `0x14` | 2 | diagnostic parameter |
| `0x16` | 1 | inventory history |
| `0x17` | 1 | **number of components** |
| `0x18` | 8 | board identity number |
| `0x20` | 2 | node identifier |
| `0x24` | 96 | **twenty-four component offsets**, 4 bytes each |
| `0x84` | 4 | offset of the board's error record |
| `0x88` | 8 | parent board |
| `0x90` | 4 | graph link |
| `0x94` | 1 | confidence |
| `0x96` | 2 | owning node |
| `0x98` | 1 | extra-identity flags |
| `0x99` | 32 | board name |
| `0xb9` | 7 | tail padding to the eight-byte boundary |

**Graph link at `0x90`.** IRIX initialises it to all ones, the graph's own "no vertex" marker, as it walks the board list (measured from a store instruction in the vendor kernel's early graph setup, which fixes the offset and width). Whether anything reads the field before IRIX overwrites it is unknown; reading the board list before that store would settle it. Real firmware's value for it is not recorded.

**Board classes:** `0x10` node, `0x20` input/output, `0x30` router, `0x40` midplane, `0x50` graphics. The types on an Origin 200 are `0x11` for a processor-node board, `0x41` for the midplane and `0x21` for a base-I/O board. The class sits in the high nibble because mainline Linux's board-list walker has two matchers over exactly that split: one compares the whole type, the other only the class nibble (software expectation, from Linux's klconfig readers). Both follow the next-board links.

**Booted observation.** Mainline Linux booted on the Origin 200 model, walked the board and component lists and printed "Discovered 1 cpus on 1 nodes", the R10000's topology, "Running on node 0" and "Machine is in M mode". That shows the board-list walk working on a model, not on hardware.

**Record version.** IRIX 6.5.7's board-naming routine treats a board whose record version is below two as unnamed, substituting a generic label, and the fallback fires from each of the three call sites in that routine rather than a special case (source reading); the 6.5.30 kernels' path builder behaves differently, see the section on what the IRIX 6.5.30 kernels read. SGI's firmware writes two on an ordinary board and three on the node board, for a reason its own source comment gives: a later register addition to the per-node error structure the node board's record carries. OpenBSD never reads the field. A board below version two gets no real name, and device paths beneath it do not carry the real board name, which stops a stored root-device path resolving (software expectation). The routine finds a board by its module and slot fields to name it. The two readings are not reconciled: the 6.5.7 source says a generic label is substituted, the 6.5.30 path builder leaves the name part undefined. Unknown: whether another 6.5.30 routine substitutes a generic label; reading that routine would settle it.

**Flags at `0x09`.** Linux's router-distance walk skips any board whose flags carry a duplicate-board marker, so zero is the right value for a board that is not a duplicate. IRIX tests bit `0x20` as the global master base-I/O board mark.

**Traversal.** A consumer dereferences the record first and checks afterwards, so the list is terminated only by a zero next-board offset. IRIX 6.5.30 walks end on a zero next-board or a zero component count and none tests the record kind. An earlier survey of the guests stated that a board whose record-kind byte lacks the local-board bit is skipped, components and all, without recording which guest does so; no IRIX board walk read tests the byte (one IP35-only PE-brick helper aside). Which guest skips such a board is unknown; a read of the OpenBSD and Linux walkers would settle it. IRIX forms component and next-board addresses from the node number in bits 32 to 39 (IP27) or 33 to 39 (IP35) of the address of the record holding the link, not from the board's own node identifier at `0x20`. That field is read separately: a processor is mapped to its node only when it equals the node derived from the board's hub. The earlier survey also said components are addressed from the board's own node identifier, which would then have to be in range because it indexes a 128-entry table with no bounds check; it did not record which guest does this, and the 128-entry claim was not found in the IRIX routines read.

## Component record

56 bytes, and the first field of every typed component:

| Offset | Width | Field |
|---|---|---|
| `0x00` | 1 | **component type** |
| `0x01` | 1 | record version |
| `0x02` | 1 | **flags**: bit 0 enabled, bit 1 failed |
| `0x03` | 1 | revision |
| `0x04` | 2 | diagnostic result |
| `0x06` | 2 | diagnostic parameter |
| `0x08` | 1 | inventory history |
| `0x10` | 8 | component identity number |
| `0x18` | 1 | physical identifier |
| `0x1c` | 4 | virtual identifier |
| `0x20` | 1 | crossbar widget number |
| `0x22` | 2 | node identifier |
| `0x28` | 8 | **back-pointer to the matching firmware component** |
| `0x30` | 4 | offset of the component's error record |
| `0x34` | 4 | padding |

A component whose enabled bit is clear or whose failed bit is set is skipped by the guests that test the flags; IRIX 6.5.30 is a qualified exception (see below). Component types: 1 processor, 2 hub, 3 memory bank, 4 crossbar, 5 I/O bridge, 6 I/O controller, 10 graphics, 11 disk controller, 19 controller serial port, 26 module serial number.

Bytes `0x24` and `0x25` are unused on this machine and zero. The reference kernel calls them padding, while OpenBSD names the same two bytes as a bitfield holding an Origin 3000 controller port number, PCI bus number, multifunction flag and PCI function number; nothing on an Origin 200 reads them.

**Back-pointer at `0x28`.** OpenBSD casts the field for every component it visits, dereferences it for graphics components to find a graphics console, and prints its contents in a debug build, so it must be a valid address or zero. Zero is right wherever there is no graphics component.

## Typed components

Every offset below follows the IRIX 6.5.7 kernel's declarations, checked field for field against the IRIX 6.5.30 and OpenBSD 7.9 copies of the same structures, and sizes were computed with a compiler on natural alignment of a 64-bit big-endian target (the alignment around the eight-byte identity number and back-pointer is where hand derivation goes wrong). Established for those headers.

**Processor**, 72 bytes:

| Offset | Width | Field |
|---|---|---|
| `0x00` | 56 | common record |
| `0x38` | 2 | **processor identification**, 16 bits |
| `0x3a` | 2 | floating-point implementation register value |
| `0x3c` | 2 | clock in megahertz |
| `0x3e` | 2 | secondary cache size in megabytes |
| `0x40` | 2 | secondary cache clock in megahertz |
| `0x42` | 6 | tail padding |

**The identification field is sixteen bits, not thirty-two, and this is the single
easiest way to corrupt this structure.** It holds the low half of the processor
identification register: the implementation number in the upper byte and revision in the
lower byte. Read as a 32-bit value it would run into the floating-point field
next door.

OpenBSD takes the boot processor's clock, cache size and identification straight from
the first processor component it meets, and counts the rest. There is no other source:
with no enabled processor component the kernel's recorded clock stays zero, which breaks
its delay loop, and its translation-buffer size stays zero, which leaves the buffer
unusable — and it dies silently just after the last line it managed to print.

The field at `0x3a` is the floating-point implementation and revision register value.
Later machines reuse the slot: IRIX 6.5.30 renames it to carry mode bits
for `hinv` to report, and OpenBSD marks that reading as Origin 3000 behaviour. Neither
changes the field layout on the earlier machines described here. The processor and
floating-point fields are separate identities and must be populated independently.

**Hub**, 96 bytes:

| Offset | Width | Field |
|---|---|---|
| `0x00` | 56 | common record |
| `0x38` | 4 | flags |
| `0x3c` | 2 | port descriptor: node identifier |
| `0x3e` | 1 | port descriptor: flag byte |
| `0x40` | 4 | port descriptor: offset |
| `0x44` | 4 | padding |
| `0x48` | 8 | containing box's identity number |
| `0x50` | 4 | offset of a manufacturing identity string |
| `0x54` | 4 | padding |
| `0x58` | 8 | hub clock in hertz |

The port descriptor is the same eight-byte shape used throughout the graph: a two-byte
node identifier, a one-byte flag, one byte of padding, and a four-byte offset that
natural alignment places at `0x40`. On Origin 3000 this record grows a trailing vector
of inter-hub distances, so the 96-byte size is specific to the Origin 200 family.

**An unconnected port descriptor's node identifier has a required value, and it is not
zero.** IRIX treats any value other than the invalid marker — all ones — as a real link:
it forms a board address from the node identifier and the offset unconditionally and
dereferences it, and on a mismatch it panics outright rather than warning. Zero is a live
node identifier on this machine, not a safe default, so a zeroed port descriptor is read
as a link to node zero at offset zero, which is the hardware directory, and the lookup that
follows fails to recognise it as a board. **This is not only a consumer preference: real
firmware writes the invalid marker into every Hub component's port descriptor
explicitly**, so an unconnected port reading zero is a divergence from what the reference
firmware does, not only a value a stricter guest happens to require. The same convention
applies to a router's port descriptors, which use the identical eight-byte shape. **An unconnected port descriptor's node identifier is all ones**, which is
every port on a single-node Origin 200, since the Hub sits at a fixed widget with no crossbar
component.

**Memory bank**, 80 bytes:

| Offset | Width | Field |
|---|---|---|
| `0x00` | 56 | common record |
| `0x38` | 2 | total memory in megabytes, signed |
| `0x3a` | 2 | bank-to-address mapping selector |
| `0x3c` | 16 | **eight bank sizes** in megabytes, two bytes each |
| `0x4c` | 2 | directory-memory attribute |
| `0x4e` | 2 | tail padding |

All five fields are signed 16-bit values. The attribute at `0x4c` is two bytes and not
four: IRIX describes it as the directory flavour and OpenBSD as directory memory per
bank.

**The bank-array length is coupled to the hub's network interface, and the two guests
resolve it differently.** OpenBSD decides at run time — it reads the hub's
network-interface status register, takes the more-nodes bit as the mode, and then parses
every memory-bank component as an eight-entry record in M mode or a four-entry record in
N mode. The N-mode record is 72 bytes, not 80, so the mode does not merely change the
array: it changes where the attribute sits and how long the whole component is. Mainline
Linux does not decide at run time at all; its bank count is fixed when the kernel is
built and defaults to the eight of M mode, so a Linux guest cannot adapt to a machine
that reports otherwise.

So the eight-entry layout here is correct only while the hub reports M mode, and that is
a relation between two structures rather than a property of this one. The
Hub network interface specifies the more-nodes bit
as bit 18 of the status register, resetting to zero for M mode. If that bit ever reads
one, OpenBSD reads four bank sizes out of a record that holds eight and picks up the
fifth bank's size as the attribute, while separately computing every node-relative
address with the wrong shift. Both failures are silent, and they come from one bit.

**OpenBSD prints the answer.** It emits a line naming the
mode it decided on before it walks the memory banks, so a boot transcript that says M
mode is direct evidence that the bit and this layout agree.

**Read that check for exactly what it is, and pair it with something that measures
progress.** The line reports the decision the guest made about the mode; it does not
report that the memory-bank records were parsed, and it is printed *before* they are.
More generally, a printed line is evidence for the one decision it names and is not
evidence that the boot got further — a transcript can be **identical on both sides of a
substantial fix**. That is observed here, not hypothetical: correcting the node table's
element width moved the boot from early node enumeration all the way to interrupt setup
and the output stayed at the same three lines throughout. A printed line is a check on the decision it names alone. To show that something advanced, look for something that advances: a later line that only appears once the structure is walked, or a register the guest only writes after the step in question.

**Crossbar**, 192 bytes:

| Offset | Width | Field |
|---|---|---|
| `0x00` | 56 | common record |
| `0x38` | 128 | sixteen port descriptors, eight bytes each |
| `0xb8` | 4 | widget number of the link to the hub |
| `0xbc` | 4 | tail padding |

Each port descriptor has the same shape as the hub's. The hub-link widget number is the
field that matters: it is what the guest uses to address the hub from the I/O side once
devices come up. A real Origin 200 has no such component; the layout is recorded for larger machines.

**Module serial number**, 72 bytes:

| Offset | Width | Field |
|---|---|---|
| `0x00` | 56 | common record |
| `0x38` | 16 | serial number: ten bytes of text, or a 64-bit integer read over the same bytes |

The two readings overlap at the same offset, and the field is sixteen bytes rather than
ten because the eight-byte integer reading forces the alignment. This is the only
component a real Origin 200's midplane board carries.

On the Origin 2000 startup path, firmware creates this component before module inventory and leaves its serial bytes at their zero-initialized value. Firmware may populate the field by finding the module-identity record after the node-local Hub has concatenated its family-`0x0b` node/PIMM and family-`0x09` module records, then encoding the first serial field that follows the module name; the order matters to the parser. Otherwise firmware conditionally reads the module-owned one-wire identity through the system controller, decodes the serial and writes this field. A populated, non-memoryless first node causes an early return before that controller read. In a retained four-node run the kernel rejected the empty field twice and then reported that it found no serial. The first zero byte and two non-duplicate midplane views are control-flow inferences; that run has no KLCONFIG dump or controller-bus trace (inferred).

**The board list** of a single-node Origin 200, in list order:

1. **A processor-node board**, type `0x11`, with one processor component, one hub
   component and one memory-bank component. The firmware's own convention places the
   first processor at component index 0, the second at 1, the hub at 2 and the memory
   bank at 3; consumers scan by component type rather than by index, so a board with one
   processor is well-formed.
2. **A midplane board**, type `0x41`. On a real Origin 200 this board carries **no
   crossbar component at all** — a capture from real firmware shows it holding a single
   module-serial-number component, type 26, and nothing else. That is why the guest's
   fallback of assuming the hub sits at widget `0xa` is the normal path on this machine
   rather than a degraded one. **The machine has no crossbar at all**, so there is nothing for the graph to describe and a guest probing only widget 8
   without consulting it is the ordinary case. The board carries its serial-number component and no crossbar.

   **Real firmware writes a component count of *zero* on this board while populating
   that component, which is not a transcription error in the capture.** The captured dump
   states a count for each board and separately lists what it finds: the node board says
   four and lists four, the base-I/O board says four and lists four, and the midplane says
   **zero and lists one**. Two exact agreements make the third a fact about the firmware
   rather than about the instrumentation.

   The consequence is behavioural, because **OpenBSD walks a board's components by that
   count** — its enumeration loop runs to the count field, not to the end of the array. So
   on real hardware **the midplane's serial-number component is present and never
   visited.**

   **This has a mechanism, not only a capture, and the mechanism is why the count has to
   be zero rather than merely why real firmware happens to write it that way.** SGI's
   firmware writes the serial-number component and then decrements the board's component
   count deliberately, by one, after populating it — and its own consumer for that
   component reads it back at the index **equal to** the (decremented) count, which is
   exactly the slot the decrement excludes from an ordinary walk. So a board whose count
   reads one, rather than zero, puts the serial number one slot away from where that
   consumer looks for it: the component that is supposed to sit just past the declared
   count no longer does. **The capture's internal consistency established this fact
   first; the firmware's own source, read independently, explains it by a completely
   different route and agrees.** A count of one would make OpenBSD visit a component the real machine leaves alone, and would break
   the one consumer that depends on finding that component exactly one slot past the count.

   Origin 2000 hardware can carry a crossbar component, and Linux looks for that record on those topologies.
3. **A base-I/O board**, type `0x21`, carrying **four components in this order: the I/O
   bridge, two disk controllers, and the I/O controller** — component types 5, 11, 11 and
   6. The count says four and the list holds four, so this board is one of the two whose
   count and contents agree exactly.

   **The list is flat and it is these four.** The real board carries no serial-port or ethernet sub-components, though component type numbers for them exist.

   **The two disk-controller components are a
   third independent statement that this machine has *two* disk controllers, agreeing with
   what a guest's own PCI probe reports at devices 0 and 1, and with what the interrupt-pin
   rule requires of the bus for the two guests to compute the same pin. **Three routes that
   share nothing: firmware's own description of the board, a guest enumerating the bus, and
   a guest deriving an interrupt from which device numbers are occupied.**

   Nothing before the banner reads this board; the next thing a guest does is walk it looking for a console.



## What the IRIX 6.5.30 kernels read back from the graph

The sections above say what firmware writes. This section says what the shipped IRIX 6.5.30 IP27 and IP35 kernels do with the graph once they have it, read from the linked kernels `unix.IP27` and `unix.IP35` and checked against the 6.5.30 and 6.5.22 object files by the public reverse-engineering repository
kudzu
(pinned at `7fdf3e8e4e8f`). Addresses below are link addresses in those kernels. The routines are named by role, not by symbol. The kernel's DWARF declares the board record with no members and declares no component, header, directory or global-data-area record, so every offset here comes from the load and store instructions.

Grades follow this page: **established** means the whole routine body was read at the address given, **inferred** means a reading of what was read, **unknown** names what would settle it. IP30 has no reader of this graph: none of these routines is linked into `unix.IP30`.

The IP35 kernel reads the same directory offset (`0x2000`) as the IP27 kernel, so the directory and graph-header placement on this page hold on both machine families. Where the IP35 map puts the graph at `0x30000`, the kernel reaches it only through the directory entry, never by constant, so that difference is invisible to it.

### How a link becomes an address

| Step | IP27 | IP35 | Grade |
|---|---|---|---|
| node number taken from the record that holds the offset | address bits 32 to 39 | address bits 33 to 39 (`andi 0x7f`) | established, board-list walk by exact type at `0xc00000000001d8e4` (IP27) and `0xc000000000044370` (IP35) |
| shifted back into place | left 32 | left 33 | established, same routines |
| added to the 32-bit offset, masked to the low 40 bits (`0x00ff_ffff_ffff`) and ORed with `0x9600_0000_0000_0000` | yes | yes | established, same routines |
| offset of zero | null pointer, never the bare window base | same | established, same routines |

So a board list never leaves the node it started on: each next-board and component link is resolved against the node number of the record holding it. A board's component links resolve against **that board's** node number field, which is the reason the board-record node identifier at `0x20` has to be right on every board (the paragraph on board traversal above). Established.

### Reaching a node's first board

The kernels read three values, inline in every caller, with no validation of any of them:

1. the doubleword at node offset `0x2048` (directory entry 1, its offset field at `+8`), masked to 40 bits, is the offset of the graph header from the node base;
2. the word at `+0x14` of the header is the offset of the first board record;
3. a zero in step 2 means the node has no boards. Callers pass the resulting null to the board walk, which returns null.

Neither the directory signature nor the header signature or version is read on this path. Established, at the first-board load in the module-number lookup at `0xc00000000001e744` (IP27) and `0xc00000000004538c` (IP35; verified by disassembly for this page).

The graph-header offset is masked to 40 bits, but the global-data-area directory entry is not: the processor-numbering routine below takes the doubleword at node offset `0x20d0` (entry 3, the pointer field at `+0x10`) and uses it unchanged as an address. That is the asymmetry the directory table above states, seen from the reader. Established, at `0xc00000000001f2f8` (IP27) and `0xc00000000004648c` (IP35), both reading `0x2000 | 0x...d0` from the boot node's uncached window.

### Fields the board walks read

| Record | Offset | What the kernel does with it | Grade |
|---|---|---|---|
| board | `0x00` | next-board offset, zero ends the list | established |
| board | `0x05` | type: matched exactly by one walk, and by class (`& 0xf0`) by two others | established |
| board | `0x09` | bit `0x20` marks the global master base-I/O board | established |
| board | `0x0a` | slot, matched together with the class or the module | established |
| board | `0x0e` | module number, signed halfword | established |
| board | `0x17` | component count, unsigned byte; zero or less ends a component scan before it starts | established |
| board | `0x20` | node number the PROM recorded, signed halfword | established |
| board | `0x24` onward | component offsets, one word each | established |
| board | `0x06` | record version; the canonical device-path builder reads the board name at `0x99` only for 2 or more | established |
| component | `0x00` | component type, matched exactly | established |
| component | `0x02` | bit 0 is enabled | established |
| component | `0x18` | physical identifier; the node number the kernel uses for a hub whose enabled bit is clear | established |
| component | `0x1e` | for a processor, a signed halfword that is the processor number; it is the low half of the four-byte virtual identifier at `0x1c` of the common record above | established for the load, inferred that the virtual identifier is its source |

The board-type values the kernels pass are `0x11` (node board, in the module-number lookup and the node-attach path) and component types 1 (processor), 2 (hub) and 3 (memory bank), which agree with the tables above. Established.

**What this changes in two statements above.**

- *A disabled component is not skipped by every consumer.* The numbering routine at `0xc00000000001f524` (IP27) records the compact node for a processor's number in the processor-number-to-node table **whenever the board's node number equals the node of its hub**, whether or not the processor's enabled bit is set. The enabled bit gates only two things: setting the processor's bit in the boot mask and counting it. So a disabled processor on an enabled hub still has a number and a node; a processor behind a **disabled hub** is the one left out, because the kernel then takes the hub's physical identifier as the node and the comparison fails. Established. Whether the failed bit (bit 1) is read anywhere is not shown by these routines.
- *The record-version fallback does not substitute a generic label.* For a board whose record version at `0x06` is below 2, the device-path builder at `0xc00000000001e878` (IP27) and `0xc0000000000454e8` (IP35) copies the eight bytes `xwidget` into the **output** buffer and then formats the output over it, passing a stack buffer for the board-name argument that only the version-2-or-later path ever fills. The result for such a board is whatever that stack buffer held. The version-2 requirement stands, and its cost is larger than a generic name: the module and slot parts of the path are right and the board-name part is undefined. Established, read in full in both builds. The board-naming routine the record-version paragraph above describes may be a different one from this path-builder: whether another routine substitutes a generic label was not read.

### Boot-time node numbering

The first-pass processor-numbering routine fills three halfword tables, each initialised to -1 (`0xffff`). Addresses are in `unix.IP27` and `unix.IP35`:

| Table | IP27 address, entries | IP35 address, entries | Index |
|---|---|---|---|
| node number to compact node | `0xc0000000014d4c80`, 256 | `0xc000000001646f00`, 128 | node number |
| compact node to node number | `0xc0000000014d4e80`, 64 | `0xc000000001647000`, 128 | compact node |
| processor number to compact node | `0xc0000000014d4f00`, 128 | `0xc000000001647100`, 512 | processor number |

Established for the layout (the three tables are laid out back to back from the first address, and the IP27 clears at `+512` and `+640` and the 256-entry clear are in the routine at `0xc00000000001f2f8`).

The routine reads the global data area through directory entry 3 as above and walks its node table, signed halfwords from `+0x80`, **until the first -1 or the table limit, 64 entries on IP27 and 128 on IP35**. Compact node *i* is the *i*th entry in file order, not the *i*th smallest node number. For each node it reads the node's first board, requires a type-`0x11` board (the routine calls the assertion routine when there is none), and numbers that board's processors as above. It never reads the global data area's signature, version or master field. Established.

This is the reader's side of the global-data-area rows above: entry zero is the boot node, the list ends at the first negative entry, and the entry width is two bytes. It is also a second guest, besides OpenBSD, that reads **64** entries on IP27: the table need not be longer. Established.

The kernel also checks that processor numbers rise with compact node number and reports a violation through the assertion routine at line 185 of its source. Whether that routine halts on the shipped build was not read.

**The IP35 extension.** When the word at global-data-area `+0x184` (decimal 388) is `0x5045626b` (the ASCII `PEbk`), the IP35 routine reads up to four pairs of signed halfwords from `+0x188` (decimal 392): a node number, then the node number of the node hosting it. A first halfword of -1 ends the table. A pair whose host is -1 gets a console message and is skipped. Each other pair is appended to a kernel list of extra nodes and gets a compact number after the counted nodes, in both table directions. The node count itself is not raised. Established at `0xc00000000004648c` for the tag, the pair offsets and the end and no-host rules; the extra-node list's own entry layout was read by the repository and not re-read for this page. The sheet Origin 3000 NASID numbering describes the second table without its layout; this is the layout. These extra nodes appear as a graph source only through the next rule.

For a node found in that list, the IP35 board lookups do not read the node's own directory. They first read the doubleword at `0x9000_0000_3400_0000` plus the node number shifted left 33. When bits 15 to 12 of it equal `0xc` they take the first board in the host node's list whose record-kind byte at `0x04` has bit 0 clear (a board the host lists as remote) instead of reading the node's own first board. Which register that doubleword is, and what a real Origin 300 holds in bits 15 to 12 of it, is not settled by the kernel (the L1 identity experiment records the same address as the board-identification word the kernel decodes). Established for the kernel's use, at `0xc00000000004538c`, `0xc00000000004678c` and `0xc000000000046384`; inferred that bit 0 clear means remote, from the public Linux names of that bit. A separate read at `0x9000_0000_1400_0000` (plus the same shift) with bits 15 to 12 equal to 8 makes the routine print that the PROM is out of sync with the kernel and that PE-brick support is unavailable, once, when the extension tag is absent. Which register sits at that address is unknown: the routines name no register and no public source does.

### Small readers of the same tables

These return a value at an index with no bounds check, so unused entries hold -1 (`0xffff`), not zero: the node-number-to-compact lookup, the compact-to-node-number lookup, the processor-to-compact lookup, the node-exists test (true when the index is from 0 to the table limit minus one, 64 on IP27 (read here) and 128 on IP35 (read by the repository, not here), and the entry is not -1), and the lowest-node-number lookup (the minimum over the first *max-nodes* entries of the compact table, which does not skip -1). Established at `0xc00000000001f734`, `0xc00000000001f748`, `0xc00000000001f7c0` and `0xc00000000001f760` (IP27).

The calling processor's own node number comes from a Hub register read, not from the graph: the doubleword at `0x9200_0000_0160_0000`, bits 16 to 8 on IP27 and bits 39 to 32 on IP35; its slice from the doubleword at `0x9200_0000_0100_0020`, low 32 bits. Established, at `0xc00000000001d664` and `0xc00000000001d680` (IP27) and `0xc000000000041434` and `0xc000000000041450` (IP35). The register layout is on the Hub processor-interface and Bedrock local-block pages; the numbering and the graph have to agree with it.

### Where the graph's module and slot fields show up

The board's module halfword at `0x0e` and slot byte at `0x0a` name the board in the hardware graph and in device paths. Established:

- node-board vertices are `<module>/slot/<slot name>/<kind>`, where kind comes from the class nibble: `0x10` node, `0x20` or `0x80` I/O, `0x30` router (type `0x33` metarouter, `0x34` repeater router), `0x40` midplane, otherwise `unknown`. Read at `0xc00000000001e638` (IP27). Class `0x80` and type `0x34` are not in the class list above and exist only in this reader; which machine emits them is unknown;
- the canonical device path of a component is `/hw/module/<module>/slot/<slot name>/<board name>/pci/<n>` on IP27 where *n* is the component's physical identifier with bit 4 cleared. Established. The IP35 builder omits the slot name (re-read; see the next subsection).


### Board vertex names and links in the shipped 6.5.30 kernels (software expectation, re-read where marked)

The IP35 kernel's board-path routine (`0xc0000000000451f8`) names every board vertex `module/<module>/<kind>`, with the module from the
board record's module halfword and no slot in the path; the IP27 kernel's routine (`0xc00000000001e638`) names it
`<module>/slot/<slot name>/<kind>`. The kind comes from the board type byte at `+5`.

| Board type byte | IP35 kind | IP27 kind |
|---|---|---|
| class `0x10` | `node` | `node` |
| class `0x20` or `0x80` | `io` | `io` |
| class `0x30`, type `0x33` | `metarouter` | `metarouter` |
| class `0x30`, type `0x34` | `repeaterrouter` | `repeaterrouter` |
| class `0x30`, any other type | `router` | `router` |
| class `0x40` | `midplane` | `midplane` |
| `0x71` | `Ibrick` | `unknown` |
| `0x72` | `Pbrick` | `unknown` |
| `0x73` | `Xbrick` | `unknown` |
| `0x74` | `Nbrick` | `unknown` |
| `0x75` | `PEbrick` | `unknown` |
| `0x76` | `PXbrick` | `unknown` |
| `0x77` | `IXbrick` | `unknown` |
| `0x78` | `CGbrick` | `unknown` |
| any other class `0x70` type | `iobrick` | `unknown` |
| any other class | `unknown` | `unknown` |

The I/O-brick rows exist only in the IP35 kernel. Whether any machine emits the types other than `0x71` is not established.

Processor vertices. The IP35 kernel creates the processor vertex at `cpubus/<n>/<letter>` under the node board, n being bit 1 of the slice number and the letter `a` plus bit 0 (`0xc000000000072ab0`, format `%s/%d/%c`; the `a` plus bit 0 and bit tests re-read). It also adds an edge named `a` plus the whole slice number under `cpu/`. Slices 0 to 3 give `cpubus/0/a`, `cpubus/0/b`, `cpubus/1/a`, `cpubus/1/b` and edges `cpu/a` to `cpu/d`. The IP27 kernel (`0xc000000000041384`) always uses `cpubus/0/<letter>` with the letter `a` plus the slice number.

Links. Both kernels read the hub component's port record at `+60` (signed halfword node number, -1 skips the node) and `+64` (board offset word) and add an edge named `link` between the node board and the board named (IP35 at `0xc000000000073e98`). Each router board must carry exactly one component, else the kernel prints a message naming the count and builds no edges for it (`0xc000000000073b40` IP35, `0xc0000000000422a8` IP27). Per port the kernel reads a port record at `+72 + 8p` of the router component, p from 1: the signed halfword at `+0` is the far node number (-1 means no link) and the word at `+4` the far board's offset; an edge named by the port number runs from the router vertex to the far board's vertex. **The IP27 kernel scans ports 1 to 6 and the IP35 kernel ports 1 to 8** (re-read: loop bound `slti 7` at `0xc0000000000422fc`, `slti 9` at `0xc000000000073ba0`; record offset 0x48 = 72 and word at 0x4c re-read in IP35). A board whose flags byte at `+9` has bit 2 set is skipped by the router and crossbar passes so a board listed from two nodes is built once (bit test re-read at `0xc000000000073c2c` in IP35). The crossbar passes look for a board of type `0x41` (IP27) or `0x42` (IP35), find the crossbar component (type 4) and scan crossbar ports 8 to 15, a port record being 8 bytes from `+8p - 8` with the signed node-number halfword at `+0` and a flag byte at `+2` whose bit 1 marks a hub port; a hub port with node number -1 prints a message and is skipped (IP27 read; the IP35 routine at `0xc000000000072f34` also calls I/O-brick registration and module-to-node routines that were not read). The IP35 kernel reads router port entries 7 and 8 of every router record, including one for a six-port brick; what the PROM writes in those entries is not covered here. A router board with zero or two components gets a console message and no edges, and the boot continues.

## What OpenBSD, Linux and IRIX do with the structures, in order

OpenBSD (software expectation, from the sgi branch at `2df91d80c1`) touches the firmware structures on the way to its banner in this order.

1. **Locate the parameter block.** The guest reads the processor identification to choose an address window, and on this machine uses the compatibility window, at `0x1000`. It tries the 32-bit block layout first and the 64-bit layout second.
2. **Print the firmware-identification line**, "ARCS64 Firmware", through the write routine on handle 1.
3. **Identify the machine.** It calls the system-identifier routine, then asks for the root component's child. That call returns null, and the guest then checks the signature of the hardware directory's configuration-graph entry and concludes it is on this machine family.
4. **Cache the shutdown routines.** It reads the halt, power-down, restart, reboot and interactive-mode entries out of the call vector as raw pointers.
5. **Walk the memory descriptors** (see [firmware hand-off structures](firmware-handoff-structures.md)).
6. **Read the environment**: console output, graphics, keyboard, ethernet address, console baud rate and load options, then the load partition a little later. A missing variable is tolerated: the guest checks for null and falls back, and the baud rate defaults to 9600 if the value is outside 50 to 115200.
7. **Print the machine-identification line**, "Found SGI-IP27, setting up."
8. **Read the boot-flash configuration block** and print the product name, "Origin 200".
9. **Read the configuration graph header**, then the Hub network-interface status register to decide the addressing mode, and print "Machine is in M mode." This is a Hub register read, not a firmware structure: the more-nodes bit of that register must read as zero, or the guest switches to the other addressing mode and every node base, memory base and widget address it computes afterwards is wrong. The processor interface's processor-number, region-present and address-alias-size registers are read around the same point, and the last two are written back. No serial port, I/O bridge or crossbar is needed to reach the banner, but the Hub register window must respond and read as zero.
10. **Read the global data area** through the directory pointer, check its signature and version, and take the master node and node count.
11. **Walk the configuration graph**, board by board and component by component, taking the boot processor's clock and cache from the first processor component, memory above 32 MB from the memory-bank components, and the Hub's widget number from the crossbar component.
12. **Print the memory summary.**

Linux uses a separate path with **no firmware calls at all**: its Origin port is built with only the command-line half of the firmware library, so the call vector is never resolved. It takes its command line from an argument count and vector left in the first two argument registers at kernel entry, its node list from the global data area's node table, its processor count, clock and memory bank sizes from the configuration graph, and its early console from the console descriptor. The load-partition variable becomes the root-device argument and the load-options variable is appended verbatim, both moved to the front of the command line, while the five other standard variables are recognised and dropped. A Linux boot needs the argument vector, the graph, the directory and the global data area, and needs neither a valid parameter block nor a working call vector.

**How little the guests validate.** Linux checks nothing: not the graph's signature, the directory entries' signatures, or the global data area's signature or version, though the constants to do so are defined next to the structures. OpenBSD checks the directory's configuration-graph entry signature (which is how it identifies the machine) and the global data area's signature and version. Neither guest checks the graph's own signature. IRIX references the graph header's magic constant in exactly one place, an operator-invoked hardware-error dump handler reached only from panic handling and gated behind a build flag and a runtime enable flag; the board and component walks never check it. The graph's version field is declared and read by nothing in any of the three kernels read. A malformed graph (a corrupt link, a wrong signature, a version nobody wrote) therefore passes through all three guests' boot paths without complaint, so a booting guest does not show the graph well-formed (software expectation, from the three source trees).
