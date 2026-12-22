# Bridge byte order: the swap bits, the Appendix A tables, DMA placement, and what each software programs

Applies to the Bridge (part `0xc002`: the Origin 200 board IP29's Bridge, the Octane (IP30) Bridge, the Origin 2000 and
Onyx2 BaseIO and IO6 Bridges, GIGAchannel boards) and, with the differences noted, to the XBridge (`0xd002`, Origin 300
and Origin 3000 bricks) and the PIC (`0xd102`, Origin 350, Tezro). Device names that come up: ISP1040 (QLogic SCSI),
IOC3, IOC4, RAD1, bcm570x / Tigon3 (`tg`), Xframe (`xg`). The register map is in [README.md](README.md) and
[family.md](family.md); the PIC's own byte-placement rules are in [../pic/README.md](../pic/README.md).

Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. Emulator runs are model behaviour and are never
used here as hardware evidence.

## The five controls

| Control | Bit | Reset | What it swaps | Grade |
|---|---|---|---|---|
| Control (`0x20`) `MEM_SWAP` | 22 | 0 | processor accesses above widget space into PCI memory or GIO space, outside any device window | established (Bridge spec rev 4.0, Control register table) |
| Control `IO_SWAP` | 23 | 0 | processor accesses above widget space into PCI I/O space | established (same) |
| Device(x) `DEV_SWAP` | 13 | 0 | processor accesses through that device's window (the 1 or 2 MiB window at widget offset `0x200000` and up) | established (Device register table) |
| Device(x) `SWAP_PMU` | 20 | 0 | DMA through the page-mapped window `0x4000_0000` to `0x7fff_ffff` | established |
| Device(x) `SWAP_DIRECT` | 19 | 0 | DMA through the 32-bit direct window `0x8000_0000` to `0xffff_ffff`, and through every 64-bit direct address | established |
| Device(x) `DEV_SIZE` | 22 | 0 | not a swap: 0 means the device window is 32-bit, 1 means 64-bit; chooses the data-phase width the swap tables use for window accesses | established |

- The swap is per device and per window class. It is not per buffer, per transfer or per address range inside a window.
  A driver that wants descriptors and data treated differently must arrange the difference in software. The IRIX
  kernel's ISP driver does exactly that: it asks for byte-stream DMA for both the data and the rings, so one Device bit
  covers both, and it reverses the four bytes of each descriptor word itself (the routine that swaps 4 bytes at a time,
  `munge`, and `munge_iocb` for the ISP1240, ISP1080 and ISP1280). Established (IRIX 6.5.7 ISP driver: byte-stream
  flags at the data mapping and at the response-ring mapping, the second with 64-bit addressing).
- Which Device bit applies to a DMA address depends only on the PCI address window: top bits `01` (page-mapped) use
  bit 20; top bit `1` (32-bit direct) and any 64-bit address use bit 19. The attribute bits 59:56 of a 64-bit address do
  not choose the window and do not choose a swap (see "64-bit addresses" below). Established (Bridge spec rev 4.0,
  Figure 4 and the window tables, printed pp. 58 and 62; IRIX 6.5.7 Device-register handling in the PCI bridge driver).
- The XBridge and PIC move the page-mapped DMA swap out of Device bit 20 and into PCI address bit 29 and the translation
  entry (XBridge entry bit 5); PIC 64-bit addresses carry a swap attribute at bit 55. See
  [family.md](family.md) "DMA windows". The Device bit 19 level on PIC is discussed in
  [../pic/README.md](../pic/README.md) "Device-register bit 19".

## What the Appendix A tables say (Bridge specification rev 4.0, printed pp. 131 to 148)

