# Tezro: the TI PCI-to-PCI bridge (104c:ac28) on widget 15, head 0, device 2

Question. What is the bridge, what is behind it, does the PROM configure its secondary bus, and does IRIX ever
enumerate devices behind it? This page extends [tezro-io-topology.md](tezro-io-topology.md) and
[ip35-io9-pci-wiring.md](../../questions/ip35-io9-pci-wiring.md) and repeats nothing they settled.

Method: static reading of the IP35 CPU PROM 6.210 (built Aug 26 2004; payload SHA-256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`)
with the Capstone-based routine reader plus a plain disassembly, including the compressed monitor image nested in it
(gzip stream at payload offset `0x8bbb0`, file offset `0x8cbb0` in `ip35prom.img`, whose payload starts at file offset `0x1000`; file offsets below are in the decompressed ELF); static reading of the IRIX
6.5.30 IP35 object `pciio_ppb.o` (SHA-256 `aadca7cfd050b4f2f8cfc5df59c408bd5cd376e748bb2e191eecce29b7591632`), plus
`pciio.o` and `pcibr.o`; the published inventory captures (five Tezro postings that print widget 15, one Onyx 4,
seven Origin 350 and Onyx 350 postings with an IO9 board line); the Tezro guides 007-4564-001 (tower) and 007-4643-003
(rack); the public TI PCI2050 and PCI2050B data manuals. Nothing was run. Addresses are payload offset plus `0x1fc00000`.

## Answer

1. **The printed "subclass 6" is a printing artefact, not hardware. Established.** The monitor's inventory printer for an
   unrecognised PCI function (nested image, call site at `0xa1590`) loads the config word at offset 8 that the scan stored
   per device, shifts it right by 24, and passes that one value as both "class" and "subclass". Every adapter line in
   the captures obeys this: fourteen distinct line shapes, all with class equal to subclass (class 6 for the bridge and
   for the PLX 9030, 3 for the display, 0xc for the QLogic and LSI parts). So the capture shows base class 6 (bridge)
   and says nothing about the subclass. Nothing in the inventory contradicts both TI manuals (class
   `06:04`). Likewise `ffff_ffff_ac28_104c` in the PROM's configuration
   diagnostic is the ID word read with a sign-extending load (top bit set), not a hardware oddity. Established for the
   printer; that the hardware class code is `060400h` is **inferred** from the TI manuals, since no raw config bytes
   are published.

2. **The PROM never configures or scans behind the bridge. Established for the 6.210 image.**
   - The discovery routine (`0x1fc47fe8`) loops over device numbers 0 to 7 of one head and function 0 to at most 1,
     reads ID (`0x1fc47d44`), config offset 8 (`0x1fc47c98`) and the header-type byte at offset `0xc`
     (`0x1fc47be0`), dispatches on the ID, and sends every ID it does not know to a generic component creator
     (`0x1fc49e48`, call at `0x1fc4820c`); class 3 goes to the display path. There is no case for `0xac28104c` and no
     recursion.
   - Every one of the 14 callers of the config-address builder (`0x1fc47b04`) goes through a builder that has
     fields for widget, head, device and function only. It forms the type-0 window (`+0x20000`, or `+0x820000` for head
     1, plus device << 12 plus function << 8) and has no bus-number field. No `lui 2`/`lui 0x82` plus `0x8000` pair (the
     type-1 window at `+0x28000`, see [bridge](../../devices/bridge/README.md)) exists in the text of either the outer
     image or the nested monitor.
   - The PROM does know the part by ID in one place only: the configuration-space diagnostic (`0x1fc424d4` to
     `0x1fc42d90`, name table at `0x84ad0` to `0x84bb0`) lists it as a bridge by name and checks only its command/status
     and BAR0 reset values and a BAR write-back. It never touches bus numbers.
   Hence the PROM `hinv -v` of a Tezro lists nothing behind the bridge whatever is fitted there. The empty listing is
   not evidence that the secondary bus is empty. This also settles why no capture shows a
   downstream device: the PROM cannot show one.

3. **IRIX does enumerate behind it. Established (kernel object), not observed on a capture.** The 6.5.30 IP35 kernel
   carries a PCI-to-PCI bridge driver (`pciio_ppb.o`; the kernel image's symbol table has `ppb_scan` and
   `ppb_bus_alloc`).
   - The driver's init routine registers it with wildcard vendor and device (`pciio_ppb_init`, call at `0x1b2c`: both arguments -1).
     `pciio_ppb_attach` (`0x1b40`) attaches when config byte `0xb` (class) is 6 and byte `0xa` (subclass) is 0 or 4,
     so a `060400h` device qualifies.
   - `ppb_scan` (`0x0`) holds a semaphore and calls `do_ppb_scan` (`0x2d8`), which allocates a secondary bus number,
     writes primary and secondary bus numbers to config bytes `0x18` and `0x19` and the subordinate number to `0x1a`
     (`0x334`, `0x350`, `0x42c`), adds a hardware-graph vertex named `ppb_<secondary bus>` under the host slot's
     vertex (`0x36c`, `0x37c`; format `ppb_%d`), then reads the vendor ID of each device number on the new
     bus (type-1 addressing, bus in bits 23:16 and device in bits 15:11; `0x458` to `0x47c`) and runs `ppb_device_init`
     for each that answers. Hence behind a bridge the path is `.../pci-x/0/2/ppb_<n>/<slot>`.
   - Bus numbers: `pciio_ppb_init` reserves 0 to 15 and 255, and `ppb_bus_alloc` (`0x1968`) returns the lowest free
     number from a 256-bit map. So the first bridge IRIX attaches gets secondary bus 16 and vertex `ppb_16`, and the
     next one 17. **Inferred** (static read, not executed; the primary-bus input comes from the PCI host's own info).
   - Gate: `ppb_scan` refuses to initialise anything behind a bridge whose host bus is not multi-master (it prints a
     warning naming the host slot and the tunable `pciio_multimaster_override`; `0x23c` to `0x28c`). The PIC bus-info
     routine in `pcibr.o` reports multi-master only for PCI-X mode (see [ioc4](../../devices/ioc4/README.md)). So any
     device found behind the bridge implies head 0 of the IO9 PIC runs in PCI-X mode or the tunable is set.
     **Inferred**; the head's mode is not in any capture.
   - The pcibr object has the matching support: type-1 address and counter accessors (`pcireg_type1_cfg_addr`,
     `pcireg_type1_cntr_*`) and the interrupt route through a bridge (`pciio_ppb_intr_map` in `pciio.o`).

4. **What is behind it on a Tezro. Inferred: the tower's onboard audio function (IC Ensemble ICE1724, 1412:1724).
   Unknown: everything else.** Evidence, all published captures:
   - A device 1412:1724 prints at "PCI slot 2" with a MAD audio line in every Tezro IRIX board list that carries the
     bridge (two in this corpus; the earlier datasheet reports eleven records from the larger archive, which I did not
     re-read). It is at slot 2 every time, so it is fixed hardware rather than a card dropped in a free slot.
   - It cannot be a direct device of head 1, where free slots live: in one list it shares "slot 2" with a TI
     1394 card (head 1 slot 2), and in another a card at hardware-graph path `xtalk/15/pci-x/1/2` (an IOC3
     serial board) is on head 1 slot 2. Two functions cannot hold one device number on one head. It is listed
     directly after head 0's four IO9 entries and before head 1's, which is where a device on a bus behind head 0
     would appear if entries are listed in attach order (that reading of the order is **inferred**, weaker).
   - The tower has the analog audio jacks on its I/O daughtercard (guide 007-4564-001 printed p. 32); the rack
     (007-4643-003 pp. 27, 30) shows audio as an optional card; the rack Tezro captures print no bridge.
   - Onyx 350 inventories print a 1412:1724 at "PCI slot 1" (an option card: the DM8 audio board) with no bridge.
     So the ICE1724 does not imply the bridge in general; it implies it only at slot 2 on the tower.
   - The tower guide's alternative that the bridge's secondary bus carries bus 2's three slots is **contradicted**:
     the capture path `xtalk/15/pci-x/1/2` has no `ppb_` component, and by item 3 a device behind a bridge would.
     The cards in bus 2 sit directly on head 1. (Established for that one path; the other bus 2 slots follow by
     the same driver, inferred.)
   Whether the audio codec or any other chip also hangs off the bridge, how many devices, and their numbers on the
   secondary bus: **unknown**.

5. **Which board carries it. Inferred: the tower's interface board or its I/O daughtercard, not the IO9.**
   - The IO9 part is `030-1771-005` rev A in both Tezro lists that print an IO9 line, and in both Origin 350 lists
     (`030-1771-006` appears only in Onyx 350 lists). Origin 350 lists never show the bridge. The tower's interface
     board is `WS_INT_53` (`030-1881-006` or `-007`); the Origin 350 and Onyx 350 module carries `2U_INT_53`
     (`030-1809-003` or `-006`). The bridge follows the interface-board type in this corpus (both `WS_INT_53`
     systems that have an IRIX adapter list show it, none of the 2U-board systems do); it does not follow the IO9 part.
   - One forum author states that the node board, IO9 and V12 of a deskside Tezro boot in his rack Tezro and Origin 350
     (thread 3613, post of 22 July 2022); no inventory of that is posted. Second-hand, one source.
   - The IO6 and IO8 boards belong to Origin 2000, Onyx2 and Octane-class systems; no Tezro capture carries either.
   Not separable from here: interface board versus daughtercard, and the bridge variant (PCI2050 versus PCI2050B).
   The tower IO9 is a full-length board in bus 1 slot 1 (guide p. 31, p. 38); that the same slot's device 2 select line
   goes to a part on a different board is the inference.

6. **Hot-plug or a second I/O bridge. No evidence for either.** Neither Tezro guide mentions PCI hot-plug or a
   second bridge chip for graphics or USB. PCI2050B has CompactPCI hot-swap registers, which says nothing about this
   board. Graphics is on XIO (widget 12), not behind any PCI bridge. USB on the Tezro is an optional card in the free
   buses (a NEC OHCI function appears on head 1 slot 3). **Unknown** whether any of this changes the answer.

The owner's-guide slot counts that narrow the bridge's position (the tower's bus 1 has no second slot) are in
[tezro-widgets.md](tezro-widgets.md) and [pic-option-connector-map.md](pic-option-connector-map.md).

## Grades in one place

| Claim | Grade |
|---|---|
| Printed "class 6 subclass 6" is the base class printed twice | established (printer) |
| PROM scan covers devices 0 to 7 of each head, type 0 only; no secondary-bus handling | established (6.210) |
| IRIX attaches a PCI-to-PCI bridge driver to 104c:ac28 and enumerates behind it | established (kernel objects); not observed in a capture |
| Hardware-graph name `pci-x/0/2/ppb_<n>`, first `n` = 16 | established (name); inferred (value) |
| Secondary bus holds the tower's ICE1724 | inferred |
| Other devices behind it | unknown |
| Bridge sits on the interface board or daughtercard, not the IO9 | inferred |
| Bridge variant (PCI2050 or PCI2050B), raw class and revision bytes | unknown |
| Head 0 of the IO9 PIC is in PCI-X mode | unknown (implied if item 4 is right) |
| PROM writes no bus number, window or command bit into the bridge (scan path) | established (6.210) |
| Bridge at power-up values when IRIX starts | inferred |
| PROM diagnostic runs on a normal boot | unknown (it only writes BAR0, read-only) |
| IRIX ORs command bits 0 to 2 into the bridge before the bridge driver runs | established (kernel object) |
| IRIX writes bus numbers 18h to 1Ah and the I/O, memory and prefetchable windows | established (kernel object); values unknown |
| Unused windows are written base 0, limit 0, which the part decodes as live | established (driver) with TI decode; effect unknown |
| Secondary latency timer, bridge control left at power-up | inferred |
| INTx rotation `(x + d) mod 4` assumed by IRIX | established (driver); board wiring unknown |

## What the TI manual fixes, and two driver steps not yet recorded

Page numbers are the PCI2050 data manual's printed pages (SCPS053B, 2003 edition in our holdings); each was re-read against the PDF. The two IRIX driver readings at the end were not re-derived.

- **Device number to IDSEL. Established (TI DS Table 3-2, p. 3-4).** Device `n` on the secondary bus is selected by
  asserting `S_AD(16+n)` as IDSEL, for `n` = 0 to 15. Device 2 is `S_AD18`. Which board routes that line is still unknown.
- **Type 1 forwarding. Established (TI DS p. 3-3).** The bridge claims type 1 configuration cycles for bus numbers from
  its secondary to its subordinate number, and converts them to type 0 when the bus number equals its secondary number.
- **Single function. Established (TI DS p. 4-6).** Header type `01h`, so the bridge fills its own device number on the
  parent bus alone; device 2 of IO9 bus 0 cannot hold another function.
- **Class code. Established as a vendor statement (TI DS p. 4-5).** Class `0604h`, programming interface `00h`. This
  supports the `060400h` value in item 1 above; the raw config bytes are still unpublished.
- **Interrupts. Established (TI DS pp. 4-14, 4-15).** The part has no interrupt pin of its own (Interrupt pin reads 0)
  and does not route interrupts. Any INTA route from the controller is set by the board, not by the bridge.
- **Secondary masters and PCI mode. Established (TI DS, feature list, printed p. 1-1).** The part arbitrates
  nine secondary-bus masters through an internal arbiter. The manual never mentions PCI-X, which is an absence, not a
  statement that the part lacks it. An IO9 head behind it therefore cannot run the bridged path in PCI-X mode (inferred for the head).
- **Window granularity in the IRIX bridge driver. Established as driver code, not as chip behaviour.** `do_ppb_scan` (`0x4a0` to
  `0x4dc`) and `function_addr_space_assign` (`0x1210` to `0x1250`) round the I/O size up to 64 KiB (add `0xffff`, shift
  right and left by 16) and the memory and prefetchable sizes to 1 MiB (add `0xfffff`, shift by 20). The part itself
  resolves 4 KiB for I/O and 1 MiB for memory (TI DS pp. 4-9, 4-11); the larger I/O step is the driver's.
- **How large the secondary window can be (PCI2050, also PCI2050B). Established for the registers, from TI DS pp. 4-9 to 4-13.** There is no size limit
  beyond the address space: the memory window and the prefetchable window each have a 12-bit base and 12-bit limit (address bits
  31:20), so each is any multiple of 1 MiB from 1 MiB up to the whole 4 GiB, with its base and limit aligned to 1 MiB. The I/O window
  is 32-bit capable (the base register's low bits read 0001b, the upper 16 bits at `0x30` and `0x32`), granularity 4 KiB. Each
  window is one contiguous range, so a second secondary device or a memory BAR over 1 MiB fits as long as software programs a
  window that covers it; nothing in the part rejects a larger one. What limits it on the Tezro is the IRIX bridge driver and the
  PIC window it hands out, not the part: the driver rounds memory sizes up to 1 MiB and I/O to 64 KiB (above).
- **Prefetchable upper registers. Established for the register shape.** Configuration `0x28` (prefetchable base, upper 32
  bits, TI DS p. 4-12) and `0x2c` (limit, upper 32 bits, TI DS p. 4-13) are full 32-bit read/write registers with reset
  value `00000000`, so both read 0 until written and read back what was written; the manual says to program them to zero
  when 32-bit addressing is used. The prefetchable base and limit at `0x24` and `0x26` (pp. 4-11, 4-12) have their low four
  bits read-only and defined as reading 0; in the PCI-to-PCI bridge specification a 64-bit capability is advertised as `1h`
  in those bits, so 0 means 32-bit only (inferred; that specification is not held). The manual never claims dual-address
  cycles for the part (its command table lists code `1101b`, Table 3-1, p. 3-2, and says the remaining commands address
  memory, I/O or configuration), so a 64-bit prefetchable window is not supported on the evidence held (inferred); whether
  the bridge forwards above 4 GiB is unknown. The IRIX bridge driver reads `0x24` back to test 64-bit support, so bits
  reading 0 steer it to the 32-bit path. Would settle it: a read of the real bridge's registers or a TI errata sheet.
- **Forwarding is gated by the command register. Established (TI DS Table 4-2, p. 4-3).** Memory accesses on the primary bus reach the secondary bus only while
  memory space enable (bit 1) is set, and I/O accesses only while I/O space enable (bit 0) is set; both reset to 0. With bus master enable (bit 2) clear the
  bridge does not respond to any memory or I/O transaction on the secondary interface, since it cannot forward it to the primary bus. A cleared command register
  (`0000h` is the reset value) therefore forwards nothing in either direction.
- **Capability list on the original PCI2050. Established (TI DS pp. 4-4 and 4-14, printed).** The status register resets to `0290h`, so bit 4 (capabilities list) is
  set, and the capability pointer at `0x34` is read-only and returns `DCh`, where the power-management register block sits. The earlier
  bullet's "no interrupt terminal" is separate: interrupt pin (`0x3d`) returns 0 (TI DS p. 4-15).
- **Extension registers from `0x40`. Established (TI DS chapter 5, pp. 5-1 to 5-6).** Configuration `0x40` to `0xff` holds the part's own registers: chip control
  (`0x40`, reset `00h`), extended diagnostic (`0x41`, write-only; bit 0 sets bridge-control bit 6 and resets the part), arbiter control (`0x42`, reset `0200h`),
  P_SERR event disable (`0x64`, reset `00h`) and the GPIO output data, output enable and input data registers (`0x65`, `0x66`, `0x67`).
- **Arbiter control reset value. Established (TI DS Table 5-3, p. 5-3).** `0200h`: only bit 9, the bridge's own tier select, is set, which puts the bridge in the
  high-priority tier of the two-tier rotational arbiter; all nine secondary request tier bits (bits 8 to 0) default to the low tier.
- **Function probing in the IRIX bridge driver. Established as driver code.** For each responding device the driver
  reads the header-type byte at offset `0x0e`. Bit 7 set means probe functions 0 to 7 (each read of the vendor ID at
  `function << 8`); bit 7 clear means function 0 only. Header types other than 0 and 1 print an error and are skipped.
- **The bridge's own command register. Established as kernel code (the write is in `pcibr.o`, not `pciio_ppb.o`).**
  See the next section: the slot set-up ORs I/O, memory and bus-master enable into it before the bridge driver runs.

## What the PROM and IRIX program into the bridge

Answers: what does the stock IP35 PROM leave in the bridge, and what does IRIX 6.5.30 write into it. Same images as
above (PROM 6.210 payload; IRIX objects `pciio_ppb.o` `aadca7cf...`, `pcibr.o` `5a79bfd6...`, `pciio.o` `4d2e3ed5...`).
PROM addresses are payload load addresses; kernel offsets are object offsets, with the routine in brackets. Nothing was
run. Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown.

### The PROM leaves the bridge at its power-up state (established for the scan path; unknown for the diagnostic)

- **Dispatch for the bridge's ID word `0xac28104c`. Established.** The scan loop (`0x1fc47fe8`) compares the ID against
  a binary-search ladder (`0x1fc482c0` to `0x1fc48318`). `0xac28104c` falls through every compare to `0x1fc481d4`,
  where the base class (config byte `0xb`, read by `0x1fc47c98`) is 6, not 3. It then goes to the generic component
  creator `0x1fc49e48` (call at `0x1fc4820c`). When a flag held in `$20` is set, the console print routine `0x1fc680cc` runs first
  (call at `0x1fc481f4`); its callees were not decoded, so that this print path stores nothing to the bridge is **inferred**. That routine, read in full, builds a component record from the ID and
  the config address and stores nothing to config space; its optional config read is switched off by the argument
  this call passes (zero).
- **Config accesses the scan makes on the bridge. Established, all reads:** the ID (`0x1fc47d44`), the dword at offset 8
  (`0x1fc47c98`) and the header-type byte at `0xe` (`0x1fc47be0`, call at `0x1fc48164`). The loop covers devices 0 to 7
  (`0x1fc4811c` to `0x1fc4812c`) and functions 0 to 1 at most (`0x1fc48188` to `0x1fc48198`). It writes no bus
  number, no base or limit register and neither the command nor the bridge-control register. So the PROM leaves
  primary, secondary and subordinate bus numbers, the three windows and the command register at the part's own
  power-up values (TI DS pp. 4-3, 4-7 to 4-12: command `0000h`, bus numbers `00h`, windows `0000h` or `01h`). That the
  part is in its power-up state when the OS starts is **inferred**: a default is not an observation, and the board's
  reset wiring is not published.
- **Type 1 config cycles. Established.** The config-address builder (`0x1fc47b04`) forms the type 0 window only
  (`+0x20000`, `+0x820000` on head 1). A search of the outer image and the nested monitor for `lui` of 2 or `0x82`
  followed within four instructions by `ori 0x8000` (the type 1 window) found none; the same shape finds 32 type 0
  sites, so the search can hit. The PROM therefore never probes the secondary bus: slot presence behind the bridge
  is not recorded by the PROM at all.
- **INTA routing. Established that the PROM does none for this part.** No code that tests the ID or reaches the bridge
  touches interrupt registers on its account.
- **One name use.** The configuration diagnostic (`0x1fc42790`, `0x1fc42ab0`, in the function at `0x1fc4247c`, entered
  from `0x1fc43370`) lists the bridge by ID. Its only stores through the config pointer are two writes of one value to
  offset `0x10` (BAR0; `0x1fc426c4`, `0x1fc42988`). BAR0 is read-only zero in the part (TI DS p. 4-7), so these
  change nothing. Whether the diagnostic runs on a normal boot, and at what diagnostic level, is **unknown**.

### What IRIX writes (established as driver code; not observed on hardware)

At boot a slot goes through `pcibr_slot_attach` (`pcibr.o` `0xe35c`): slot scan (`pcibr_slot_info_init` `0xc5a8`),
address-space set-up (`pcibr_slot_addr_space_init` `0xd5b4`), the PIC device register (`pcibr_slot_device_init`
`0xdc18`), then the device drivers (`pcibr_slot_call_device_attach`, call at `0xe3ec`), among them the bridge driver.

1. **Slot scan.** Config byte `0xc` (cache line size) is written `0x20` (call `0xcefc`), and byte `0xd` (latency timer)
   gets the bus speed and mode word (soft state `+116`) shifted left two (call `0xcf54`). Each BAR is sized by
   writing `0xffffffff` and reading back (`0xcbb4`). Which functions reach these branches was not decoded, so that
   they apply to the bridge is **inferred**; the head 0 value of the timer is **unknown**.
2. **Command register (`pcibr_slot_addr_space_init`). Established.** For each function, the code reads config offset 4
   and, if any of bits 0 to 2 is clear, writes it back ORed with 7 (`0xd71c` to `0xd754`): I/O space, memory space,
   bus master. A function whose header type is not 0 gets 2 BARs instead of 6 (`0xd7bc` to `0xd7d0`). The PCI2050's
   BARs are read-only zero (TI DS p. 4-7), so none is assigned. The write is four bytes with the status half zero,
   so no write-one-to-clear status bit is touched. After it the part forwards I/O, memory and downstream bus-master
   cycles (TI DS p. 4-3). A function whose ID word is `0x9004` (info `+20`) takes another path; not this part.
3. **PIC Device(2) register (`pcibr_slot_device_init`).** On a PIC it clears bit 27 and sets bits 25 and 16, or bit 16
   alone when a soft-state field at `+120` equals 1 (`0xdc78` to `0xdd04`; the field was not decoded). That is the
   PIC's own per-slot register, not the bridge's; field names are in [PIC](../../devices/pic/README.md).
4. **Bridge driver, `pciio_ppb_attach` (`pciio_ppb.o` `0x1b40`).** Attaches when the slot is not `0xff`, config byte
   `0xb` is 6 and byte `0xa` is 0 or 4. Then:
   - *Bus numbers* (written in `do_ppb_scan` `0x2d8`, called from `ppb_scan` `0x0`; not in `ppb_addr_space_assign`). `ppb_bus_alloc` (`0x1968`) takes the lowest free number of a
     256-bit map; `pciio_ppb_init` pre-reserves 0 to 15 and 255 (`0x1af0` to `0x1b14`), so the first bridge gets 16
     (inferred: static read). Writes config `0x18` (primary) = the parent bus number (store `0x330`, call `0x334`), `0x19`
     (secondary) = the new number (store `0x34c`), then `0x1a` (subordinate) = the new number into this
     bridge and every ancestor bridge (loop `0x414` to `0x43c`, `pciio_config_set` call at `0x42c`). The parent bus number comes from `pcibr_widget_to_bus`
     (`pcibr.o` `0xeed4`: `io_brick_map_widget` plus a soft-state offset); its value for head 0 is **unknown**.
   - *Slot presence.* Type 1 reads of the ID of devices 0 to 31 on the new bus (`0x45c` to `0x490`); `0xffff` means
     absent. Each responder gets `ppb_device_init` (`0x530`) and `ppb_function_init` (`0x6c0`): header type at `0xe`, BARs
     sized with `0xffffffff`, the expansion ROM with `0xfffff800` (`0x9f4`). This is the only presence test; it is in
     the kernel, not the PROM.
   - *Windows.* `ppb_scan` allocates PCI I/O (type 2) and two memory ranges (type 5, non-prefetchable and prefetchable)
     from the host bus (`0xc8`, `0x180`, `0x1fc`). Size and alignment are both the demand rounded up to a power of
     two (`ppb_roundup_log2` `0x1d0c`). `ppb_addr_space_assign` (`0xcf8`) then writes I/O base `0x1c` and limit `0x1d` as
     address bits 15:12 (`0xd84`, `0xd9c`); because the PCI2050's I/O base reads back with low nibble 1 (32-bit I/O,
     TI DS p. 4-9), also the upper 16 bits to `0x30` and `0x32` (`0xde0`, `0xdf4`); memory base `0x20` and limit `0x22`
     (`0xe28`, `0xe40`); prefetchable base `0x24` and limit `0x26` (`0xe74`, `0xe8c`). The upper halves `0x28`, `0x2c`
     are written, conditionally (`0xed4`, `0xee8`), only if the prefetchable base reads back with a nonzero low nibble (test from `0xea4`); the
     PCI2050's reads zero there (TI DS p. 4-11), so they are skipped. A window with no demand is written with base 0
     and limit 0 (`0xd54` to `0xd9c`, `0xe00` to `0xe8c`). By the part's decoding (the limit's low bits count as ones,
     TI DS pp. 4-9 to 4-11) that is 4 KiB of I/O or 1 MiB of memory at address 0, not a disabled window. Whether
     anything on head 0 answers there is **unknown**.
   - *Children.* Each function behind the bridge gets its BARs assigned and its command register ORed with 7
     (`function_addr_space_assign` `0xf40`, tail `0x11c4` to `0x11e8`); a bridge behind the bridge recurses.
   - *Not written by any of the three objects read:* secondary latency timer `0x1b`, bridge control `0x3e` and the
     part's own registers at `0x40` and up. They stay at power-up values (`00h`, `0000h`; TI DS pp. 4-8, 4-15).
     **Inferred** from the write sites: all 68 config get and set calls of `pciio_ppb.o` were read, and the
     `pcibr.o` set sites seen use offsets `0xc`, `0xd`, 4 and the BARs and ROM only.
5. **INTA routing. Inferred.** The bridge has no interrupt pin and does not forward interrupts (TI DS pp. 4-14, 4-15), so
   the secondary devices' interrupt lines must be wired on the board to PIC inputs. IRIX nevertheless assumes the
   standard rotation. `pciio_intr_alloc` (`pciio.o` `0x48c`, call at `0x4c0`) calls `pciio_ppb_intr_map` (`pciio_ppb.o`
   `0x1888`), which turns line INTx of a device at secondary device number `d` into host line `(x + d) mod 4`, once
   for each bridge up the chain (a 16-word table in `.data`: rows `1,2,4,8`, `2,4,8,1`, `4,8,1,2`, `8,1,2,4`, row
   `d & 3`). `pcibr_intr_bits` (`pcibr.o` `0x7534`) then picks PIC pins from the host slot `s`: INTA and INTC to pin
   `s`, INTB and INTD to pins `s` and `s xor 4` (from the instruction sequence; it was not run). For the bridge at
   head 0 device 2, `s` is 2. Whether the Tezro board wires the secondary INTx pins as IRIX assumes is not published:
   **unknown**.

### Smallest read-only tests for what is left

- Boot an IRIX 6.5.30 Tezro tower with the kernel's `showconfig` variable set. The bridge driver then prints, per
  bridge, primary, secondary and subordinate numbers and the I/O, memory and prefetchable size, base and limit
  (`pciio_ppb.o` `0x1bfc`, `0x12bc`). That settles the host bus number, whether the first secondary number is 16, the
  windows and what is behind the bridge, with no register access of our own.
- A config read of bridge bytes `0x04`, `0x18` to `0x1b`, `0x1c` to `0x2f` and `0x3e`, taken before the bridge driver
  runs, would show the PROM's hand-over state (expected: all power-up values) and, after, the driver's.
- The interrupt line IRIX assigns the audio function, against the host slot's PIC pin settings, settles the INTx
  wiring. Do not ask an owner; wait for a published capture.

## What would settle the unknowns

No owned machine can answer these: the only SGI systems on hand are an Origin 350 and an Octane2, and neither carries
the bridge, so a read of either would show only its absence. Documentation, captures and both kernel objects are
exhausted for the topology. The smallest decisive observation needs a Tezro tower with IRIX, as a third party's
posted output:

- `ls /hw/module/*/IXbrick/xtalk/15/pci-x/0/2/` (shows whether a `ppb_<n>` vertex exists and its `<n>`, and what
  is under it), and `hinv -mvv` with the audio entry's location. One command pair settles items 4 and 5's first half.
- A PCI configuration dump of bridge bytes `0x00` to `0x1f` and `0x40` to `0x4f`, read from the IRIX config-space
  access of that vertex, settles the variant, revision, class and the bus numbers.
A photograph of the tower interface board's TI package (marking and neighbours) would place the bridge on a board.
Do not ask for these; wait for a published capture or a photograph of a Tezro opened by its owner.
