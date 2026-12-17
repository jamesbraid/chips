# Crossbow (XBOW), XXBOW and PXBOW: the XIO switch family

What each of the three switch parts is, which machines carry it, how software tells
them apart, the register set software drives, and how a port comes up. It is a
hardware description of the switch only; the host ends (HEART, Hub, Bedrock), the
widgets behind the ports, and the shared widget register block are covered in
[crosstalk-link.md](../crosstalk/README.md), and the per-register evidence is in
[`devices/xbow/README.md`](README.md) and its census.

Labels follow [AGENTS.md](../../AGENTS.md): **established** (a binary read in full, a
published page, or a public driver file), **inferred** (reasoned; the reasoning is
given), **unknown** (with the test that would settle it). Everything is in this
file's author's words. Nothing here is copied from the proprietary Crossbow ASIC
Specification; reset values are the Crossbow ASIC Specification rev 12.0's stated defaults and are graded in
[the README's reset expectations](README.md#reset-expectations); link-training behaviour is not documented there.

Names, with the source of each:

| Name | Used by | Kind |
|---|---|---|
| Crossbow, `xbow` | the shipped header's own comment ("crossbow"); `xbow` in every kernel, PROM and driver symbol; `hinv` prints "XBOW" | SGI's own, hardware and software |
| XIO, Crosstalk, widget | Theory of Operations 007-3439-002 (printed p17, p53) | SGI manual |
| Xbridge | A separate chip, the Origin 300 I/O bridge (007-4365-002 p10) | SGI manual |
| PIC | "PCI interface chip", the IX-brick part (007-4377-001 p67) | SGI manual |
| XXBOW | Shipped IRIX 6.5.30 crossbar header glosses part `0xd000` only as "Xbridge"; the public Linux IP35 file says "Xbow in Xbridge"; OpenBSD calls it "XXBow" | header and driver name |
| PXBOW | Same header, part `0xd100`, glossed there "PIC"; OpenBSD calls it "PXBow" | header and driver name |

PXBOW and XXBOW were not found in the SGI manuals searched; they are software-header
and driver names. Whether SGI used them in hardware documents is **unknown**; the
test is a page-by-page read of the Origin 300 and Origin 350 service manuals.

## 1. Three parts that answer at widget 0

All three present the Crosstalk widget identification word at offset 0 of widget 0
(32-bit access at +4; bits 31:28 revision, 27:12 part, 11:1 manufacturer, bit 0
always set). The part and manufacturer values are what distinguish them.

| Part (bits 27:12) | Manufacturer | Name | Where | Grade |
|---|---|---|---|---|
| `0x0000` | 0 | Crossbow, XBOW | Octane and Octane2 motherboard; Origin 2000 and Onyx2 midplane (two per deskside midplane); the Origin 200 GIGAchannel expansion | established |
| `0xd000` | 0 | XXBOW, the crossbar of the Xbridge (Linux: "Xbow in Xbridge") | Origin 300, Fuel (a single Xbridge is the node's I/O chip) | part: established; "crossbar section of the Xbridge": established only as Linux's comment, the rest inferred; machines: see below |
| `0xd100` | 0 | PXBOW, the crossbar face of the PIC | Origin 350, Onyx 350, Tezro (Bedrock-based, PIC-based I/O) | part: established; "this is a PIC crossbar face": inferred |

Sources for the table:

- The Linux ia64 SN xtalk header and the IP35 MIPS xtalk file define the same three
  part numbers (`0`, `0xd000` "Xbow in Xbridge", `0xd100`, the last commented "used in O350
  (IP35)"); the IP35 file registers all three against one probe routine, named "XBow",
  "XBridge XBow" and "PIC XBow". Established (public Linux).
- The shipped IRIX 6.5.30 crossbar header defines the same three, with manufacturer 0
  for each, and tests them with `IS_XBRIDGE_XBOW` and `IS_PIC_XBOW`. Established. That one
  release wraps the Crossbow and Xbridge numbers in a simulator-only conditional (`0xc111`,
  `0xc112`); the non-simulator branch is the real silicon. Established (header read).
- OpenBSD `xbowdevs` lists `XBOW` 0x0000, `XXBOW` 0xd000, `PXBOW` 0xd100 under vendor 0.
  Established.
- The IP27, IP30 and IP35 `xbow.o` objects of IRIX 6.5.30 all register their driver for
  exactly three widget identities, in this order: part `0xd100`, part `0xd000`, part `0`,
  each with manufacturer 0 (the driver's initialisation routine, disassembled in the IP35 object). Established.
- The 6.5.30 header annotates two workarounds against the PIC part: one about the presence
  indication for widget `0xf`, one about processor access to the PIC's own registers, both
  tied to the PIC revision field. Established as header content; what the PIC hardware does
  is unknown. The same shape appears in the code: see PXBOW below.

### Where each part is found, by machine

| Machine (board) | Part | Revision code seen | How seen | Grade |
|---|---|---|---|---|
| Octane, Octane2 (IP30) | `0` | PROM banner "Xbow ASIC: Revision 1.2", "1.3", "1.4" in public boot captures (5, 5, 7 held); an Octane2 identification word read `0x5000_0001`, code 5, whose banner is 1.4 | public boot captures; PROM Command Monitor read, 2026-10-02 | established |
| Origin 2000, Onyx2 (IP27) midplane | `0` | `hinv -v` prints "ASIC XBOW Rev 2" (once), "Rev 4" (twice) and "Rev 5" (three times) "on midplane of Module 1" in public captures | public `hinv` captures | established that these codes occur; what each silicon stepping fixed is unknown |
| Origin 200 base (IP29) | none; widget 0 answers with the Bridge identity | | Origin 200 captures and OpenBSD's probe | established |
| Origin 200 GIGAchannel | `0` (external Crossbow on the expansion path) | not captured | | inferred from the product's expansion path; revision unknown. Settling test: a published PROM-monitor or hardware-inventory capture from an Origin 200 with a GIGAchannel link that prints widget 0's identification register of the external chip (revision in bits 31:28); no shipped binary can settle it because the kernel reads the register at run time and none of the held objects embeds the value |
| Origin 300 (IP45), Fuel (IP34) | `0xd000` | "ASIC XBOW Rev 2, on CBrick", printed beside "ASIC BRIDGE Rev 2"; OpenBSD prints "XXBow revision 2" with Xbridges at widgets 14 and 15 | public `hinv` and OpenBSD captures | revision: established; part number: established by OpenBSD's own match |
| Origin 350, Onyx 350, Tezro (IP53, IP35 platform) | `0xd100` (inferred) | "ASIC XBOW Rev 3, on CBrick" in multiple public captures | public `hinv` captures | revision: established; part: the PROM accepts parts `0`, `0xd000`, `0xd100` at widget 0 and the captures do not print the part, so which one is inferred |
| IX-brick (and, by the same PIC generation, PX-brick) | PIC (`0xd102`/`0xd112` heads); crossbar part not read | | 007-4377-001 p67 (three PICs in an IX-brick) | the crossbar part of these bricks is **unknown**; test: a verbose PROM capture of an IX-brick |
| I-brick, V-brick (Origin 300/3000 generation) | Xbridge (`0xd002`) at widget 0, not a PIC | | the repo's L1 controller datasheet; OpenBSD's `xbridge.c` header comment puts Origin 300/3000 on the Xbridge and Origin 350/3500 on the PIC | the Xbridge generation is established; no crossbar part was read there |

The IP53 identification line is covered by the Tezro PROM discovery note in
[platforms/ip35/tezro-widget-11.md](../../platforms/ip35/tezro-widget-11.md): the PROM runs its crossbar
check for parts `0`, `0xd000` and `0xd100` at widget 0 of the node's XIO port, and parts
`0xc002` and `0xd002` there mean a Bridge directly at widget 0.

## 2. Revision codes

Software expectation from the IRIX 6.5.30 header and objects:

| Code (bits 31:28) | Header name | `xbow.o` name table | Linux header |
|---|---|---|---|
| 1 | 1.0 | "1.0" | `XBOW_REV_1_0` |
| 2 | 1.1 | none (no entry for code 2) | `XBOW_REV_1_1` |
| 3 | 1.2 | "1.2" | `XBOW_REV_1_2` |
| 4 | 1.3 | "1.3" | `XBOW_REV_1_3` |
| 5 | 2.0 | "2.0" | `XBOW_REV_2_0` |

The IP30 PROM banner uses a different labelling; see the code 5 note below.

- The attach routine builds `revision | (part << 4)`, prints a down-revision warning only for a
  value below 2 (part 0, revision 0 or 1), and then reaches the name table only on that
  warning path. Its table also compares the values `0xd0001` and `0xd0002` and labels them
  "Xbridge 1.0" and "Xbridge 2.0". Because the test is below 2 and neither constant is below 2,
  no value reaches those arms (dead code), and the arms for codes 3, 4 and 5 are unreachable
  too. Software expectation
  (the attach routine of the IP27/IP30/IP35 `xbow.o`, read in full by the census, except
  that the exact print path and the IP27/IP30 variants were not re-read in full on this
  pass). Why the Xbridge arms are there is unknown.
- Nothing in the attach path rejects a part or revision; the driver attaches to whatever
  answers. Software expectation.
- The header defines `XXBOW_PART_REV_1_0` and `XXBOW_PART_REV_2_0` as part `0xd000` with
  revision 1 and 2. Established. Real Origin 300 and Fuel captures show revision 2.
- **Labels disagree on code 5, and the disagreement is settled.** The header and kernel call
  it 2.0. The IP30 PROM banner shows 1.4 for the same code on an Octane2. The PROM builds
  its label from the raw code: for any code up to and including 5 it prints major 1 and
  minor code minus 1; only for codes above 5 does it print major 2 and minor code minus 5.
  Code 5 therefore prints 1.4, codes 3 and 4 print 1.2 and 1.3, and 2.x labels would start
  at code 6 as 2.1; the PROM never prints 2.0. Established from the 4.17 PROM image's two format strings and the Octane2 banner capture. The PROM's
  comparison is off by one against the kernel's table, so this is a labelling slip in the
  PROM, not a different naming of the same silicon. The register behaviour follows the raw
  code, not the label.
- Code 5 is the first revision with the reset fences and the resource lock (section 4).
  Established by measurement on one Octane2 (below); that the registers are absent on
  earlier codes is not independently shown.
- The Linux header and the header's `XBOW_WAR_ENABLED` test whether a workaround applies
  by `1 << revision` against a bitmask. Software expectation as code; the workaround list for the
  Crossbow itself is empty in the shipped header, and for the PIC it is "all revisions".
  The PIC-part comments in the header are the only workaround text.
- SGI chip or board order numbers (030-xxxx) for the Crossbow ASIC itself were not found
  in the manuals searched (007-3439-002, 007-3499-001, 007-4114-001, 007-4365-002,
  007-4377-001). **Unknown.** The test is the Octane and Origin 2000 service parts lists.

## 3. What each part is

### Crossbow (part 0)

An eight-port XIO crossbar. Established (007-3439-002, printed p53 and p84): it
expands a node's single XIO port; six ports serve I/O devices and two serve node boards
(hosts); at least one port connects to a host and at most two connect to each host;
every port runs the XIO protocol at 8 or 16 bits with rate-matching buffers; there are two
Crossbows on a deskside Origin 2000 midplane, one shared by nodes 1 and 3 and one by nodes
2 and 4 (p9), and the six I/O ports are statically split between the two hosts, with the
second host able to take them all over if the first is out of service (p85).

Software view: the chip itself is widget 0; its eight link controllers are decoded as
widgets 8 through 15 (the "ports"). Widgets 1 to 7 are not ports. The crossbar does no
address translation; widgets address each other by widget number in the packet header
(shared Crosstalk addressing in [crosstalk-link.md](../crosstalk/README.md)).

**Two port vocabularies exist.** The manual's block diagram labels the two host-facing
connections "host port 1" and "host port 3" and leaves the other six unnumbered
(007-3439-002 p85); the registers and the software number the same eight links 8 to 15.
No source read here ties a physical connector to a link number; do not infer one.
Unknown; test: a midplane continuity map or a PROM trace that prints both.

### XXBOW (part `0xd000`)

The crossbar of the Xbridge, the Origin 300 / Fuel I/O chip. Established that
the part number `0xd000` is used for it (the shipped header glosses it only "Xbridge"; the
public Linux IP35 file says "Xbow in Xbridge"). That it is a crossbar section inside the
Xbridge rather than a separate die is inferred from those glosses and the repo's component
taxonomy, so the Origin 300 having no separate crossbar chip is inferred. The two PCI
bus sections appear as widgets 14 and 15 (OpenBSD attaches `xbridge` at widgets 14 and
15 on an Origin 300 and calls them part `0xd002`), the Bedrock is port `0xa`
(OpenBSD and the Fuel and Origin 300 captures), and the crossbar is widget 0.
Register layout is the Crossbow's with the Xbridge-only additions the header marks
(section 4: status and control bits, and the fence and lock block). Whether the crossbar section has the full eight-link register set or only
the links to its two bus sections is **unknown** (the header does not distinguish);
test: read link registers 8 to 13 on an Origin 300 through the PROM monitor and see which
decode.

### PXBOW (part `0xd100`)

The crossbar face found at widget 0 on Bedrock-based machines whose I/O is PIC. What is
established is software behaviour only:

- The kernel and PROM treat widget 0 as a crossbar when its part is `0`, `0xd000` or
  `0xd100` (IP35 PROM `0x1fc66c48` path; the driver's initialisation routine).
- Link `0xf` is special-cased on part `0xd100`: the kernel's widget-presence routine in all
  three `xbow.o` builds returns "present" for port 15 without reading the link's auxiliary
  status, when the part is `0xd100` and the manufacturer is 0. The IP27 and IP35 PROM
  routines (`0x1fc44bbc`, `0x1fc4f3ec`) do the same for the status and auxiliary bits
  but test only the part. Established (all read in full). It matches the header's
  workaround note about widget `0xf` presence on a PIC-class part.
- On the Tezro the Bedrock is port `0xa`, one PIC is port `0xb` (part `0xd102` or
  `0xd112`, manufacturer `0x24`) and another is port `0xf`; port `0xf` is the one the
  waiver covers. From the PROM discovery trace and public deskside captures; inferred
  rather than established, because the hub-link pairing for the Bedrock family pairs
  ports `0xa` and `0xb`, so that `0xb` is a PIC and not the peer hub link was not
  independently confirmed. OpenBSD says one PIC is a single chip with two widget heads and
  nothing read says which two ports a PIC's heads occupy.
- The PROM's own checks of widget 0 (identity, `0xdeadbeef` into the read-only error
  address registers, then the clearing alias, then the status read-back) run for part
  `0xd100` and require the widget 0 status read to return the requester's widget number
  in bits 9:6 on an integrated crossbar. Established as PROM behaviour; the register-level
  detail is in [`devices/xbow/README.md`](README.md).

Not established: whether PXBOW is a separate die, a section of the PIC, or a reused
Crossbow core; whether it has all eight link controllers; whether it has the lock (the SN2 PROM's lock handshake runs for part `0xd000` and `0xd100`, see the README). The fences: the IP35 PROM writes `0xff` to
the eight link fences inside the branch that tests for part 0, `0xd000` or `0xd100` (`0xc00000001fc01b10` to `0xc00000001fc01b80`,
read in full), so it expects them on a PXBOW; it discards the read-back, so no value is shown (software expectation). No register offset is specific to part `0xd100` in any consumer read (the census has
two `pxbow` rows, slots `0x0` and `0x138`). **Unknown**; test: a register dump of widget 0
from an Origin 350 PROM monitor, reading the reserved range `0x78..0xc8` and every link set.

### IP53 integrated crossbar: what the PROM checks

This subsection covers the crossbar at widget 0 of an IP53-family node (Tezro, Origin 350,
Onyx 350). It records what the stock IP35 PROM (6.210) and the IRIX 6.5.30 IP35 kernel do
with its revision and its error address registers. The PROM and kernel readings come from
disassembly of those two binaries and carry no vendor source. The one passing PROM run is a
public capture. Addresses are PROM or kernel image addresses.

**Revision.** Real IP53 inventories print the crossbar as revision 3 ("ASIC XBOW Rev 3").
Nothing read here changes behaviour between revision 3 and revision 5 for part `0xd100`:

| Consumer | Use of the revision | Effect for part `0xd100` | Grade |
|---|---|---|---|
| Widget discovery, PROM and kernel | None. The link F waiver keys on the part, and in the kernel also on manufacturer 0. | None | established |
| Kernel crossbar attach | Forms part `<< 4 \| revision`; warns only when that is below 2 | None | established |
| PROM link credits | For parts `0xd000` and `0xd100` adds 5 to the revision, then writes the Hub's destination credits as 4 when the sum is 3 or more, else 3 | Always 4 | software expectation (IP35 PROM 6.210, comparison re-read) |
| PROM crossbar check | Below 5 only for part 0 | None: the integrated branch applies to any revision | established |
| Reset fences and lock (offsets `0x7c` to `0xcc`) | Scan by immediate offset found no 32-bit access in the kernel crossbar object, and none on the widget-0 base in the PROM range scanned | None found | established for the ranges scanned; a register-indexed loop would not show in such a scan |

Scan detail for the last row (software expectation, IP35 PROM 6.210 and the IRIX 6.5.30 IP35 kernel crossbar object, all disassembly): the kernel crossbar object has no 32-bit access at word offsets `0x7c` to `0xcc`. In the PROM between `0x1fc4a000` and `0x1fc50400` the matching offsets are on Bridge-class register bases (bridge setup at `0x1fc4c920` to `0x1fc4ca10`, the bridge check's interrupt test at `0x1fc4cda8`) plus one load at `0x1fc4fa28` from a board-record structure, which is not a register; none uses the widget 0 base. The PROM's own crossbar lock is bit 1 of link F's arbitration-upper register on every revision.

So the revision input does not change any guest-visible path read here. Whether PXBOW
silicon has the fences and lock stays **unknown**, and no path read here reaches them.

**The PROM's register check.** The PROM runs this check for parts 0, `0xd000` and `0xd100`.
The steps are in order; offsets are the eight-byte slot offsets, and the PROM issues 32-bit
accesses at slot + 4.

1. Write `0x5a5a5a5a` to interrupt destination lower and `0xa5a5a5a5` to interrupt destination
   upper. Lower must read back unchanged. Upper must read `0xa50da5a5` outside bits 23:20.
   Then write 0 to both. (Inferred from the PROM's comparison; the register layout is above.)
2. Write `0xdeadbeef` to error address lower (`0x18`), which is read-only, on purpose.
3. Read the clearing alias (`0x50`). Bit 5, register access error, must be set. Otherwise the
   PROM prints "Register access violation not detected".
4. Read status (`0x08`). On an integrated crossbar, status shifted right by 6 must equal the
   Hub's own widget number, which is bits 3:0 of the Hub's widget control (`0xa` on a Tezro).
   Bits 31:10 must be 0. Otherwise it prints "Status Register Clear on Read not working!".
5. Point interrupt destination at the processor interface and write control `0x20`, which
   enables the register-access interrupt. Write 0 to error address upper (`0x10`), also
   read-only. Status bit 5 must then be set, and processor-interface pending 0 bit 16 must be
   set. Otherwise it prints "Interrupt did not reach PI_INT_PEND0".
   With control `0x20` and the destination programmed as the PROM programs it, the register-access error therefore reaches the processor interface as a write of the interrupt vector to its interrupt-modify register at `0x90` that sets pending-0 bit 16, which makes the vector `0x10` (inferred: the level number is the vector's low bits as on the other Hub-class parts, and the PROM's own target is the pending bit it then tests). The second processor interface's modify register at `0x200090` is inferred by the same layout.
6. Read the clearing alias, then write 0 to both interrupt destination registers and to control.

The PROM takes a crossbar lock before step 1: bit 1 of link `0xf`'s arbitration-upper word
(offset `0x2d8`, `PROM_CROSSBAR_LOCK_BIT` in `devices/xbow/registers-extra.toml`; bit 1 here and the "already claimed" marker in bit 0 (README) are also the two low bits of source 8's guaranteed-bandwidth count in the specification). It polls up to 500 times,
50 microseconds apart (these two constants were not re-derived when the page was verified), for the bit to clear, and prints "Xbow lock timeout" if it does not.
It then sets the bit, and prints "Failed to lock xbow" if the bit does not read back set. The
routine has an exception path that prints "Took an exception" and fails the check. That the
exception path guards these accesses is inferred. The sequence of writes and read-backs in steps 1 to 5 was re-read in the 6.210 PROM image
(the 32-bit stores of `0x5a5a5a5a`, `0xa5a5a5a5` and `0xdeadbeef`, the `0x20` test of the clearing alias, the status shift and the `0x20` control write). The stores and reads of the lock bit and the polling constants were not re-derived in that pass; that the bit works as a lock is inferred.

**A real deskside Tezro passes the check (established, public capture).** The verbose PROM
capture of a four-processor Tezro (IRIXNet "Tezro IO9/Configuration Oddities", July 2022, PROM
6.210) prints "Running xbow_sanity diag (Xbow address = 0x9200000000000000)" with none of the
failure lines above. What that shows:

| Fact | Grade |
|---|---|
| A 32-bit store to `0x10` and to `0x18` sets the register access error bit, visible through the clearing alias. | established |
| With control bit 5 set, that error delivers the crossbar interrupt to its programmed destination, setting processor-interface pending 0 bit 16. | established |
| Status either reads the requester's widget (`0xa`) in bits 9:6 with bits 31:10 clear, or reads 0 on the part-0 branch. | established |
| The integrated branch ran, so bits 9:6 hold `0xa`. The part at widget 0 is one of the three accepted parts, and the Tezro crossbar is inferred to be `0xd100`. | inferred |
| The stores completed without a returned error. No exception line appears, but that the exception path guards these stores is inferred. | inferred |
| `0x10` and `0x18` are implemented error registers, not reserved addresses. The check passes for a write to a read-only register and to a reserved address alike. | unknown |

**Error address registers in the kernel.** IRIX 6.5.30's crossbar driver reads error address
upper and lower in its crossbar error interrupt handler, its widget error handler and its
register dump. It never writes them (established). What PXBOW latches there for a real failed
packet is **unknown**: no consumer read here checks the value.

## 4. Register map

The identification, status, control, interrupt, error and per-link registers are common to
all three parts as far as any consumer shows; the fence and lock block is not (see below).
Slot offsets are on an 8-byte
grid; software issues a 32-bit access at slot + 4 (the data sits in the low, big-endian
second word), which is why the shipped header names registers at +4. Every access in every
scanned routine in the IP27, IP30 and IP35 kernel objects and the four PROMs is a 32-bit
load or store at slot + 4. Software expectation.

### Widget 0 (the switch itself)

| Slot | Register | Access in software | Grade |
|---|---|---|---|
| `0x00` | Identification | read | software expectation |
| `0x08` | Status | read, printed raw | software expectation |
| `0x10`, `0x18` | Error address, upper (47:32) and lower (31:0) | read; the PROM writes `0xdeadbeef` to the lower on purpose and expects a register-access error | software expectation |
| `0x20` | Control | the kernel writes `0x24` (bits 5 and 2) at attach | software expectation |
| `0x28` | Packet timeout | read for printing only | inferred (shipped header names it the request timeout) |
| `0x30`, `0x38` | Interrupt destination upper and lower | written by the interrupt layer (vector 31:24, target widget 19:16, address 47:32 in 15:0; address 31:0) | software expectation |
| `0x40` | Error command word | read; a write re-arms capture (the kernel writes 0 right after reading) | established |
| `0x48` | LLP control | read for printing only | inferred |
| `0x50` | Status, read-and-clear alias | read once per interrupt | software expectation |
| `0x58` | Arbitration reload | read for printing only | inferred |
| `0x60`, `0x68` | Performance counters A and B (bits 22:20 link select, 19:0 count) | read and written | software expectation |
| `0x70` | NIC (one-wire identity line) | untouched | unknown; test: a PROM read of it on an Octane |
| `0x78` | Widget 0 reset fence | code-5 chips only; the PROM reads it, clears one bit and writes it back | existence and read value measured on one Octane2 (after the PROM ran); reset value `0xff`, inferred from the XBridge specification (README reset table). Settling test: the early-boot read of this register on a code-5 chip before the PROM's first fence access (the same read the lock row below names), since no shipped code reads it before writing |
| `0x80`..`0xb8` | Reset fences for links 8..F | as above | as above |
| `0xc0`, `0xc8` | Resource lock; lock clear | as above | read value 0 observed on one Octane2 after the PROM ran (not a reset value); reset 0, acquire and release inferred from the XBridge specification (README fence and lock table) |

Fields of the status word, software expectation from the shipped header (a field list, not a
register-by-register copy): link-interrupt request bits 31:24 for links F down to 8, a
widget 0 request at 23, register-access error at 5, Crosstalk packet error at 2, a
connection-timeout field at 1, multiple-error at 0. Control carries the matching
interrupt enables at 5, 2 and 1 (the Crossbow set). The shipped header and Linux both mark
further bits as Xbridge-only: in status, the source-ID field at 9:6, a receive-timeout error
at 4, an arbiter-timeout error at 3 and the connection-timeout error at 1; in control, the
matching interrupt enables at 4 and 3, a widget-0 timeout counter enable at 6 and a
watchdog enable at 7. The Crossbow itself reserves them. Software expectation as header content,
so an XXBOW implementation needs these in addition to the Crossbow set. Whether a code-5
Crossbow reports the connection timeout is **unknown**; test: provoke a connection timeout
on code 5 and read status.

Source of the 9:6 field. The XBridge ASIC Specification rev 0.5 (printed pp. 26 and 75, Table 24) says XBridge widget 0 status bits 9:6 hold the source link ID of the port the status-reading request came from, so a widget can learn which port it is on by reading widget 0 status; that status read through the read-and-clear address also clears the widget 0 register-access and Crosstalk errors and the widget 0 interrupt request, while link requests stay until their own status is cleared. The Crossbow rev 12.0 specification reserves bits 22:6 of the same register (printed p. 89, Table 19), so an ordinary Crossbow reads 0 there. The field belongs to the requester, not stored status: the same register read by two ports differs. Established as the XBridge specification's text. That the Tezro's integrated crossbar has it, because the stock PROM's check requires the value, is in section 3 above; whether the silicon is the XBridge's own logic is inferred.

Fence and lock layout: one fence register per link plus one for widget 0, stride 8,
starting at slot `0x78`; the lock at `0xc0` and its clear alias at `0xc8`. The shipped
and Linux headers define these only inside Xbridge-only blocks, so for the Xbridge
(XXBOW) they are software expectation as header definitions. Nothing in a header or consumer shows
them on a Crossbow or on PXBOW: the only evidence they exist on a Crossbow is the single
Octane2 measurement, and whether PXBOW has them is unknown (section 3). On that Octane2
(identification word `0x5000_0001`), read from the PROM Command Monitor after firmware
initialisation: lock `0` (earlier session, 2026-10-02) and, in the session of 2026-10-27/28,
every fence. Widget 0 fence (`0x7c`) `0xf7`, link 8 fence (`0x84`) `0xf7`, link F fence (`0xbc`) `0xf7`, and
the fences of links 9 to 14 (`0x8c` to `0xb4`) `0xff`. No bus error. Observed on one machine, after
firmware ran. Bit 3 of three fences is clear; bit 3 corresponds to link `0xb`. The same session's IRIX
hardware graph puts that Octane2's graphics board (V12) at widget 11, and link status shows links 8, 11 and
F alive (`0x8000_0000`) and the others not, so on this machine the clear bit sits where the graphics board is.
Other captures place Octane graphics at widget `0xd`, so the port is not the same on every Octane. Whether the PROM cleared that bit, or the power-on value
already had it clear, is unknown; the power-on fence value is inferred to be `0xff` from the XBridge specification (README reset table), not read. What the PROM can do is
read from its code (software expectation, IP30 PROM 6.5.30 at `0xbfc48dec` to `0xbfc49128`): on a code-5 or later Crossbow it
clears bit (P - 8) of the widget 0 fence and of the fence of every live link other than P, where P is a port number the
routine takes from the graphics board's record, and it does so inside the graphics board's reset routine, so only when that
routine ran. The measured fences match that clear exactly for P = `0xb`: widgets 0 and links 8 and F read `0xf7`, and the
link 11 fence (P itself, skipped by the routine) reads `0xff`, with the board at widget 11. That the PROM, not power-on, cleared
the bit is inferred from this match; the two readings, the PROM cleared bit 3 or the chip powers on with bit 3 clear in some
fences only, are not told apart by a post-firmware read. A fence read before the graphics reset runs would settle it.

The fences are 8-bit registers (bits 7:0): a write of `0xffff_fff7` to the widget 0 fence reads back `0x0000_00f7`, and a link fence written with its own bit clear reads back as written (inferred from the XBridge specification pp. 27, 28, 81 and 82, which says the code-5 layout is the Crossbow 2.0 one; not exercised on a Crossbow). The lock at `0xc0` is test-and-set: a write is stored only while the lock reads zero and is ignored otherwise, and a write to the clear alias at `0xc8` always stores zero (inferred from the same pages; only the zero read is measured). The XBridge specification page 57 says these registers were made to Crossbow 2.0; no held Crossbow specification covers revision code 5.

### Per-link set (one per port, eight of them)

The set for link *n* (8 to 15) starts at slot `0x100 + 0x40 × (n − 8)`. Every accessor in
every build builds the offset as `(port & 7) << 6`. Software expectation.

| +Slot | Register | Software use | Grade |
|---|---|---|---|
| `+0x00` | Input buffer flush | not reached by any scanned routine | hardware role established from the Crossbow specification rev 12.0 (section 3.3.1: a read returns 0 once the link's input buffer is flushed, 1 if another flush is running); role in software unknown. Settling test: add the flush slots (`+0x100` plus `0x40` per link) to the Xbow census configuration and rerun it over the kernels and PROMs; a hit names the caller. The PROM reset test below does not read it |
| `+0x08` | Link control | attach: replaces the word by `(old & 0xfffffe2f) \| 0x3002b` for each alive, present port; link reset saves and restores it | software expectation |
| `+0x10` | Link status | bit 31 is "alive"; error bits printed | software expectation |
| `+0x18`, `+0x20` | Arbitration upper (sources 8..B), lower (C..F) | four 8-bit lanes: a 5-bit guaranteed-bandwidth count in 4:0, a 3-bit round-robin weight above | software expectation |
| `+0x28` | Link status, read-and-clear alias | read to consume errors | software expectation |
| `+0x30` | Link reset | write, value 0 | software expectation |
| `+0x38` | Link auxiliary status | retry counters, widget present, width | software expectation |

Field layout, taken from the shipped 6.5.30 header and confirmed by the strings and tests
in the kernel object:

- **Link control**: 31 interrupt when the link comes alive; 29:28 performance monitor mode;
  27:25 input buffer level; 24 force eight-bit mode; 23 force a bad link micropacket;
  22:18 widget credit; 17 illegal destination; 16 input overallocation; 8 bandwidth
  allocation; 7 receive-count overflow; 6 transmit-count overflow; 5 maximum transmit
  retry; 4 receive error; 3 transmit retry; 1 maximum request timeout; 0 source timeout
  (all the bits from 17 downward are interrupt enables; bit 2 unused). Software expectation. What
  the kernel sets at attach: bits 17, 16, 5, 3, 1, 0 on; 8, 7, 6, 4 off; 22:18 untouched.
- **Link status**: 31 alive; 18 multiple error; 17 illegal destination; 16 input
  overallocation; 15:8 bandwidth-allocation error source, one bit per port; 7 receive-count
  overflow; 6 transmit-count overflow; 5 maximum transmit retry; 4 receive error; 3
  transmit retry; 2, 1, 0 packet timeouts. The shipped 6.5.30 header names bit 2 a
  destination packet timeout, bit 1 a connection packet timeout, and bit 0 a source packet
  timeout; the Linux header reserves bit 2, and the kernel's interrupt handler tests none
  of bit 2 and prints "Maximum Request Timeout" for bit 1 and "Source Timeout Error" for
  bit 0. Software expectation as naming. Whether any consumer acts on bit 2 is **unknown**: the
  shipped fault-analysis object keeps its crossbar rules in tables not decoded here. Settling test: dump the object's rule tables from its data section and look for the link-status bit 2 mask.
- **Link auxiliary status**: 31:24 receive error count; 23:16 transmit retry count; 15:8
  timed-out source (one bit per port); 6 link failure mode; 5 widget present; 4 eight-bit
  mode (0 = sixteen). Software expectation. The kernel sums bits 31:24 and 23:16 into two running
  totals, warns when either counter overflows, and warns on any bit in `0x7fffffe7`.

### The error path

Software expectation from the kernel's crossbar error interrupt handler (read in full):
it reads control, the clearing alias, error command word, error upper and lower, writes 0
to the command word at once, forms the 48-bit address, takes the source number from
command bits 27:24, and for a link-request bit with the illegal-destination flag compares
that source with the port; equal means a DMA error blamed on the widget attached to that
port. The command word fields (shipped header): destination ID 31:28, source ID 27:24,
packet type 23:20, transaction number 19:15, coherent 14, data size 13:12, GBR 11, virtual
backplane message 10, error 9, barrier 8.

## 5. Reset values

No shipped binary and no public header reads a Crossbow register before writing it, except
link control (read-modify-write) and the measured fences and lock. The specification states a power-on default for each
register ([README, reset expectations](README.md#reset-expectations)). The table below lists what software shows:

| Register | Value | Grade |
|---|---|---|
| Identification | part 0, manufacturer 0 for the Crossbow; revision silicon-dependent | software expectation (OpenBSD, header) |
| Link control | the IP27 PROM's link bring-up writes `0x0008_0000` (widget credit 2, all else clear): a deliberate write, not evidence of the reset value | software expectation as a write; reset value unknown. Settling test: an early-boot read of link control on each link before the PROM's bring-up write (the same read as the fences and the lock); the shipped bring-up reads and rewrites the register but no held routine records what it read, so a binary route cannot settle it |
| Performance counters A, B | the kernel clears exactly bits 22:20 and stores port minus 8 there | software expectation |
| Fences (code 5) | `0xf7` read on one Octane2 after the PROM ran | observed after firmware, so not a reset value; power-on value `0xff`, inferred from the XBridge specification (README reset table). Settling test: read the fences from a PROM monitor before the PROM clears any bit (halted early boot), or find the PROM image's earliest write to them (open question list below) |
| Lock (code 5) | 0, read on one Octane2 after the PROM ran | observed after firmware, so not a reset value; reset 0 inferred from the XBridge specification (README reset table). Settling test: the same early-boot read as the fences |
| Everything else (packet timeout, arbitration reload, interrupt destination, LLP control, NIC) | none read by software | the specification's defaults, see the README; silicon read: unknown, settled by reading each from a PROM monitor immediately after reset, on a halted early boot |

## 6. Link-up, reset and port mapping

### What "up" means to software

Software expectation (the kernel's link-alive and widget-present routines, PROM routines):

- **Alive** is link status bit 31. **Widget present** is link auxiliary status bit 5. A
  port is usable when both are set. The IP30 PROM tests the pair; the IP27 and IP35 PROMs
  and the kernel do too, with the part-`0xd100` port-F waiver above. A port that is present
  but not alive is reported as such and skipped.
- The auxiliary failure-mode bit (6) distinguishes a port that never came out of reset
  (1) from one that came up and then failed (0), meaningful only when present is set and
  alive is clear. Software expectation from the kernel's two diagnostic messages, one for each case.
- Width is auxiliary bit 4. Control bit 24 forces eight-bit mode and the kernel's reset
  routine preserves the control word across the reset, which is how software can choose a
  width and re-run training. Established (reset routine); the Crossbow specification says
  bit 24 is not reset by a link reset (compared only; see the link reset subsection below).

### Reset sequences software issues

- **Kernel** (the link reset routine, IP27 offset `0x21f4`, IP30 `0x1e3c`, IP35 `0x1dfc`): read
  link control; write 0 to the link reset register; wait the kernel's reset delay; poll
  status bit 31 with a short delay until alive or a limit; on success restore the control
  word and return 0, on timeout return -1 and leave the control word. The delay variable
  is 20 units in the initial data of the IP27 and IP35 objects; the unit is taken to be
  microseconds (the delay routine was not read). The give-up bound is the time of 1000 of
  those units measured at the first call, a little over a millisecond if the unit is a
  microsecond. Software expectation for the sequence, inferred for the unit.
- **Timing numbers behind the software bounds.** The link reset one-shot lasts two core clock cycles; the core is nominally 100 MHz, derived from the transmit clock, and runs apart from the asynchronous receive clocks (spec pp. 19 and 99), so the pulse is 20 ns at that nominal rate. That bounds the reset assertion only, not training. The IP35 kernel object's only literal in its link-reset path is the local Hub real-time counter's address, offset `0x30100` (public Linux names it in the processor interface); the IP27 kernel object's use of that counter is not separately identified. The IP27 PROM's delay routine advances a counter read at that same address by 1.25 ticks per unit, and public Linux gives the counter an 800 ns tick on IP27, so one unit is a microsecond; its 100 polls 10 units apart bound the wait at about 1 ms rather than fixing it. The GIO Bridge recovery path adds a 100 microsecond wait before it restores Bridge programming. All of these are software bounds, not measured training times. Rated software expectation.
- **IP27 PROM** (`0x1fc43758` family, IP35 PROM `0x1fc4bd30`): read the clearing alias,
  write link control `0x0008_0000`, write both arbitration registers 0, write the link
  reset register (IP27 PROM only), then poll status bit 31 up to 100 times with a 10-unit
  delay. The IP35 routine does not write the reset register. The IP30 PROM routine reads
  status once, writes control 0, both arbitration registers 0 and the reset register 0,
  and does not poll. Software expectation (small routines read in full).
- **The switch is one host's, then the other's.** The IP27 PROM's messages distinguish a
  master and a slave Crossbow, report a peer Hub detected on the Crossbow without a
  NUMAlink connection, and report hubs found on Crossbow links 9 and 10 (the last also in
  SGI's own transcript, see below), so a dual-host midplane has a master node that does
  the bring-up and updates the second node's records. Inferred from message presence, not
  from a full read of the PROM routine; the arbitration rule that
  picks the master is the Linux IP27 probe rule (the enabled hub on the lowest, or with a
  build switch the highest, hub link): software expectation as public Linux code, and the Linux
  probe returns "not mine" on the other host.
- **After a link reset** a Bridge on that link loses its widget control and LLP
  configuration; the IP30 GIO Bridge object saves the two registers before the reset,
  waits 100 microseconds, restores them and reinitialises the rest. Software expectation (object
  read in full); the IP27 set has no GIO Bridge object.

### Link reset: who issues it, what the widget sees, what software expects

Question this answers: what happens to an XIO widget when its Crossbow port is link-reset, and does any
shipped software depend on that. Short answer: the register and every issuer are software expectation; what the widget
does is **not** software expectation anywhere held; the software evidence says the widget's Crosstalk interface registers
are lost and no driver relies on the reset to clear board state.

**The register (software expectation).** The link reset register is the 32-bit word at `+0x34` of the port's block (slot
`+0x30`; absolute `0x130 + 0x40 × (port − 8)`), write-only, no fields. Shipped code never uses the written value:
the kernel routine and the three PROM routines write 0, and the IMPACT driver's direct fallback writes 1 (IP30
`mgras.a(mgras_init.o)` `MgrasReset`, store at `0x1368`; IP27 same object, `0x1464`). Two different values both
used by shipped code, so the value is **inferred** not decoded. Public Linux
`arch/ia64/sn/include/xtalk/xbow.h` (the Linux 2.6.16 merge) defines `XB_LINK_RESET(x)` as `0x100 + 0x40 × x +
0x34` and has no caller: agrees on the offset. The Crossbow specification rev 12.0 (section 3.3.7, compared
only) calls it a one-shot of two core clocks and says no response comes back to a write-with-response packet
(section 3.4.3: use plain write requests). Because no shipped writer depends on the value, the byte order a guest uses for the 4-byte store does not change the outcome (inferred); the `+0x34` word offset is the one that matters.

**Who writes it (software expectation, each routine read in full except where noted).**

| Software | Routine, address | What surrounds the write |
|---|---|---|
| Kernel, all three platforms | `xbow_reset_link`: IP27 `unix` `0xc00000000006eefc`, IP30 `unix` `0xa80000002003d430`, IP35 `xbow.o` `0x1dfc` | save link control, write 0, delay, poll status bit 31, restore control (above) |
| Kernel wrappers | `xswitch_reset_link` (IP27 `0xc00000000006cca0`, IP30 `0xa80000002003b58c`); `xwidget_reset` (IP27 `0xc00000000006c8ec`, IP30 `0xa80000002003b254`) forward to it. `xwidget_gfx_reset` (IP27 `0xc00000000006c908`) forwards, then calls `hub_widget_reset`; the IP30 build (`0xa80000002003b270`) has no hub step | |
| IMPACT driver | `MgrasReset` in `mgras_init.o`: IP30 `0x1248`, IP27 `0x1334`, called from `mgrasInitBoard` and `MgrasInitialize`. With a device handle it calls `xwidget_reset`; without one it writes the register itself (save control, write 1, wait 1000 µs, restore) | then `MgrasInitDCBctrl`, a poll of a board status field and three board register stores |
| InfiniteReality driver | `kona_reset_adaptor`: IP27 `unix` `0xc0000000003a6d00` (call at `0xc0000000003a6d10`), also in the IP35 `kona.a` | `xwidget_gfx_reset` first, then the driver rewrites the widget's registers (read from the driver object) |
| V12 (Odyssey) driver | `odsyLLPReset`, `odsy_init.o`: IP30 `0xa800000020360724` (call to `xwidget_reset` at `0xa800000020360748`), called only from `odsyLowLevelReset` (`0xa800000020360794`) | after the board's own reset pulse (below). Defined but never called in the IP35 object |
| GIO bridge (IP30) | `giobr.o` calls `xwidget_reset` | saves and restores widget control and LLP configuration around it (see above) |
| IP30 PROM | `0xbfc6b198` (store at `0xbfc6b1b8`: zeroes link control, both arbitration words, then the reset word); wrapper `0xbfc6b1bc` saves control, waits 1000 units, restores it; its one caller is the V12 reset routine (`0xbfc48dec` to `0xbfc4912c`, call at `0xbfc490b4` through `0xbfc49870`) | no other store to `+0x134` in the image; the census agrees |
| IP27 PROM | `0x1fc43758` (store at `0x1fc4379c`), one caller at `0x1fc441ec`, reached only when the widget's identification part is `0xc002`, `0xd002`, `0xd102` or `0xd112`, the four Bridge-family parts | a widget of any other part is not link-reset by this routine |
| I/O-board PROM | wrapper `0xc000000011c1d4ac` (store at `0xc000000011c1d514`, save and restore control around it, 1000 units), one caller at `0xc000000011c3d788` in the IMPACT console install path (the code that prints "mgras_install: Bad news, too many MGRAS Boards!") | the routine goes on to board initialisation; no other caller, so InfiniteReality is not link-reset by this PROM |
| IP35 PROM | none | see the bring-up note above |

**A path that touches the board without polling the link (software expectation, IP27 kernel, 6.5.30).** The graphics-board reset routine for the one-node Origin 2000 writes the link reset register of link 7 (widget 15) at kernel address `0xc000000000377f48`, in the delay slot of a call that waits a fixed millisecond. The board accesses that follow, at `0xc000000000377e98` and `0xc000000000377ebc`, do not read link status first. The kernel's generic widget reset path at `0xc00000000006eefc` does poll status bit 31 for about a millisecond and returns failure if the link stays down, but this routine does not call it. So a guest of this kind assumes the link is usable again about one millisecond after the write. Inferred as the reason for the fixed delay: the same routine is unconditional.

The IP27 PROM caller test and the I/O-board PROM's tie to IMPACT are **inferred**: the compare chain at
`0x1fc441ac` to `0x1fc441f4` and the strings in the routine's neighbourhood were read, the whole walk around
them was not. The IP30 `unix` symbol table shows 8-byte stubs for the IMPACT entry points; the IP30 IMPACT
code is read from the `mgras.a` archive object, and whether a given shipped kernel links it was not checked.

**The address the IMPACT driver's direct path forms (software expectation, `MgrasReset`, `mgras_init.o` of the 6.5.22
and 6.5.30 IP27 and IP30 archives; the disassembly of the routine is identical across the two releases).** For widget
`w` (8 to 15, so `w & 7` is the port index) the store is one 32-bit word at `base + 0x40 * (w & 7) + 0x134`: the slot
`0x130 + 0x40 * (w - 8)` plus 4. `base` is the constant `0x9000000010000000` on IP30, and on IP27 the constant
`0x92000000e0000000` plus the node number, which the routine takes from bits 39:32 of the board's own address. The
order is: load link control (`+0x10c`), store the value 1 at `+0x134` in the delay slot of the call that waits 1000
microseconds, restore link control; there is no status poll. The kernel's `xbow_reset_link` (IP27 `unix`
`0xc00000000006eefc`, re-read) forms the same address from the port's register pointer, stores 0 and polls status
bit 31 before it restores control. So for a big-endian 32-bit access the offset is confirmed: slot `0x130` family, at
`+4`, value not decoded (0 and 1 both shipped).

**A little-endian host (inferred; nothing shipped runs one).** Every shipped access to a Crossbow register is a
big-endian 32-bit store or load at slot + 4. For a little-endian processor the lane is not read anywhere. Two
software expectation rules bear on it: Crosstalk data-section numbering does not depend on endianness (Bridge ASIC
Specification 4.0, section 7.2, printed p. 87), and on a processor bus the byte lane of a sub-doubleword request
follows the address modulo 8 and the endian mode (NEC VR10000/VR12000 User's Manual, p. 126; the R10000 manual is not
held, so this is inferred for the R10000). Together they put a little-endian 32-bit store at slot + 0, not slot + 4, in
the register's data half (bits 31:0) with the value's bits unchanged, so no byte reversal of the value; a
little-endian store at slot + 4 would reach bits 63:32 and the specification calls any access other than the
doubleword form with byte enables 0x0f a register access error. Whether the node controller does anything else for a
little-endian R10000 is **unknown**. Because the value is not decoded, writing 0 (what the kernel and the three PROM
routines write) makes the question of its byte order moot.

**A rule hidden in the V12 path (software expectation as code, inferred as meaning).** `odsyLowLevelReset` in the IP30
kernel and the IP30 PROM's copy of it (`0xbfc48dec`) both test the Crossbow's revision code (identification
bits 31:28) against 4. For code 5 and above they pulse the board's own reset register (`+0x100c` = 0x200, wait,
clear) and write **no** link reset. For codes up to 4 they pulse it with 0x16d and then link-reset the port.
Around either pulse they clear the port's link-control interrupt enables and restore them afterwards, which
reads as masking the error reports the board reset would cause on the link (inferred). On code 5 the PROM
also clears one bit, numbered by the board's port minus 8, in the fence words (from Crossbow `+0x7c`) of widget 0 and of the other
live ports (software expectation, disassembly of `0xbfc48dec`); the purpose is unknown, and whether it is the bit 3 the Octane2
measurement shows cleared is open (see the fence measurement above).
The IP35 kernel has only the 0x200 form. So on an Octane2 (code 5 measured) the shipped V12 reset path does not use
the link reset at all; the board register does the work.

**What the widget sees (unknown).** No held source states it.

- Crossbow side, specification statements, compared only: the write resets the local and remote LLP circuitry,
  forces mode arbitration, clears the port's link controller, and leaves other ports alone; a link reset is
  contained to the port, unlike a warm reset, which resets the whole Crossbow (sections 3.3.7 and 4.5). Link
  control bit 24 (force eight-bit) is "not reset by a link reset" (section 3.3.2); this answers the question
  above about bit 24 for the specified part.
- The widget side is left to the Crosstalk specification, which is not held. The Crossbow specification is also
  inconsistent: section 4.5 says a Crossbow-initiated port reset sends a warm-reset pattern, set by a "Link
  Reset bit in the Link Control register", and the register list has no such bit; section 3.3.7 says it asserts
  the remote link-reset signal. Which pattern a widget receives from a write to `+0x34` is unresolved.
- Whether "link reset" is a full reset of the widget's internal logic is therefore unknown. Software evidence,
  all about the widget's generic Crosstalk registers: the kernel reads the V12's widget control word before each
  step that resets its link and rewrites it afterwards from the widget number (`odsyReset`, final value
  `id | 0x4200`, then a 100 ms wait); the InfiniteReality driver rewrites widget control, both interrupt
  destination words, the three interrupt vectors, the request time-out, the error status and the FIFO water
  marks after `xwidget_gfx_reset`; the IP30 GIO bridge object saves and restores its widget control and LLP
  configuration. Inferred: a link reset clears the widget's Crosstalk interface registers, at least on the
  parts these drivers serve. Against a full reset: the InfiniteReality recovery path does not re-run its map RAM
  initialisation (inferred expectation that map RAM survives), and the V12's reset-path code treats the link
  reset as separate from its own board reset.

**Do drivers or PROMs rely on it to reset the board (software expectation as code order, inferred as intent).** None
skips its own board reset after a link reset. IMPACT initialises board registers after it; InfiniteReality
pulses its host-interface reset register in the attach and credit-recovery paths, separately from
`kona_reset_adaptor`; the V12 pulses `+0x100c` before it (older Crossbows) or instead of it (code 5 and above).
No shipped path reads a board status afterwards to confirm that the link reset cleared board state, and none
depends on it clearing graphics-engine, microcode or FIFO state. Boards that are not link-reset at all on some
path (V12 on code 5 and above, V12 on IP35, every non-Bridge widget under the IP27 PROM, everything under the
IP35 PROM) still initialise there, so software does not need the link reset for those boards (inferred: the
paths exist and were read, not run). Whether stale board state survives a link reset when the board's own reset
is skipped is not tested by any shipped path, so software evidence cannot answer it.

**Settling the unknowns.** Widget behaviour: the Crosstalk interface specification (not held), or a
logic-analyser capture of a write to `+0x34` against a widget with a known register state, or a read-only
register comparison (widget control, interrupt destination, request time-out) before and after a link reset on
the user's Octane2 or Origin 350, behind a proposal under the physical-test rule. Pattern type: the same
capture, or a second published Crossbow revision. Reset-path timing: the polling bound above.

### Training and timing

What the hardware does between reset release and alive is **unknown to software
evidence**. The only timing bounds in shipped software are the polling limits above
(about a millisecond) and the 100 microsecond Bridge wait. The handshake, the retry rule
for declaring a link dead, and the width of a link-reset pulse are not established here.
Test: a logic-analyser capture of a link reset on an Octane, or a published errata sheet
giving the training time.

### Warm reset on a Crossbow, and what the code-5 fences change

A warm reset received on any link is, in the specification's words, a power-on reset of all core logic for all intents; the Crossbow forwards it by asserting a send-warm-reset on every link's transmitter, the originating link included, and each link layer ignores further reset patterns for 1024 cycles after the first, which breaks the loops the propagation would make (reset chapter, printed pp. 132 to 133). The core clock is the 100 MHz one (p. 99), but the reset chapter does not say which clock the 1024 cycles count, so 10.24 microseconds is a derived figure: inferred. The specification gives the quiet window to each link layer; whether one window covers the whole chip is not stated. A link reset, by contrast, resets only its own port (same pages).

Revision code 5 and later add one fence register per destination (widget 0 and links 8 to F). The XBridge specification rev 0.5 describes each fence as the set of source ports a destination accepts a warm reset from (printed pp. 27, 57, 81 and 82), notes that earlier versions "simply propagated" a warm reset to every link, and gives the dual-host example of fencing link F so only link B's resets reach it. From that text, inferred (not measured on a Crossbow): for a warm reset arriving from port P, widget 0's fence alone decides whether the core resets, and each link's own fence alone decides whether that link transmits a reset, independently of each other and of widget 0's. The IP30 PROM's own programming is consistent with it (software expectation, disassembly of the board reset routine at `0xbfc48dec`): it clears the bit numbered by the board's port in widget 0's fence and in the other live links' fences, leaves that link's own fence alone, and then has the board reset itself, which reaches the board only if links decide independently. Which port number it clears on a given Octane2 is open (see the fence measurement above). No boot has observed a widget originating a warm reset on a code-5 chip, so the rule remains a reading of the specification.

Open, with the evidence both ways. The XBridge change list says the fences "are reset only by power on reset" (p. 27) while the reset chapter calls an accepted warm reset a power-on reset of the core (p. 122 in the XBridge specification, p. 133 in the Crossbow's): whether the fences keep their programmed values across an accepted warm reset is unknown, with the dual-host purpose (a second host's reset must not erase the first's fences) arguing that they do. The Octane2 read above shows the fences exist and hold a programmed value; it does not show what an accepted warm reset does to them. The lock is not mentioned by the change list; the same dual-host rationale would seem to apply to it, yet nothing read states that it survives, and the XBridge's own equivalent is cleared on every reset. Whether a link controller's own registers survive a core reset is unknown for both parts. The same warm reset sends no interrupt-off packet in either specification's reset text, so whether a Hub keeps a pending bit that a Crossbow had asserted before the reset is the specification's silence, not an observation. Would be settled by a warm reset on a two-host XBridge or code-5 Crossbow system with an interrupt outstanding, followed by fence, lock and core register reads and a read of the Hub's pending bank.

Open, in the Crossbow specification itself: the architectural reset chapter (printed pp. 132 to 133) calls the software action a Link Control bit and describes a warm-reset transmission, while the programmer-visible table (link reset, p. 84) and the machine register table describe a separate write-only Link Reset register and a link reset. The latter two agree on the public interface. The internal signal discrepancy remains open (unknown; a corrected specification or a register trace on a real Crossbow would settle it). It is not evidence for a whole-switch warm reset on a per-link register write.

Revision codes 1 to 4: the register block `0x78` to `0xf8` is reserved in the rev 12.0 specification and the XBridge text says earlier versions simply propagated every warm reset to all links; both support, without proving, that the fences and lock are absent below code 5. A fence-block access on such a chip is a register access error per the specification (reserved address).

### Which widget sits behind which port

Software expectation where marked; a mapping rule is not stated anywhere read.

- **Octane, Octane2**: link 8 is HEART (public Linux IP30 file: "HEART is always 8");
  link 15 is the on-board BaseIO Bridge ("always 15"); the four XIO option quadrants are
  links 9, 10, 11 and 12 (SGI Octane PCI Module Installation Guide 007-3547-001, Figure
  3-1, printed p67, labels the rear quadrants A, B, C, D as widgets 12, 11, 9, 10); the
  PCI cage is widget 13 in public captures; widget 14 is empty in the captures read.
  OpenBSD's Octane probe order is `8, f, 9, a, b, c, d, e`. Software expectation.
- **Origin 2000, Onyx2 (midplane Crossbow)**: hubs on links 9 and A (the IP27 PROM
  prints "Found hub on xbow link 9" and "link 10" in SGI's own diagnostic roadmap
  appendix, 108-0164-002, PDF pp47-50); everything else, links 8 and B to F, is XIO.
  BaseIO has been seen as widget 8 and as widget 15 in public `hinv`, with other boards at
  11, 12, 13, 14. No rule ties an XIO slot (io1..io12) to a link. Software expectation for hubs on 9
  and A (from the SGI transcript; that the IP27 PROM itself prints those strings was not
  checked in the image); the slot-to-link rule is **unknown**; test: `hinv -v` with a known board in each
  of the twelve slots of one module, noting which Crossbow's links appear.
  The Linux IP27 code treats an enabled link flagged "hub" as host and flagged "I/O" as a
  bridge to probe, from the system's configuration records (type 4, one per Crossbow, with
  sixteen port records; midplane board type `KLTYPE_MIDPLANE8`, I/O-brick Crossbow board
  type `KLTYPE_PBRICK_XBOW` in Linux).
  Software expectation.
- **Origin 200 GIGAchannel**: Crossbow link A to the Hub, link 9 to the IP29 Bridge, link
  8 to the cabinet Bridge, B to F optional. Taken from the repo's own datasheet only; no
  independent source was found, so inferred (the physical A/B cable per link is
  **unknown**).
  Software positions and physical numbering, as one earlier record gives them: link A to the attached module's Hub, link 9 to its IP29 Bridge (software position `io1`), link 8 to the cabinet Bridge (`io7`), links B to F to optional positions `io2` to `io6`, and the expansion cabinet's slots 11 to 15 as a set. Inferred (single source, a reviewed configuration of the Origin 200 expansion; no independent document). Two logical-to-physical bindings are not established and no source states them: which of the two required physical XIO cables (the manuals require A-to-A and B-to-B cabling) carries logical link A and which link 9, and which cabinet slot from 11 to 15 maps to each of links B to F and positions `io2` to `io6`. Unknown; would be settled by a GIGAchannel backplane schematic, a continuity measurement from each labelled XIO connector to its Crossbow link, or a firmware inventory tied to physical cabinet slots.
- **Origin 300 and Fuel**: Bedrock on link `0xa`; Xbridge bus sections at widgets 14 and
  15; the VPro graphics widget on Fuel is 13 in the captures. Established.
- **Origin 350, Tezro**: Bedrock link `0xa`; PICs on links `0xb` and `0xf`. Inferred; see
  the PXBOW caveat on port `0xb`.
- OpenBSD's per-brick probe orders (I-brick `f e 8 9 a b c d`, P-brick
  `9 8 f e c d a b`, X-brick `8 9 c d a b e f`, base I/O `f 8 9 a b c d e`) show the order
  software prefers, not the wiring.

### Which Hub is master for a Bridge behind a shared Crossbow

On a two-node deskside both node boards are Hub ports (widgets 9 and A) of one Crossbow, so any I/O Bridge on it is reachable through the crossbar from either Hub. What differs per Bridge is the Hub it is told to send to, and that is software programming, not a Hub property.

- Linux (v6.12 `pci-xtalk-bridge.c`, `ip27-xtalk.c`; established, public source) writes the Bridge's interrupt-destination upper word (`b_wid_int_upper`) as the high half of the interrupt address ORed with `masterwid << 16`, the lower word (`b_wid_int_lower`) with the low 32 bits, and the direct-map register (`b_dir_map`) with `masterwid << 20`, where `masterwid` is the Crossbow port of the Hub that arbitrated itself master. The interrupt address is built as bit 47 plus `0x0180_0000` plus the processor interface's pending-modify offset; the values `0x8000` and `0x0180_0090` in the upper and lower halves follow from those expressions and are not literals in the source.
- Linux's `xbow_probe` scans the Crossbow's port records from widget 8 upward and takes the first port that is an enabled Hub as master (the opposite end only if the `WIDGET_A` option is defined; the file does not define it), and returns without probing any I/O widget on every other node. On the deskside that makes the Hub at widget 9 the owner, matching a real capture's global master. That IRIX 6.5.30 makes the same choice is inferred: its volunteer routines were not disassembled.
- The IP27 PROM (software expectation, disassembly): every node's PROM walks the Crossbow widgets through its own Hub (`0x1fc40be0` to `0x1fc40c88`) and builds its own configuration records, printing "Local Master IO6 is on widget N" for the widget its node regards as master and "Non-Master IO6 found on widget N" for any other (text at `0x1fc6b7c0` and `0x1fc6b7f0`, classifying routine `0x1fc3f1a8`). The BaseIO PROM load (`0x1fc47ca0` to `0x1fc48230`) finds the board through the configuration record, using the halfword at `+0x20` of that record as the node field of the access, so the access can be to a remote node.

So widget F is present in the second node's Crossbow view (the crossbar does not hide it) but owned for DMA and interrupts by one Hub, the master's. The second node's PROM walks the widget and expects to read its identity, so making it unreachable from the second Hub is wrong. Unknown: which node the second node's PROM classifies as local master for widget F, and whether the stock PROM runs local-I/O diagnostics on a non-master node for a widget it prints as "Non-Master"; would be settled by a console trace of the "Local Master IO6" and "Non-Master IO6" lines on the second node of a real two-node deskside. A reported hang with widget F visible to both Hubs is consistent with (inferred, not reproduced) the second node's diagnostics treating the Bridge as local and running DMA the Bridge, programmed to the master, cannot deliver to the second node.

### Credits and bandwidth

- Kernel arbitration code: the field for source *s* in a destination link's arbitration
  registers is 5 bits at `8 × (s & 3)`; the routine refuses a grant that would take the
  count to 32 or more or would exceed a per-port budget. The registers are `+0x1c` (upper,
  sources 8 to 11) and `+0x24` (lower, 12 to 15) in the header's +4 convention. Software expectation.
  A 32 or more rejection and a bytes-to-units division by four million (4 MB/s units) are
  the conversion code's. Inferred: the units are 4 MB per second per count.
- The PROM sets the Hub's per-destination credits (bits 15:13 of the Hub I/O interface
  widget control) to 4 when the revision (plus 5 for parts `0xd000` and `0xd100`) is 3 or
  more, else 3. Software expectation, IP35 PROM 6.210 (comparison re-read in the listing); the Crossbow link control's own
  widget-credit field is separate.
- The shipped headers define a default credit of 4 for the generic case and a different
  value for the SN0 case, the latter carrying a note by its authors that it is expected to
  change. Software expectation as header content; which value reaches hardware on which machine is
  unknown.

## 7. Open questions with discriminating tests

| Question | Test |
|---|---|
| Does PXBOW have all eight link sets, the fences and the lock? | PROM-monitor dump of widget 0 on an Origin 350 over `0x00..0x2ff`, noting which decode and which raise a register-access error |
| Is part `0xd000` or `0xd100` at widget 0 of a Tezro? | PROM monitor read of the identification word at offset 4 |
| Does the Xbridge's crossbar section carry all eight link sets? | Read links 8 to 13 on an Origin 300 |
| Power-on fence value | Read the fences from a PROM monitor before the PROM clears any bit, i.e. on a halted early boot, or from the PROM image's earliest write |
| Fence and lock behaviour across a warm reset, lock acquire and release | Write and read back the lock and one fence on a code-5 Crossbow, then trigger a warm reset from a second host or Hub and re-read |
| What link status bit 2 reports | Provoke a request to a legal but dead destination and read the status |
| Training time and handshake predicate | Logic-analyser capture; or a published errata |
| Which physical connector is which link | Midplane continuity |
| Which SGI part number the Crossbow, Xbridge and PIC chips carry | Octane, Origin 300 and Origin 350 service parts lists |
| Vector number chosen for the Crossbow error interrupt | The interrupt allocation in the Hub and HEART drivers; not in `xbow.o` |
| What a refused register write leaves in the error address and command registers | Deliberate bad write then a read of `0x10`, `0x18`, `0x40` on a real Octane |

## Sources

- Shipped IRIX 6.5.30: the `xbow.o` and `xswitch.o` objects of the IP27, IP30 and IP35 boot
  directories; the IP35 kernel object; the installed crossbar and system configuration
  headers; the IP27, IP30 and IP35 PROM images and the I/O-board PROM (routines at the
  addresses given).
- Linux: `arch/ia64/sn/include/xtalk/xbow.h`, `arch/mips/sgi-ip27/ip27-xtalk.c`,
  `arch/mips/sgi-ip30/ip30-xtalk.c`, `arch/mips/sgi-ip35/ip35-xtalk.c`,
  `arch/mips/include/asm/sn/klconfig.h`.
- OpenBSD sgi: `sys/arch/sgi/xbow/xbow.c`, `xbow.h`, `xbowdevs`, and the `xbow(4)` manual
  page.
- SGI manuals: Origin and Onyx2 Theory of Operations 007-3439-002 (printed pp9, 17, 53-54,
  73, 75-79, 84-85); Octane PCI Module Installation Guide 007-3547-001 p67; IX-brick
  007-4377-001 p67; Origin 300 007-4365-002 p10; Origin 2000 and Onyx2 diagnostic roadmap
  108-0164-002 (PDF pp47-50, the power-on transcript).
- OpenBSD `sys/arch/sgi/xbow/xbridge.c` (header comment on which chip each machine
  generation uses); the repo's L1 controller datasheet (I-brick and V-brick widget 0).
- Captures: public `hinv -v` outputs and PROM transcripts of Octane, Origin 2000, Origin
  300, Fuel, Origin 350, Onyx 350 and Tezro systems, and one PROM Command Monitor session
  on an Octane2 (2026-10-02), described by counts, not reproduced.

## Corrections (2026-11-10)

An independent check found problems; each was re-verified against the primary source.

- Confirmed: the machine table put every Origin 3000 I/O brick under the PIC. The Origin
  300/3000 generation (I-brick, V-brick) uses the Xbridge; only the IX/PX-class bricks and
  the Origin 350/3500 generation are PIC. Split the row.
- Confirmed: the code 5 label conflict is closed, not unknown. The IP30 PROM prints 1.4 for
  code 5 because its comparison is off by one against the kernel table. Rewritten as
  established; the matching open question removed.
- Confirmed: XXBOW's Xbridge-only additions were understated. Added the receive-timeout and
  arbiter-timeout status bits, the matching control interrupt enables, and the watchdog and
  widget-0 timeout counter enables.
- Confirmed: "crossbar section of the Xbridge" is not the shipped header's wording (it says
  only "Xbridge"). Attributed to the public Linux comment and regraded to inferred.
- Confirmed: link auxiliary status 31:24 is a receive error count, not a receive retry
  count (the specification's own table label says retry; its bit 7 overflow flag says error).
- Confirmed: the fence and lock block is Xbridge-only in the headers. No longer called
  common to all three parts; for the Crossbow the Octane2 measurement is the only evidence.
  Also noted that the "graphics port's bit" explanation of fence bit 3 is unconfirmed.
- Confirmed: removed internal routine, macro and string names taken from IRIX binaries and
  headers, quoted header comments, and PROM message strings; the facts are restated in
  prose.
- Confirmed: removed all content taken from the proprietary Crossbow ASIC Specification
  (reset values, training handshake, errata remarks, the "Crossbow 2.0" statement). The
  reset-value section now lists only measured or software-observed values.
- Unchecked items followed up: the Tezro/Origin 350 port `0xb` PIC claim, the Origin 200
  GIGAchannel link map and the master/slave Crossbow claim are regraded to inferred; the
  Hub credit comparison and the IP27 PROM hub-link strings are flagged as not re-checked.