The specification's byte-order appendix is a set of 32 tables, 65 to 96. Every one of them is titled "SysAD to PCI":
they describe what a processor access (a Crosstalk request carrying the processor's byte lanes) turns into on the PCI
bus. There is no table whose direction is PCI to SysAD, so the specification gives no separate DMA table (established
by listing all 32 titles; this settles the question whether Appendix A has a DMA-direction table: it does not). The
appendix also states that the chip does not do half-word or word swapping: the only swap is the byte-lane
permutation below, and it can be enabled for PCI-to-Crosstalk traffic "in both mapping modes", i.e. the page-mapped and
direct windows.

| Tables | Host byte order | Bus width | Swap | Rule (data phases on the PCI bus) |
|---|---|---|---|---|
| 65 to 68 | big-endian | PCI-32 | set | address-preserving: the byte at host address `k` appears at PCI byte `k`. A half-word or word that crosses a 4-byte boundary is cut into two PCI cycles, lower address first. A doubleword is two cycles with each 32-bit half reversed and the two words kept in address order (table 68). |
| 69 to 72 | big-endian | PCI-64 | set | the doubleword is reversed as a whole, so byte `k` appears at PCI byte `k` (address-preserving at 64 bits) |
| 73 to 76 | big-endian | PCI-32 | clear | lane-preserving: byte `k` appears at PCI byte `k` XOR 3 (a half-word at `k` XOR 2, a word at 0), so every 16- or 32-bit value keeps its numeric value. A doubleword is two cycles: word 0 at PCI address 0, word 1 at address 4 (table 76). |
| 77 to 80 | big-endian | PCI-64 | clear | lane-preserving at 64 bits: byte `k` appears at PCI byte `7 - k` (`k` XOR 7). The 64-bit value keeps its numeric value on the 64-bit bus, which exchanges the positions of the two 32-bit words relative to table 76. |
| 81 to 96 | little-endian | both | both | the same four-by-four set for a little-endian host |

Established for what the tables say (read from page images; the transcription of the text layer is unreliable for
digits). Consequences:

- Swap clear is not "no change": it is the lane-preserving mode that keeps the numeric value of 16-, 32- and 64-bit
  quantities. Swap set is the address-preserving mode that keeps a byte stream in order. So a bit clear on a big-endian
  host presents a big-endian value to a little-endian device as its own numeric value (the Bridge corrects), and a bit set
  presents the same bytes in the same order.
- An 8-byte processor access to a 32-bit device (`DEV_SIZE` clear) becomes two 32-bit cycles. With swap clear the first
  cycle, at the lower PCI address, carries the first word in memory order (table 76). A 64-bit device (`DEV_SIZE`
  set) on a 64-bit PCI bus gets one 8-byte cycle with the lanes of table 80. Whether a 64-bit-capable card in a
  particular slot actually runs a 64-bit data phase depends on the slot being a 64-bit PCI segment and the chip
  asserting REQ64#; the specification's errata lists (printed pp. 157, 159, 161) say the chip does not assert REQ64#
  during reset, so board hardware has to signal 64-bit capability. Whether a given slot is 64-bit is a board fact; it is
  unknown for the Origin 200 slots.
- So a model that has to handle both slot widths has to branch on the slot's bus width (the `DEV_SIZE` bit selects it for
  window accesses). A rule that always preserves word order is right for tables 73 to 76 and wrong for 77 to 80.

## Where DMA bytes land (the part Appendix A does not state)

The direction is the opposite of every printed table, so the DMA placement is inferred, not read:

- The swapper is a fixed lane permutation (a self-inverse exchange of byte lanes), so the DMA direction applies the same
  permutation: with swap set, the byte at PCI byte lane `k` of a 32-bit data phase goes to memory byte `k` of the same
  aligned word (address-preserving); with swap clear, it goes to byte `k` XOR 3 (lane-preserving). Inferred; consistent
  with the Linux and OpenBSD drivers, which set the swap on for every device except IOC3, IOC4 and RAD1 and which
  compensate in the card drivers.
- Trailing partial words (a transfer whose length is not a multiple of 4, for example 1 to 3 bytes at the end of a data-in
  buffer): the Crosstalk packets carry per-byte-lane enables (specification section 7.2, printed pp. 86 to 87), so the
  chip cannot move a byte to another word. The bytes land in the lanes the permutation gives, inside the aligned word that
  contains the transfer: a 1-byte transfer at offset `p` with swap clear lands at `(p & ~3) | ((p & 3) XOR 3)`, a 2-byte
  one at `(p & ~3) | ((p & 3) XOR 2)`. With swap set the nominal offsets are untouched. Inferred. Neither the specification
  nor a shipped driver states trailing-byte placement for word-value transfers; a driver that asks for word values on
  a length that is not a multiple of 4 has no documented behaviour to rely on. Unknown beyond the inference; a bus
  capture of a 1-byte DMA read into memory at a word-aligned base with swap clear would settle it.
