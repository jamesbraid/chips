# Bridge byte order: the swap bits, the Appendix A tables, DMA placement, and what each software programs

Applies to the Bridge (part `0xc002`: the Origin 200 board IP29's Bridge, the Octane (IP30) Bridge, the Origin 2000 and
Onyx2 BaseIO and IO6 Bridges, GIGAchannel boards) and, with the differences noted, to the XBridge (`0xd002`, Origin 300
and Origin 3000 bricks) and the PIC (`0xd102`, Origin 350, Tezro). Device names that come up: ISP1040 (QLogic SCSI),
IOC3, IOC4, RAD1, bcm570x / Tigon3 (`tg`), Xframe (`xg`). The register map is in [README.md](README.md) and
[family.md](family.md); the PIC's own byte-placement rules are in [../pic/README.md](../pic/README.md).

Grades: established, observed, software expectation, inferred, unknown. Emulator runs are model behaviour and are never
used here as hardware evidence.

## The five controls

| Control | Bit | Reset | What it swaps | Grade |
|---|---|---|---|---|
| Control (`0x20`) `MEM_SWAP` | 22 | 0 | processor accesses above widget space into PCI memory or GIO space, outside any device window | established (Bridge spec rev 4.0, Control register table) |
| Control `IO_SWAP` | 23 | 0 | processor accesses above widget space into PCI I/O space | software expectation (same) |
| Device(x) `DEV_SWAP` | 13 | 0 | processor accesses through that device's window (the 1 or 2 MiB window at widget offset `0x200000` and up) | software expectation (Device register table) |
| Device(x) `SWAP_PMU` | 20 | 0 | DMA through the page-mapped window `0x4000_0000` to `0x7fff_ffff` | software expectation |
| Device(x) `SWAP_DIRECT` | 19 | 0 | DMA through the 32-bit direct window `0x8000_0000` to `0xffff_ffff`, and through every 64-bit direct address | software expectation |
| Device(x) `DEV_SIZE` | 22 | 0 | not a swap: 0 means the device window is 32-bit, 1 means 64-bit; chooses the data-phase width the swap tables use for window accesses | software expectation |

