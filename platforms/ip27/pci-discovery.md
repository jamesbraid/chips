# PCI discovery and the Origin 200 device-number map

Status: imported from published sources, not independently reviewed. Labels follow [AGENTS.md](../../AGENTS.md).
The device-number map rests on the owner's guide and public `hinv` listings. The guest-slot behaviour is
**established** for the IRIX 6.5.7m public source (`irix-657m-src`: the kernel PCI Bridge driver, the SN kernel I/O-graph code).
The shipped 6.5.30 IP27 kernel object's Origin 200 base-I/O routine (`sn00_vmc`) marks the same 2-with-3 pairing
([Bridge README](../../devices/bridge/README.md#routines-in-the-ip27-io6o-pciioxo-and-xbridgeo-builds), read in the object: software expectation). That the 6.5.22 and 6.5.30
Bridge driver, which carries the skip under the name `pcibr_slot_guest_info_init`, skips the guest the same way is
**inferred**: those objects were not read against the source.

This page holds no register contract. The Bridge registers are in [bridge-family.md](../../devices/bridge/family.md) and
the configuration-space addressing the kernel uses is in [bridge-pci-driver-windows.md](../../software/kernel/bridge-pci-driver-windows.md)
and [ip27-kernel-bridge-routines.md](../../software/kernel/ip27/bridge-routines.md). The Origin 200 has no BaseIO card: its
base I/O sits on the integrated system board, which [baseio.md](../../devices/baseio/README.md) does not cover.

The Origin 200 Bridge is the rev 4 Bridge at widget 8 ([bridge-family.md](../../devices/bridge/family.md)). A device placed
at a PCI device number that IRIX never probes is invisible to the guest, so the device-number map below matters
for any card or on-board part.

## Device-number map

| PCI device | Role | Evidence | Grade |
|---|---|---|---|
| 0 | On-board QLogic SCSI adapter (`1077:1020`) | Listings of the on-board QLogic at PCI slots 0 and 1 [5][6][7] | observed |
| 1 | On-board QLogic SCSI adapter (`1077:1020`) | Same listings [5][6][7] | observed |
| 2 | Integrated IOC3 (Ethernet, serial, parallel, keyboard and mouse, real-time clock, one-wire identity) | IRIX `hinv` path `xtalk/8/pci/2` [6]; the sub-device list is from the kernel reading in [8] | observed (IOC3 at 2); inferred (sub-device list) |
| 3 | Guest half of the dual-slot pairing with device 2. Skipped before any configuration read, given a bare placeholder record and no driver | IRIX 6.5.7m source (`sn00_vmc` in the SN kernel I/O-graph code and `pcibr_attach` in the kernel PCI Bridge driver); reading [8] | established (6.5.7m source); the 6.5.30 kernel object marks the same pairing (software expectation); the skip in later builds inferred |
| 4 | Not a chassis slot. Whether anything answers here is not known | The owner's guide lists slots 5, 6 and 7 only [1]; no listing shows a device at 4 | unknown |
| 5 | Option slot, chassis label 5 | Guide: "provide PCI IDs 5, 6, and 7" [1]; a card at `pci id 5` in a PROM listing [2] | established (the label); inferred (that the chassis label is the PCI ID) |
| 6 | Option slot, middle chassis slot | Guide [1]; a card in the middle slot reported at PCI slot 6 [3][4]; a card at device 6 [5] | established (the label); observed (the chassis position) |
| 7 | Option slot, chassis label 7 | Guide [1]; a card at `pci id 7` in a PROM listing [2] | established (the label); inferred (that the chassis label is the PCI ID) |

Consequences:

- The option slots are devices 5, 6 and 7. Devices 0 to 2 are base I/O.
- Device 3 is not an option slot. A card placed there is skipped by the kernel before its configuration space is
  read (see the next section), so it does not attach, whatever it is.
- Device 4 has no chassis slot. The kernel's walk would probe it, and a card there would attach if it answered.
  No listing shows any device at 4, and no source says what, if anything, is wired there. **Unknown.**

The step from the number IRIX prints (`pci id`, PCI slot, or the `pci/N` hardware-graph name) to the Bridge's
IDSEL line is **inferred** to be the identity. No capture prints the IDSEL itself. The numbers are consistent
across every listing that was checked.

For the chassis labels of 5 and 7, the tie between label and device number is the guide's own numbering. One
PROM listing calls a card "SLOT 5" and shows it at `pci id 5`, but that number may be the PROM's count rather
than the chassis count. Only the middle slot's position is tied to a device number by a listing with a stated
chassis position [3][4].

## How IRIX walks the bus

The Bridge attach routine enumerates the bus itself. It does not take its device list from firmware. It visits
device numbers 0 to 7, the range the IP27 and IP30 kernels use for these Bridge parts
([ip27-kernel-bridge-routines.md](../../software/kernel/ip27/bridge-routines.md)). For each device number it does three things,
in order:

1. **Guest skip.** If the platform has marked the device number as a dual-slot guest, it skips the device and
   reads no configuration word. This is the only skip before a read. **Inferred** (kernel reading [8]).
2. **Presence probe.** It reads the vendor and device word through a bus-error-trapping access. Before that read
   it masks the Bridge's PCI master-timeout interrupt and clears any pending PCI error, so an empty slot cannot
   fault the machine or raise a fatal interrupt. A trapped bus error means empty. **Inferred** (kernel reading
   [8]); the trapped-error path is also in the IP35 probe notes ([platforms/ip35/ip35-boot-probe-registers.md](../ip35/ip35-boot-probe-registers.md)).
3. **Empty-slot check.** If the read completed and the vendor field is all ones, the slot is empty. The
   absent-function rule (vendor halfword `0xffff`) is established in [bridge-pci-driver-windows.md](../../software/kernel/bridge-pci-driver-windows.md).

Because the probe accepts either a trapped bus error or an all-ones vendor value as empty, a Bridge model can
represent an empty slot either way. Returning all ones without raising a master abort is enough for the walk to
skip the slot cleanly. **Software expectation, so inferred**: this follows from what the kernel accepts, not
from a Bridge specification.

**The guest-slot skip is the kernel's alone, not the PROM's** (**software expectation**: observed in a boot trace of the two
phases on an emulated Origin 200, PROM 6.156 and IRIX; the PROM side is firmware behaviour seen through a model, not read on a
real machine). The firmware enumerates the bus first and is topology-blind: in its vendor-ID pass and its class-code pass it
reads every device number, the guest device number included, and finds the guest slot empty exactly as it finds an unpopulated
slot. The dual-slot knowledge lives in the kernel's platform code, so the skip before any read happens only at the kernel's
Bridge attach. In the same trace the kernel's deep enumeration pass issues zero configuration accesses to the guest device
number where an empty neighbour still receives one. That the IP27 PROM treats every device number alike is not read from its
disassembly here: the PROM's own PCI pass has not been read for this page (**unknown** for the code path; settled by reading
that pass).

**Multifunction probing** (**established**, IRIX 6.5.7 Bridge driver): after a device number survives the three steps the driver
reads the header type; if bit 7 (`0x80`, multifunction) is set it probes functions 1 to 7 as well and records one device-info
entry per function that answered, otherwise it records function 0 only. A guest slot (the one flagged `has_host`) is skipped before this
loop; the host slot is probed normally. The Origin 200's base and option devices are single-function, so
the path is not exercised on that machine.

### Base address registers: no special case for BAR 3

Question this answers: does the IRIX 6.5 IP27 path assign BAR 3 differently from IP30 (the Octane)? Searched as: BAR 3, XT-FC-2P, base address register placement.

In the IRIX 6.5.7m source the kernel's Bridge driver has one BAR-placement routine for both platforms. It has no per-BAR rule and nothing that singles out BAR 3. **Established** for 6.5.7m; the 6.5.21 and later kernel objects were not read against it, so the same claim there is **inferred**. What it does:

- It accepts a BAR the firmware already placed only if the card's command register has the matching decode bit set. It takes the BAR's size as the lowest set bit of the address bits, and skips a BAR whose base is not below that size (an unassigned BAR reads back small, so it counts as unplaced).
- Anything unplaced is carved from three free lists: I/O `0x4` to `0xFFFFFFFF`, low memory `0x10` to `0x1FFFFF`, high memory `0x200000` to `0x3FFFFFFF`.

So any difference between an Origin and an Octane for the same card comes from the firmware's starting state, not from kernel code. The IP30 PROM places BARs 0 up to the first one that reads back size zero, so a card whose BAR 1 is absent keeps BAR 3 unassigned ([IP30 PROM PCI assignment](../ip30/prom-pci-assignment.md)). That the Origin PROM leaves a card's BARs unassigned is **inferred** from the kernel handling above; the IP27 PROM's own PCI pass was not read for this. **Unknown**: whether the 6.5.21 kernel keeps separate pools per platform; a read of that kernel's allocator would settle it.

### Guest placeholders

After the probe walk the kernel creates a bare device record for each device number that produced no information.
A guest slot gets one too. That record has no vendor ID and no device ID. It is linked to its host device number
by host and guest graph edges. Its configuration space is never read, and no driver binds to it. **Established** for
the 6.5.7m source (`pcibr_attach`: the probe, the address-space assignment and the device-attach loops each `continue`
past a slot whose `has_host` flag is set, before any configuration read; a later loop builds the bare record for every
slot that has none, with no-function, no-vendor and no-device values, and adds the host and guest edges only for slots that have a host).
**Inferred** for the shipped 6.5.22 and 6.5.30 builds.

### Origin 200 platform marking

When the platform setup recognises the base I/O as an Origin 200 I/O board, it marks device 3 as the guest of
device 2. It also declares the IOC3's sub-functions on device 2. This is the only dual-slot marking the Origin
200 platform code makes. **Established** for the 6.5.7m source: the Origin 200 base-I/O set-up routine (`sn00_vmc`,
which also registers the inventory entry for the Origin 200 I/O board) calls the Bridge hint routine for
dual slots with host 2 and guest 3, then the sub-device hint for device 2 (Ethernet, serial, keyboard and mouse,
real-time, parallel, one-wire and generic functions), fixes the response-buffer allocation and installs a response-buffer
callback. The Bridge driver turns the hint into the per-slot host record at attach.
Read in the shipped 6.5.30 kernel object too: its `sn00_vmc` calls the dual-slot hint for device 2 with slot 3
(software expectation, [Bridge README](../../devices/bridge/README.md#routines-in-the-ip27-io6o-pciioxo-and-xbridgeo-builds)). **Inferred** for the shipped 6.5.22 kernel and for
the 6.5.30 Bridge driver's use of the hint (the guest-information routine named in
[ip27-kernel-bridge-routines.md](../../software/kernel/ip27/bridge-routines.md) and
[ip30-kernel-bridge-routines.md](../../software/kernel/ip30/bridge-routines.md) is the same mechanism under another name).

The same 6.5.7m source marks the other base-I/O boards the same way: the IP30 (Octane) base I/O pairs host 2 with
guest 4 (the IP30 kernel board code), the Origin 2000 base I/O board pairs host 2 with guest 4
(the kernel IO6 driver), and the four-Ethernet board pairs hosts 0 to 3 with guests 4 to 7 (the kernel MENET driver).
The Origin 200 pairing is therefore 2 with 3, not 2 with 4; an emulated Origin 200 must not borrow the other boards' guest slot.

The reason for the pairing is stated in the Bridge driver's private header (the PCI Bridge driver's private header): an IOC3 can make use of more than one
request, grant and interrupt line set, the slot whose IDSEL the device answers is the host, and the slot numbers whose bits
it takes are the guests. The IP30 hint comment says the same for slot 4 (request, grant and the INTA line). **Established**
(source text). Which physical Origin 200 board traces carry the stolen lines is not given: **unknown**.
Release invariance of the marking: two 6.5.x releases show it, the 6.5.7m source and the shipped 6.5.30 kernel object
(`sn00_vmc`, read in the object), so it is not a single-release reading. The 6.5.22 object was not read. The 6.5.7m source
cannot count as its own second release, and the earlier wording that it did is withdrawn.

On the real board the host and guest slot numbers are taken to share one Bridge slot's request, grant and interrupt lines
(**inferred** from the driver header's explanation; the datasheet's wording "on the real board those two share one Bridge
slot's lines" states the inference as fact, and the board traces are not held). The host/guest arbitration and read-response-buffer
accounting the pairing manages are Bridge-internal behaviour, owned by [Bridge family](../../devices/bridge/family.md), and
are not needed to explain discovery.

## Interrupt levels on a carrier Bridge: what is fixed and what depends on probe order

The XIO PCI carrier (board type `0x26`) adds a Bridge as PCI bus 1 behind its own Crosstalk widget. A guest that drives it has to match four things; the first three come from pages that read the code, the
last is the part no held source fixes.

| Item | Answer | Rating |
|---|---|---|
| Pin to slot | INTA and INTC go to slot `n`, INTB and INTD to slot `n ^ 4`; the Bridge pin registers are at `0x130 + 8n`, enable `0x108`, mode `0x118`, device-to-pin map `0x120` | established ([Bridge family](../../devices/bridge/family.md), "Interrupt delivery as Crosstalk writes") |
| What leaves the Bridge | a Crosstalk write to the target Hub's interrupt-modify register (processor-interface offset `0x90`), data = the vector (bits 7:0) with bit 8 = 1 for a set; the vector is the Hub level. IRIX turns the Bridge's clear packets off, so each assertion of a pin sends one set and the Hub's dispatcher clears the pending bit ([interrupt delivery](../../devices/hub/interrupt-delivery.md)) | established for the registers and the IRIX mode-register store; the set bit in the packet is from the Bridge specification, rev 4.0, chapter 11 |
| Levels the allocator may give | 0 to 127 per processor. Hardwired: 0 to 9, 103 to 106, 121 to 127. A request with no wanted level takes the first free record of one block (0 to 63, or 64 to 127 when flag bit 2 is set), and the processor with the smaller connected count, a tie going to slice B | established for the search, [Hub](../../devices/hub/README.md) "Interrupts to the processor" |
| Which block a carrier pin requests | the **first block (levels 0 to 63)** for every ordinary PCI pin. The block is chosen by one descriptor flag, bit 0, "this interrupt is an error interrupt"; the flag the binary tests at `0xc000000000078564` (`pcibr_intr_alloc` at `unix.IP27` `0xc000000000078480`, descriptor read at `0xc00000000007855c`) is bit 2, the "handler is not threaded" flag, which decides whether the handler runs in an interrupt thread and not which block. Only the Bridge's own error interrupt sets the error flag (the Bridge attach code duplicates its descriptor and ORs the flag in before allocating that one interrupt). A pin's descriptor lacks it, so it reserves in block 0, threaded unless the no-thread flag is set | established (IRIX 6.5.7m source, `pcibr_intr_alloc`, the Bridge attach code, `hub_intr_alloc`, `intr_heuristic`) |
| Which level a given carrier pin gets | the first free level of block 0 at the time of the request: 10 on a processor holding only the hardwired set, then 11, 12 and so on in the order drivers connect. Pins sharing a Bridge input share one level. The Bridge's own error interrupt and the Hub's I/O-error interrupt take the first free level of block 1, 64 for whichever allocates first and 65 for the other | established as the rule; the worked numbers hold only while no other driver connected first |
| Which processor takes it | the master node of the device (the Hub the Bridge hangs off), the processor with the smaller connected count, slice B on a tie; a node that cannot take it hands the search to its nearest neighbours | established (IRIX 6.5.7m source, `intr_heuristic`, `intr_cpu_choose`) |

INTB routing and levels are summarised, with the take-and-clear behaviour, in [Hub interrupt delivery](../../devices/hub/interrupt-delivery.md). The INTB route is the same on every carrier: INTB and INTD of device `n` reach Bridge input `n ^ 4`, INTA and INTC reach input `n` (`pcibr_intr_bits`, `unix.IP27` `0xc000000000078108`, read in full and identical to the IP30 kernel's copy). Which carrier board traces connect a slot's
INTB to that input is **unknown**: no carrier schematic is held.

Any free level works for a guest, provided the three places agree: the vector in the pin register (`0x130 + 8n`), the target node and processor in the Bridge's interrupt-address registers, and the
mask bit set in that processor's interrupt mask for the same level (inferred: nothing in the Bridge or the Hub keys on a level number other than the hardwired ones). IRIX's own numbers depend on the order
in which drivers connect, which the PROM's probe order and the kernel's attach order fix per machine; they are not a constant. Delivery to a carrier on a node other than the interrupt's target also needs the
router routes between the two nodes, which this page does not cover.

Unknown, hardware only. The level numbers a populated Origin 2000 hands out need a read of the processors' interrupt mask words ([Hub](../../devices/hub/README.md), the `PI_INT_MASK` rows at `0xa8` and `0xb0`
for processor A, `0x10` above for B) taken while IRIX runs; the registers are plain read and write and a read has no side effect. Smallest test: read both mask pairs on each processor of one node with
a carrier fitted and with it removed, and compare the set bits.

## Open questions

These are listed in [open questions](../../questions/README.md) with routes:

- Whether the 6.5.22 and 6.5.30 IP27 kernels' guest-information routine and its caller match the 6.5.7m source's
  mechanism (the source settles the mechanism and the 2-with-3 pairing; the 6.5.30 object's marking routine agrees on the
  pairing, but the Bridge driver's skip in the binaries is not checked, and 6.5.22 is not read at all).
- The chassis position of the card at PCI device 5 and 7, which the PROM listing may number differently.
- Whether anything answers at device 4, and what is wired there.

## Sources

Verification note: [1] was re-read in the published guide and matches, including Figure 1-6, which draws the three option slots at the rear of the system labelled 7, 6 and 5. The Usenet posts and forum listings in [2] to [7] were not reachable when this page was checked, so each "observed" grade that rests only on them is unverified until the message is read again.

[1] Origin200 Owner's Guide, 007-3415-003, chapter 1, "PCI Backplane and Expansion Slots", printed page 12
    ("The slots provide PCI IDs 5, 6, and 7") and Figure 1-6, "PCI Backplane and Slot IDs", printed page 13.
    The same sentence is in 007-3415-002. **Established.**

[2] Public Usenet post on comp.sys.sgi.hardware, 2004-07-12, message `<956d16c2.0407120902.7fbb917a@posting.google.com>`:
    a PROM `hinv -v` listing with `pci id` 0, 1, 2, 5, 6 and 7, and an option card at `pci id 5`. **Observed**
    (public hardware listing; the "SLOT 5" label is the poster's and is not a chassis count).

[3] Public Usenet posts on comp.sys.sgi.hardware, 2002, messages `<3D480E52.6070006@yahoo.com>` and
    `<3D184B3F.8090704@yahoo.com>`: a card reported at PCI slot 6. **Observed.**

[4] Public Usenet post on comp.sys.sgi.hardware, 2003-02-09, message `<4406cb19.0302091548.54d8be53@posting.google.com>`:
    a card in the middle chassis slot reported at PCI slot 6. **Observed.** This is the only listing that ties a
    chassis position to a device number.

[5] Public Usenet post on comp.sys.sgi.hardware, 2005, message `<44275a8d$0$9710$6d36acad@titian.nntpserver.com>`:
    on-board QLogic adapters at PCI slots 0 and 1, the IOC3 at 2 and an option card at 6. **Observed.**

[6] Public IRIX `hinv -vm` posted to the nekonomicon forum, 2012-11-27,
    https://nekonomicon.irixnet.org/forum/14/16727211/1.html: QLogic adapters at PCI slots 0 and 1, the IOC3 at
    `xtalk/8/pci/2`. **Observed.**

[7] Public PROM `hinv` posted to the nekonomicon forum, 2015-05-01,
    https://nekonomicon.irixnet.org/forum/14/16729597/1.html: PCI-SCSI at `pci id` 0 and 1, the IOC3 at 2 and an
    option SCSI card at 6. **Observed.**

[8] IRIX software (source not cited), Bridge PCI attach and the Origin 200 platform setup, as a reading of the kernel code. The
    routines are the ones named in [ip27-kernel-bridge-routines.md](../../software/kernel/ip27/bridge-routines.md). No address in a
    chips binary is cited yet. **Inferred** (software expectation, not checked against a chips binary).

[9] Public Usenet posts on comp.sys.sgi.hardware, 1999, messages `<37C80373.3C5272D1@nt.imp.univie.ac.at>` and
    `<7m5t33$17k$1@carroll.library.ucla.edu>`: option SCSI boards at `/hw/module/1/slot/MotherBoard/node/xtalk/8/pci/6`,
    chassis position not stated. **Observed.** (Shows a card at device 6 on the Bridge at widget 8; does not tie it to a
    chassis slot.) Message ids as recorded earlier; not fetched again for this page.