- A single swap stage covers a whole contiguous DMA request in one pass because it works per data phase on the lanes of
  that phase; there is no buffer-wide reordering step, and nothing in the specification describes read-ahead of a span
  from the target for swapping. The prefetch bit (Device bit 18) is separate and does not change lane placement.
  Inferred from the tables being a per-data-phase lane map.

## Eight-byte card writes through a 64-bit data phase on an XBridge (unknown)

- Device bit 19 selects byte swapping for direct-window DMA, 32-bit direct and 64-bit direct alike (OpenBSD `sys/arch/sgi/xbow/xbridgereg.h` and `xbridge.c`, and Linux `arch/mips/pci/pci-xtalk-bridge.c`: OpenBSD `origin/sgi-is-alive-at-7.9` commit `2df91d80c104` `xbridgereg.h` lines 217-226 and `xbridge.c` lines 248-255; Linux mainline commit `db2ddb87143519e20a95aa36c60b36107b736a58`, `pci-xtalk-bridge.c` lines 695-700; established). Neither driver says where the eight bytes of a card write land when the slot runs a 64-bit data phase.
- A diagnostic on an Origin 300 expansion head writes `aa aa aa aa 55 55 55 55` from a Tigon card through a direct address with bit 55 set and expects `55 55 55 55 aa aa aa aa` in memory. Both an exchange of the two four-byte halves without reversing bytes within a half and a full eight-byte reversal give that result for this pattern, so the pattern does not tell them apart (the diagnostic's expectation is established; neither permutation is established for the XBridge).
- Unknown: the byte placement of an eight-byte card-to-memory data phase on a wide XBridge slot with Device bit 19 set and, separately, with it clear; also whether address bit 55 and Device bit 19 combine or either alone chooses the swap on a 64-bit direct address. Would be settled by a bus capture or a DMA test with a byte-distinct eight-byte source (`10 11 12 13 14 15 16 17`) on a revision 2 XBridge, run with each setting.
- Unknown: the connector width of the Origin 300 PCI expansion heads. The *Origin 300 User's Guide*, 007-4365-002, revision 002 (April 2002), printed pages 9 and 12 (PDF pages 27 and 30), describes 64-bit universal connectors on the base system's PCI riser only; that does not carry to the expansion module. Would be settled by the expansion module's guide or a photograph of its connectors.

## What each piece of software programs

| Software | What it does with the bits | Grade |
|---|---|---|
| Bridge reset | every swap bit clear (Control bits 23:22 and Device bits 20, 19, 13 are 0) | established (specification) |
| IP27 PROM diagnostic (`bridge_sanity`) | expects Device(0) to read `0x18001000` and Device(1) `0x18001002` at reset, and Device(i) `0x18001002 + i` for i = 2 to 7: bits 28 and 27 (error-lock enable and page-check disable) and bit 12 (memory-or-I/O select, 1) set, bits 11:0 the default window offsets, every swap bit clear | established (IRIX 6.5.7 diagnostic source) |
| IP27 PROM device set-up | writes only bit 12 and bits 11:0 of Device(x) (a masked field write); it never sets a swap bit. The SCSI driver in the same PROM reverses descriptor and data words in software before and after the DMA instead | established (IRIX 6.5.7 PROM libraries; the 6.5.30 PROM binary was not re-read for this page) |
| IP30 (Octane) PROM | the generic bridge set-up writes Device with the coherent bit, error-lock enable, the memory-or-I/O select and the window offset, no swap bit; the PROM's ISP driver then sets direct-window swap (bit 19) for its slot, because its byte-stream compile flag is defined for IP30, and the IP30 power-on SCSI test does the same. So on an Octane the ISP slot is left with bit 19 set and bit 20 clear | established (6.5.7 sources) |
| IRIX kernel, per mapping | `PCIIO_BYTE_STREAM` (0x1000) in a DMA mapping's flags sets both Device bit 20 and bit 19; `PCIIO_WORD_VALUES` (0x2000) clears both; a mapping with neither leaves the previous value. Attach reads the PROM's Device(x) and keeps its swap bits. A device that has two live mappings that need different swap values is refused or the conflicting stream is forced to the other value. The endian-set call sets or clears the same two bits for the slot as a whole (set when the device's and host's endianness differ) | established (IRIX 6.5.7 PCI bridge driver, Device-register update routine and endian-set routine) |
| IRIX, programmed I/O | `DEV_SWAP` (bit 13) is set only when a device-window mapping asks for byte-stream data; the control register's memory and I/O swap bits are for the 32-bit and 64-bit memory-window mappings (6.5.30 driver, see [bridge-pci-driver-windows.md](../../software/kernel/bridge-pci-driver-windows.md)) | established |
| IRIX, direct window form | the driver flag `PCIIO_DMA_A64` chooses a 64-bit direct address, otherwise the 32-bit direct window or a translation entry is used; the choice does not depend on the address | established (IRIX 6.5.7 PCI bridge driver, DMA translate routine) |
| IRIX, ISP | data and rings both byte-stream, 64-bit direct addresses, so Device bits 20 and 19 end up set; descriptors reversed in software | established (IRIX 6.5.7 ISP driver) |
| IRIX, `tg` (bcm570x) and `xg` | the PIC page and [bcm5701](../bcm5701/README.md) record the flags: command and 64-bit flags only for `tg`, neither byte-stream nor word-values, so the swap bits keep their earlier value (clear after the PROM); the chip's own word-swap configuration does the rest | established for the flags, inferred for the reason it works |
| OpenBSD (`xbridge.c`) | during bus set-up, before any PCI child driver attaches, sets Device bits 20 and 19 for every occupied slot except IOC3, IOC4 and RAD1, which are cleared; clears Control bits 23 and 22 | established (OpenBSD `xbridge.c` revision 1.104, a public driver file: the resource set-up routine runs inside `xbridge_setup`, which the attach routine calls before it attaches the PCI bus) |
| Linux (`pci-xtalk-bridge.c`) | sets the direct-window swap for every slot at probe, then clears it for IOC3 in a PCI fixup (`pci_disable_swapping`) | established |

Consequences for the questions that keep coming up:

- ISP slot on an IP27 (Origin 200, Origin 2000 BaseIO): the PROM leaves bits 20, 19 and 13 clear (established), IRIX sets 20 and 19 when its ISP driver maps DMA (established from the driver flags). Which write
  happens before the first SCSI DMA is therefore: PROM-time DMA with swap clear, kernel-time DMA with swap set.
  OpenBSD sets both bits for the ISP slot at bus set-up, so it is valid before the first ring use.
- What the swap bit does for the ISP is cause the permutation. It is not merely a correlated register value: with the bit
  clear the chip's 16-bit descriptor words arrive lane-preserved and need the PROM's software reversal, with it set they
  arrive address-preserved and the kernel's descriptor routine reverses 4 bytes.
- Which Origin 200 slots are 32-bit or 64-bit, and whether the `xg` adapter's slot is 64-bit, is board wiring: unknown
  from the Bridge side.

## Where software programs byte order: IRIX defaults, card flags and the unresolved 64-bit placement

- IRIX 6.5.30 sets swap per mapping request, from the driver flag word (the direct window writes Device bit 19, the translated window
  bit 20). A request that conflicts with a live mapping in the same window of the same slot fails. At attach the kernel reads each
  device register, adjusts non-swap bits and writes it back, so bits 13, 19 and 20 start as firmware left them. Device(x) bit 22 is
  written only by `pcibr_device_flags_set`, whose one caller (a Fibre Channel driver) passes a no-write-gather flag. No caller of the
  whole-slot endianness routine exists in either kernel by the call patterns searched (direct `jal`, provider-table loads, `jalr`
  through offset `0xf0`); a run-time computed dispatch would not be found. Established (disassembly).
- **What IRIX 6.5.30 programs on an XBridge (established, disassembly of the shipped `unix.IP27` and `unix.IP35`).** The PCI-bridge code is the same logic for Bridge, XBridge and PIC; the kernel recognises the XBridge by part number `0xd002` and manufacturer `0x24` in the widget identification register. Where a mapping's swap request goes:

  | Window | Where IRIX puts the swap request on an XBridge |
  |---|---|
  | 32-bit direct | Device register bit 19, written per mapping request as on the Bridge |
  | 64-bit direct | address bit 55, set only by a byte-stream request and cleared by a word-values one; the device register is never consulted, and a 64-bit request never writes bit 19 |
  | translated | PCI address bit 29, starting from the slot's bit-20 shadow, then set by a byte-stream request and cleared by a word-values one; a translated request never writes bit 20 |

  IRIX 6.5.30 never sets ATE bit 5: no path in its translation-entry builder produces it, which agrees with the Linux `v2.5.40` behaviour on this page and with the revision-2 compatibility rule. Control bits 22 and 23 and Device bit 13 follow the same first-use and per-PIO-mapping rules as the Bridge, with byte-stream requests the only way to set them. In PCI-X mode a 64-bit mapping keeps only attribute bits 55 and 56, so the swap request survives there. The 6.5.5 and 6.5.7 source does not know the XBridge, so nothing older corroborates these rules.
- **Observed on a model run of IRIX 6.5.30 on an Origin 300 (IP35)**, a guest's programming, not hardware: the QL12160 SCSI controller's queues and data used 64-bit addresses with bit 55 set; the IOC3's 64-bit addresses carried no bit 55; one further function used the 32-bit direct window; no device used a translated address, so neither bit 29 nor ATE bit 5 was exercised. The XBridge's own Device and Control registers were not read in that run, so the values of bits 13, 19 and 22 there are unknown for the Origin 300; reading `Device(x)` and Control through the IP35 I/O window during a booted IRIX run would show them.
- Flags requested by driver (6.5.30): QLogic ISP1040 `ql` byte stream and 64-bit, on firmware load, queues and data; IOC3 `ef`
  neither; Tigon 2 `eg` neither; BCM5701 `tg` (SGI subsystems `10a9:8010` to `8012`) neither; BCM5704 and 5704S `tg` (`10a9:8013` and
  `8014`) byte stream when PCI State bit 2 is set and neither when clear; Xframe `xg` byte stream (the `xg` object is IP35's, run on
  an Origin 200: a configuration IRIX does not ship). Card-side values IRIX leaves: Tigon `HostCtrl` `0x22000022`, mode word
  `0x4000020c`, `PciState` `0x760600b4`; BCM5701 `MODE_CTL` swap group `0x36` cleared; BCM5704 group all set (bit 2 set) or cleared
  (bit 2 clear); `MISC_CTL` `0xba` on every path; Xframe `SWAPPER_CTRL` `0xffffeaff_abffbfff`. The `tg` driver tests only PCI State
  bit 2 (for the 5704 and 5704S), never bit 4. Established (disassembly). The Tigon bit-18 naming (`0x00040000`,
  `TI_PCISTATE_NO_SWAP_READ_DMA` in NetBSD `if_tireg.h`; Linux `acenic.h` names every other set bit of `0x760600b4`) is public-source
  naming only; no held Tigon document defines the bits. 6.5.5 and 6.5.7 differ for QLogic: they map the queues through the translated
  window with word-value order, where 6.5.30 uses byte stream and the 64-bit direct window for queues too (established).
- OpenBSD sets Device bits 19 and 20 on every slot except IOC3, IOC4 and RAD1 (cleared there; `xbridge.c` lines 2456 to 2468, 7.9
  branch) and confines DMA to the 31-bit direct window. Neither Linux nor OpenBSD sets bit 13. Established.
- Which placement a swap-clear 64-bit DMA data phase gets is unresolved, and the Bridge documents conflict. Specification Table 36 refers
  to Appendix A for DMA, giving whole-doubleword reversal `7 - k` for a 64-bit phase (Table 80) and `k ^ 3` for a 32-bit phase. The
  driver guide defines the swap-clear order as `k ^ 3` without a width condition. The `tg` BCM5701 descriptors are right only under
  `7 - k`, and `eg` Tigon only under per-word reversal without half exchange (`k ^ 3`). Neither placement applied at both widths
  satisfies both drivers; they agree only if the BCM5701 runs 64-bit phases and the Tigon 2 runs 32-bit phases (card premises: BCM57XX
  guide 57XX-PG105-R Tables 102, 103, 112 (printed p. 239) and 115; public `tg3` and `acenic`). Unknown for hardware placement; IRIX's
  expectation is established from the disassembly, which is not a hardware fact.
- Where the width is stated: Origin Servers Technical Report (April 1997) section 2.2.4 p. 26 and section 2.3.4 pp. 31-32, and
  Origin200 Owner's Guide 007-3415-003 printed pp. 7 and 12: the Origin 200 base board bus is PCI-64 with slots taking 32- or 64-bit
  cards. 007-3439-002 Figure 2-25 (printed p. 69): the Origin 2000 BaseIO IOC3 and SCSI sit on a "32-bit Parent PCI bus". OCTANE Technical
  Report p. 2-25: the IOC3 "connects via a 32-bit PCI interface". The BCM570x samples REQ64 at reset into PCI State bit 4 (57XX-PG105-R pp.
  207 and 721, Table 177 p. 333). Established per the cited text. No document says whether the Origin 200 board drives REQ64# at reset,
  and IRIX never tests a bus-width bit (BCM570x PCI State bit 4, Tigon `PciState` bit 20) nor sets Device(x) bit 22 (disassembly). Unknown
  for each slot's width; would be settled by an Origin 200 board document naming the REQ64# reset driver, or a physical measurement.
- IOC3 DMA with swap set moves every byte to position XOR 3 within its 32-bit word relative to the swap-clear placement. Established for
  32-bit data phases from Table 36 with Tables 65-68 against 73-76 and the guide's two orders. The absolute hardware result is unknown
  because the IOC3's own swap-clear placement is undocumented (no IOC3 specification held).
- RAD audio card (PCI `10a9:0005`) on an XBridge or PIC: IRIX `rad_dd` (IP27 and IP35 builds) maps with flags `0x50` (try 64-bit direct
  `0x40`, barrier on and prefetch off `0x10`, neither byte-stream nor word-values). The address is the master widget in 63:60, barrier
  (bit 56) set, prefetch, precise and swap (59, 58, 55) clear, plus the 48-bit physical address. The widget is never 0, so the upper 32
  bits are non-zero and the card must drive dual-address cycles, or IRIX takes the fallback (the 32-bit direct window on conventional PCI,
  a failed mapping on PCI-X). The driver writes a 64-bit address into the card (low half BAR0 `0x500`, high half `0x528`); within the
  traced reach (25 instructions per address) it stores no 64-bit field in DMA memory, polls a completion word and registers no interrupt.
  Established (disassembly). Unknown: whether the RAD ASIC turns those two registers into a DAC; its byte order; burst length; board number
  (`RAD revision 13.0` in a real four-CPU Tezro inventory against board 12 on Octane); the IP35 `rad_dd` board-12 path against the IP30
  object. See [the RAD page](../rad1/README.md).

## Programmed-I/O placement, byte-order and the driver guide

- IRIX 6.5.30 IP27 `pcibr_addr_pci_to_xio` (`0xc00000000006a114`): bit 13 of Device(x) is chosen for a mapping landing in a device window
  from the byte-stream flag (`0x1000`); the flag is tested at `0x…6a2a8`, bit 13 is set at `0x…6a74c` and cleared at `0x…6a990`. A window
  selector (spaces 8 and up) is replaced by the space IRIX recorded for that BAR (`0x…6a1cc` to `0x…6a218`); a ROM request becomes space 4
  with the ROM's base (`0x…6a53c`). Space 4 or 5 adds `0x4000_0000` (`0x…6a478`), space 6 adds `0x8000_0000` (`0x…6a634`, `0x…6a638`),
  space 2 adds `1 << 32` (`0x…6a680` to `0x…6a68c`). A mapping that fits no device window goes to a range above the face chosen by the
  requested space (`0x…6a3c4` to `0x…6a3e4`). It claims Control bit 22 (memory) or 23 (I/O) on first use per space: the mode is computed at
  `0x…6a494` to `0x…6a4b4`, the bit is set at `0x…6a888` for byte stream and cleared at `0x…6a9a4` otherwise, and a later conflicting request
  fails. `pcibr_piomap_alloc` (`0x…6a9e4`) and `pcibr_piotrans_addr` (`0x…6acc4`) pass flags through unchanged. Established (disassembly).
- Public Linux history names the space numbers: 1 ROM, 2 I/O, 4 memory, 5 32-bit memory, 6 64-bit memory, 7 configuration, 8 to 13 BAR windows
  (linux-history `include/asm-ia64/sn/pci/pciio.h` at v2.5.0, lines 58 to 69); that IRIX 6.5.30 uses the same numbering is inferred.
  `pcibr_slot_info_init` records every memory BAR (32- or 64-bit) as space 4 and every I/O BAR as space 2: the only stores into the
  recorded-space field are 4 (`0x…750e0`, `0x…7515c`, `0x…75170`) and 2 (`0x…74ff4`), and a 64-bit BAR only advances the BAR index
  (`0x…74f0c` to `0x…74f1c`). So a BAR-window mapping never reaches `0x8000_0000`; only a caller passing space 6 itself does. Kernel drivers
  pass a BAR window selector (8 to 11), configuration space (7), or for the VME bridge (`universe_pio_setup`) space 5; none passes 6 or 2.
  The user-level paths `pciba_map` and `usrpci_map` pass a run-time space, and the public `pciba` lists a 64-bit memory space
  (`arch/ia64/sn/io/pciba.c` lines 178 to 182 at v2.5.0), so a user program may reach the 64-bit or I/O range (inferred); whether any
  shipped program does is unknown. Established (disassembly) for the kernel facts.
- RAD4 driver `rad4pciattach` (a PsiTech object): passes PIO flags of 0 on every mapping (`pciio_piomap_alloc` at `0x92c` BAR0 `0x80` bytes,
  `0x95c` BAR2 8 MiB, `0xb70` expansion ROM; `pciio_piotrans_addr` at `0xa98`, `0xb2c`), spaces 8, 10 and 1. BAR2 is too large for a device
  window so it goes through the `0x4000_0000` range, and Control bit 22 is therefore clear whenever that mapping exists since both memory
  ranges share bit 22. Established (two disassemblies together).
- IRIX 6.5.30 IO6 and IP27 PROMs change only Device(x) bits 11:0: a search of both listings finds no store to Control (offset `0x20` or its
  data half `0x24`) within eight instructions of a constant that sets or clears bit 22 or 23. Inferred that firmware leaves Device bits 13 and
  22 and Control bits 22 and 23 at reset (clear). OpenBSD's comment on its Control write says the swap "should not have been enabled by ARCS,
  since IOC serial console relies on this" (`xbridge.c` lines 2086 to 2091).
- Linux and OpenBSD clear Control bits 22 and 23 (mainline Linux `db2ddb871435`, v7.2-rc7, `arch/mips/pci/pci-xtalk-bridge.c` lines 677 to
  681; OpenBSD `xbridge.c` lines 2085 to 2094, 7.9 branch). Neither writes Device(x) bit 13 or 22. Linux defines `BRIDGE_DEV_DEV_SWAP` and
  `BRIDGE_DEV_DEV_SIZE` (`arch/mips/include/asm/pci/bridge.h` lines 664 and 655) and uses neither. Narrow accessors compute offset XOR
  (4 - width) in software (OpenBSD `xbridge.c` lines 1626 to 1648; Linux `mangle-port.h`). OpenBSD exempts IOC3, IOC4 and RAD1 by vendor and
  device ID from its software address correction; hardware DEV_SWAP has no notion of PCI identity. Established.
- The IRIX Device Driver Programmer's Guide 007-0911-210 ("Byte Order for PIO", printed pp. 718-719) says a 32-bit PIO to a 32-bit boundary
  puts system-bus byte 0 on PCI byte 3 (its Table 20-1); 8- and 16-bit units are reached by XOR of the address and a 64-bit PIO is two
  32-bit units with the more significant half at the lower PCI address. This matches specification Tables 73, 75 and 76. The guide gives
  XOR 3 for 16-bit units, which lands a halfword at an odd address; specification Table 74 and both public drivers use XOR 2, and the table
  governs. The guide describes no byte-stream PIO and no 64-bit device. Established.
- The XBridge's own swap tables (Tables 101 to 103, pp. 228-229; 109 to 111, pp. 232-233) are identical to the Bridge's: narrow-access
  placement is offset XOR (4 - width) with the swap bit clear and a plain byte stream with it set, and a 64-bit device is offset XOR
  (8 - width). Established (specification, per comparison of the tables). Unknown: whether revision 2 uses the target's negotiated
  data-phase width for word placement through the 64-bit big-memory alias. The revision A specification places a big-endian word in
  different PCI data lanes for a 32-bit phase (Table 111, p. 233) and a 64-bit phase (Table 115, p. 235), and its pin table says the
  target acknowledges 64 bits with ACK64# (p. 37). Would be settled by a PCI capture recording ACK64# and the returned lanes.
- **XBridge little-endian system mode (revision A specification, Appendix A, Tables 117 to 132, printed pp. 236 to 244).** Control register bit 9, `SYS_END`, is "System Endianess, 1 = Big, 0 = Little" and resets to 1 (Table 42, p. 135). Appendix A has two sets of 16 placement tables: big-endian Tables 101 to 116 (pp. 228 to 236) and little-endian Tables 117 to 132 (pp. 236 to 244), each set ordered as byte, half-word, word and double-word data, for PCI-32 with byte swap, PCI-64 with byte swap, PCI-32 no swap and PCI-64 no swap, every table titled "SysAD to PCI". The titles, page ranges and the bit's definition are established. That `SYS_END` is what selects between the two sets is **inferred**: the specification names no other control and does not say what the bit does. This page does not decode the little-endian tables: the text layer of the held copy is unreliable for their digits, and a reading that they equal the big-endian ones with the sense of the swap bit reversed (swap clear keeps bytes in address order, swap set reverses them within the device's word or doubleword) is **inferred** from the QEMU manual page `xbridge`, not re-derived from the page images.