- The swap is per device and per window class. It is not per buffer, per transfer or per address range inside a window.
  A driver that wants descriptors and data treated differently must arrange the difference in software. The IRIX
  kernel's ISP driver does exactly that: it asks for byte-stream DMA for both the data and the rings, so one Device bit
  covers both, and it reverses the four bytes of each descriptor word itself (the routine that swaps 4 bytes at a time,
  `munge`, and `munge_iocb` for the ISP1240, ISP1080 and ISP1280). Software expectation (IRIX 6.5.7 ISP driver: byte-stream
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

Software expectation for what the tables say (read from page images; the transcription of the text layer is unreliable for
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

- Device bit 19 selects byte swapping for direct-window DMA, 32-bit direct and 64-bit direct alike (OpenBSD `sys/arch/sgi/xbow/xbridgereg.h` and `xbridge.c`, and Linux `arch/mips/pci/pci-xtalk-bridge.c`: OpenBSD `origin/sgi-is-alive-at-7.9` commit `2df91d80c104` `xbridgereg.h` lines 217-226 and `xbridge.c` lines 248-255; Linux mainline commit `db2ddb87143519e20a95aa36c60b36107b736a58`, `pci-xtalk-bridge.c` lines 695-700; software expectation). Neither driver says where the eight bytes of a card write land when the slot runs a 64-bit data phase.
- A diagnostic on an Origin 300 expansion head writes `aa aa aa aa 55 55 55 55` from a Tigon card through a direct address with bit 55 set and expects `55 55 55 55 aa aa aa aa` in memory. Both an exchange of the two four-byte halves without reversing bytes within a half and a full eight-byte reversal give that result for this pattern, so the pattern does not tell them apart (the diagnostic's expectation is a software expectation; neither permutation is established for the XBridge).
- Unknown: the byte placement of an eight-byte card-to-memory data phase on a wide XBridge slot with Device bit 19 set and, separately, with it clear; also whether address bit 55 and Device bit 19 combine or either alone chooses the swap on a 64-bit direct address. Would be settled by a bus capture or a DMA test with a byte-distinct eight-byte source (`10 11 12 13 14 15 16 17`) on a revision 2 XBridge, run with each setting.
- Unknown: the connector width of the Origin 300 PCI expansion heads. The *Origin 300 User's Guide*, 007-4365-002, revision 002 (April 2002), printed pages 9 and 12 (PDF pages 27 and 30), describes 64-bit universal connectors on the base system's PCI riser only; that does not carry to the expansion module. Would be settled by the expansion module's guide or a photograph of its connectors.

## What each piece of software programs

| Software | What it does with the bits | Grade |
|---|---|---|
| Bridge reset | every swap bit clear (Control bits 23:22 and Device bits 20, 19, 13 are 0) | established (specification) |
| IP27 PROM diagnostic (`bridge_sanity`) | expects Device(0) to read `0x18001000` and Device(1) `0x18001002` at reset, and Device(i) `0x18001002 + i` for i = 2 to 7: bits 28 and 27 (error-lock enable and page-check disable) and bit 12 (memory-or-I/O select, 1) set, bits 11:0 the default window offsets, every swap bit clear | software expectation (IRIX 6.5.7 diagnostic source) |
| IP27 PROM device set-up | writes only bit 12 and bits 11:0 of Device(x) (a masked field write); it never sets a swap bit. The SCSI driver in the same PROM reverses descriptor and data words in software before and after the DMA instead | software expectation (IRIX 6.5.7 PROM libraries; the 6.5.30 PROM binary was not re-read for this page) |
| IP30 (Octane) PROM | the generic bridge set-up writes Device with the coherent bit, error-lock enable, the memory-or-I/O select and the window offset, no swap bit; the PROM's ISP driver then sets direct-window swap (bit 19) for its slot, because its byte-stream compile flag is defined for IP30, and the IP30 power-on SCSI test does the same. So on an Octane the ISP slot is left with bit 19 set and bit 20 clear | software expectation (6.5.7 sources) |
| IRIX kernel, per mapping | `PCIIO_BYTE_STREAM` (0x1000) in a DMA mapping's flags sets both Device bit 20 and bit 19; `PCIIO_WORD_VALUES` (0x2000) clears both; a mapping with neither leaves the previous value. Attach reads the PROM's Device(x) and keeps its swap bits. A device that has two live mappings that need different swap values is refused or the conflicting stream is forced to the other value. The endian-set call sets or clears the same two bits for the slot as a whole (set when the device's and host's endianness differ) | software expectation (IRIX 6.5.7 PCI bridge driver, Device-register update routine and endian-set routine) |
| IRIX, programmed I/O | `DEV_SWAP` (bit 13) is set only when a device-window mapping asks for byte-stream data; the control register's memory and I/O swap bits are for the 32-bit and 64-bit memory-window mappings (6.5.30 driver, see [bridge-pci-driver-windows.md](../../software/kernel/bridge-pci-driver-windows.md)) | software expectation |
| IRIX, direct window form | the driver flag `PCIIO_DMA_A64` chooses a 64-bit direct address, otherwise the 32-bit direct window or a translation entry is used; the choice does not depend on the address | software expectation (IRIX 6.5.7 PCI bridge driver, DMA translate routine) |
| IRIX, ISP | data and rings both byte-stream, 64-bit direct addresses, so Device bits 20 and 19 end up set; descriptors reversed in software | software expectation (IRIX 6.5.7 ISP driver) |
| IRIX, `tg` (bcm570x) and `xg` | the PIC page and [bcm5701](../bcm5701/README.md) record the flags: command and 64-bit flags only for `tg`, neither byte-stream nor word-values, so the swap bits keep their earlier value (clear after the PROM); the chip's own word-swap configuration does the rest | software expectation for the flags, inferred for the reason it works |
| OpenBSD (`xbridge.c`) | during bus set-up, before any PCI child driver attaches, sets Device bits 20 and 19 for every occupied slot except IOC3, IOC4 and RAD1, which are cleared; clears Control bits 23 and 22 | software expectation (OpenBSD `xbridge.c` revision 1.104, a public driver file: the resource set-up routine runs inside `xbridge_setup`, which the attach routine calls before it attaches the PCI bus) |
| Linux (`pci-xtalk-bridge.c`) | sets the direct-window swap for every slot at probe, then clears it for IOC3 in a PCI fixup | software expectation |

Consequences for the questions that keep coming up:

- ISP slot on an IP27 (Origin 200, Origin 2000 BaseIO): the PROM leaves bits 20, 19 and 13 clear (software
  expectation), IRIX sets 20 and 19 when its ISP driver maps DMA (software expectation from the driver flags). Which write
  happens before the first SCSI DMA is therefore: PROM-time DMA with swap clear, kernel-time DMA with swap set.
  OpenBSD sets both bits for the ISP slot at bus set-up, so it is valid before the first ring use.
- What the swap bit does for the ISP is cause the permutation. It is not merely a correlated register value: with the bit
  clear the chip's 16-bit descriptor words arrive lane-preserved and need the PROM's software reversal, with it set they
  arrive address-preserved and the kernel's descriptor routine reverses 4 bytes.
- Which Origin 200 slots are 32-bit or 64-bit, and whether the `xg` adapter's slot is 64-bit, is board wiring: unknown
  from the Bridge side.

## Unknown

- Unknown: where a 1 to 3 byte trailing DMA transfer lands for word-value data-in. Would be settled by a bus capture or a
  Bridge DMA test with swap clear at a word-aligned base.
- Unknown: reset-time Control bits 23:22 beyond the specification (no shipped code reads them).