## What the XBridge diagnostic expects of the data paths (established)

Source: the shipped XBridge diagnostic (SHA-256 `340c250c7156c0af210b01e9c03c65dc3cbc40323bcbbaac427adb2c427fce11`, run under the sMDK monitor `4dc74ee3f5cb17dba2d086dd866632c9b1a9a2a99278ab1b8dc5e9aada67c272`) as read in a binary reading that an independent reviewer cleared for targeted observations, not instruction by instruction. These are what the program requires on an Origin 300 expansion head with a Tigon 2 card; they are not measurements of hardware. The tables below were carried from that reading and not re-derived for this page.

For an eight-byte unit `X = 10 21 32 43 54 65 76 87` (ascending addresses), write W4 for each four-byte word reversed (`43 32 21 10 87 76 65 54`), H4 for the two four-byte halves exchanged (`54 65 76 87 10 21 32 43`) and R8 for the whole unit reversed (`87 76 65 54 43 32 21 10`). W4 then H4 is R8 for a complete aligned unit.

| Operation | Required result |
|---|---|
| CPU four-byte write or read of Tigon SRAM, ordinary Device mapping | CPU `X` is raw SRAM W4(X), and reads give `X` back |
| Card-to-host direct channel, ordinary | raw W4(X) lands in host RAM as `X` |
| Host-to-card direct channel, ordinary | host `X` becomes raw W4(X), the CPU reads `X` |
| Swap-selected card-to-host | raw W4(X) lands as R8(X) |
| Swap-selected host-to-card | host `X` becomes raw H4(X), the CPU reads R8(X) |

The diagnostic starts both Tigon channels with No Swap set and writes PCI State `0x760600b4`, so no Tigon-side reordering applies. It selects swap per address class: direct 32-bit window, Device bit 19 clear (ordinary) or set; wide 64-bit address, address bit 55 and Device bit 19 both clear or both set; translated window, ATE bit 5 clear with address bit 29 clear (ordinary) or set. It does not exercise an ATE-swap-only read or bit 55 set with Device bit 19 clear. The per-unit requirement holds for complete, aligned eight-byte units; the diagnostic says nothing about short or partial packets.

Other requirements it makes: PCI State `0x760600b4`, Misc Host Control `0x60000020`, Misc Local Control `0x00e0bac0`, Misc Configuration `0x0a140055` and SRAM window base `0x7000`; a halfword access at Tigon register `+6` and byte clears of `+0xc0` to `+0xff`, outside the four-byte register width; an ATE test that writes 512 entries with aligned eight-byte stores (48 bits kept) and reads upper and lower words through a four-byte alias; four-byte reads of XBridge registers, with the interrupt-device value compared in its low ten bits only; configuration reads and writes of one, two and four bytes at natural alignment; transfer lengths of 8 to 248 bytes in steps of 8, then powers of two to 16384, plus 0x5000 and 0xc000 (descriptor lengths 256 to 65280 in steps of 256, bulk SRAM fill in chunks of at most 0x8000). Those are programmed lengths, not bus beat widths. Its collection arrays hold fourteen endpoints with no check on the count, so a fifteenth selected card overruns them; the default section mask is `0x7ff`; a revision below 2 skips one forced-interrupt-pin test.

Unknown: whether real XBridge revision 2 hardware produces these permutations for the cases the diagnostic exercises; would be settled by a PCI capture of one transfer per address class with byte-distinct data.

## Unknown

- Unknown: where a 1 to 3 byte trailing DMA transfer lands for word-value data-in. Would be settled by a bus capture or a
  Bridge DMA test with swap clear at a word-aligned base.
- Unknown: reset-time Control bits 23:22 beyond the specification (no shipped code reads them).
